#include "swfrm_stage.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define PIXEL_BYTES ((size_t)SWFRM_STAGE_W * SWFRM_STAGE_H * 4u)
typedef struct {swfrm_stage_actor a;uint8_t *pixels;size_t len;swfrm_stage_diagnostics d;} item;
static int cmp_item(const item *a,const item *b){
 if(a->a.z_order!=b->a.z_order)return a->a.z_order<b->a.z_order?-1:1;
 if(a->a.actor_id!=b->a.actor_id)return a->a.actor_id<b->a.actor_id?-1:1;
 return 0;
}
static int frame_stats(const uint8_t *rgba,uint16_t w,uint16_t h,uint32_t *opaque,uint32_t *border){
 if(!rgba||!w||!h||!opaque||!border)return -1;
 uint32_t count=0,edge=0;
 for(uint32_t y=0;y<h;y++)for(uint32_t x=0;x<w;x++){
  uint8_t a=rgba[((size_t)y*w+x)*4+3];
  if(a){count++;if(!x||!y||x+1==w||y+1==h)edge++;}
 }
 *opaque=count;*border=edge;return 0;
}
static void src_over(uint8_t *dst,const uint8_t *src){
 /* Straight-alpha Porter-Duff source-over, integer rounded and deterministic. */
 uint32_t sa=src[3],da=dst[3],oa=sa+(da*(255u-sa)+127u)/255u;
 if(!sa)return;
 if(sa==255||da==0){memcpy(dst,src,4);return;}
 for(int k=0;k<3;k++){
  uint32_t numerator=(uint32_t)src[k]*sa*255u+(uint32_t)dst[k]*da*(255u-sa);
  uint32_t denominator=oa*255u;
  dst[k]=(uint8_t)((numerator+denominator/2u)/denominator);
 }
 dst[3]=(uint8_t)oa;
}
int swfrm_stage_render_diagnostic(const swfrm_bank *bank,
 const swfrm_stage_actor *actors,size_t n,const uint8_t *bg,size_t bg_bytes,
 uint8_t *dest,size_t dest_bytes,swfrm_stage_diagnostics *diagnostics){
 item work[SWFRM_STAGE_MAX_ACTORS]={0};uint8_t *stage=NULL;int ret=-1;
 if(!bank||!bank->frames||!actors||!dest||!diagnostics||n==0||n>SWFRM_STAGE_MAX_ACTORS||
    dest_bytes!=PIXEL_BYTES||(bg&&bg_bytes!=PIXEL_BYTES)||(!bg&&bg_bytes))return -1;
 for(size_t i=0;i<n;i++){
  const swfrm_stage_actor *a=actors+i;
  if(!a->geometry_approved||!a->original_sheet_png||
     a->actor_id>=bank->actors||!a->geometry.calibration_present||
     a->geometry.source_w!=140||a->geometry.source_h!=140){ret=-2;goto finish;}
  for(size_t j=0;j<i;j++)if(actors[j].actor_id==a->actor_id){ret=-3;goto finish;}
  const swfrm_frame *f=swfrm_find(bank,a->actor_id,a->sprite_id,a->frame_ordinal);
  if(!f||f->canvas_w!=140||f->canvas_h!=140){ret=-4;goto finish;}
  uint8_t *source=NULL;size_t length=0;
  if(swfrm_compose_png(a->original_sheet_png,f,&source,&length)){ret=-5;goto finish;}
  uint8_t *converted=malloc(length);
  if(!converted){free(source);ret=-6;goto finish;}
  if(swfrm_geometry_transform(source,length,&a->geometry,converted,length)){
    free(source);free(converted);ret=-7;goto finish;
  }
  work[i].a=*a;work[i].pixels=converted;work[i].len=length;
  frame_stats(source,140,140,&work[i].d.source_opaque_pixels,&work[i].d.source_border_pixels);
  frame_stats(converted,140,140,&work[i].d.transformed_opaque_pixels,&work[i].d.transformed_border_pixels);
  free(source);
  if(!work[i].d.source_opaque_pixels||!work[i].d.transformed_opaque_pixels){ret=-8;goto finish;}
 }
 for(size_t i=1;i<n;i++){
  item v=work[i];size_t j=i;
  while(j>0&&cmp_item(&v,&work[j-1])<0){work[j]=work[j-1];j--;}
  work[j]=v;
 }
 stage=malloc(PIXEL_BYTES);if(!stage){ret=-6;goto finish;}
 if(bg)memcpy(stage,bg,PIXEL_BYTES);else memset(stage,0,PIXEL_BYTES);
 for(size_t i=0;i<n;i++){
  const swfrm_stage_actor *a=&work[i].a;
  int32_t pivot_x=a->geometry.source_body_left+a->geometry.source_body_w/2;
  int32_t foot_y=a->geometry.source_body_top+a->geometry.source_body_h-1;
  int32_t origin_x=(int32_t)a->foot_x-pivot_x;
  int32_t origin_y=(int32_t)a->foot_y-foot_y;
  for(int32_t y=0;y<140;y++)for(int32_t x=0;x<140;x++){
   const uint8_t *pixel=work[i].pixels+((size_t)y*140+(size_t)x)*4;
   if(!pixel[3])continue;
   int32_t tx=origin_x+x,ty=origin_y+y;
   if(tx<0||tx>=(int32_t)SWFRM_STAGE_W||ty<0||ty>=(int32_t)SWFRM_STAGE_H){
      work[i].d.cropped_by_viewport=1;continue;
   }
   uint8_t *dst=stage+((size_t)ty*SWFRM_STAGE_W+(size_t)tx)*4;
   src_over(dst,pixel);work[i].d.composited_pixels++;
  }
 }
 memcpy(dest,stage,PIXEL_BYTES);
 for(size_t i=0;i<n;i++){
    /* Restore diagnostic ordering to request order, not z order. */
    for(size_t j=0;j<n;j++)if(work[i].a.actor_id==actors[j].actor_id)diagnostics[j]=work[i].d;
 }
 ret=0;
finish:
 free(stage);
 for(size_t i=0;i<n;i++)free(work[i].pixels);
 return ret;
}
