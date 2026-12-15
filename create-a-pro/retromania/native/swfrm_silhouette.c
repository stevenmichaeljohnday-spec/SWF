#include "swfrm_silhouette.h"
#include <stdlib.h>
#include <string.h>
#define NPIX ((size_t)SWFRM_STAGE_W * SWFRM_STAGE_H)
typedef struct {
 uint8_t *mask;
 uint32_t area;
 uint16_t min_x,min_y,max_x,max_y;
 uint8_t clipped;
} occupancy;
static int build_mask(const swfrm_bank *bank,const swfrm_stage_actor *a,occupancy *o){
 if(!bank||!a||!o||!bank->frames||!a->geometry_approved||
    !a->geometry.calibration_present||!a->original_sheet_png||
    a->geometry.source_w!=140||a->geometry.source_h!=140||
    a->actor_id>=bank->actors)return -1;
 const swfrm_frame *f=swfrm_find(bank,a->actor_id,a->sprite_id,a->frame_ordinal);
 if(!f||f->canvas_w!=140||f->canvas_h!=140)return -2;
 uint8_t *src=NULL,*converted=NULL;size_t size=0;
 if(swfrm_compose_png(a->original_sheet_png,f,&src,&size))return -3;
 converted=malloc(size);
 if(!converted){free(src);return -4;}
 if(swfrm_geometry_transform(src,size,&a->geometry,converted,size)){
  free(src);free(converted);return -5;
 }
 free(src);
 o->mask=calloc(NPIX,1);
 if(!o->mask){free(converted);return -4;}
 o->min_x=SWFRM_STAGE_W;o->min_y=SWFRM_STAGE_H;
 int32_t px=a->geometry.source_body_left+(int32_t)a->geometry.source_body_w/2;
 int32_t py=a->geometry.source_body_top+(int32_t)a->geometry.source_body_h-1;
 int32_t bx=(int32_t)a->foot_x-px,by=(int32_t)a->foot_y-py;
 for(int32_t y=0;y<140;y++)for(int32_t x=0;x<140;x++){
  if(!converted[((size_t)y*140+(size_t)x)*4+3])continue;
  int32_t dx=bx+x,dy=by+y;
  if(dx<0||dy<0||dx>=(int32_t)SWFRM_STAGE_W||dy>=(int32_t)SWFRM_STAGE_H){o->clipped=1;continue;}
  o->mask[(size_t)dy*SWFRM_STAGE_W+(size_t)dx]=1;
  o->area++;
  if(dx<o->min_x)o->min_x=(uint16_t)dx;
  if(dy<o->min_y)o->min_y=(uint16_t)dy;
  if(dx>o->max_x)o->max_x=(uint16_t)dx;
  if(dy>o->max_y)o->max_y=(uint16_t)dy;
 }
 free(converted);
 return o->area?0:-6;
}
static uint16_t gap(uint16_t a0,uint16_t a1,uint16_t b0,uint16_t b1){
 if(a1<b0)return (uint16_t)(b0-a1-1);
 if(b1<a0)return (uint16_t)(a0-b1-1);
 return 0;
}
int swfrm_measure_source_silhouettes(const swfrm_bank *bank,
 const swfrm_stage_actor actors[2],swfrm_silhouette_measure *out){
 occupancy o[2]={{0}};swfrm_silhouette_measure m={0};int result=-1;
 if(!bank||!actors||!out||actors[0].actor_id==actors[1].actor_id)return -1;
 for(size_t i=0;i<2;i++){
  result=build_mask(bank,&actors[i],&o[i]);
  if(result)goto cleanup;
  if(o[i].clipped){result=-7;goto cleanup;}
 }
 for(size_t i=0;i<NPIX;i++)if(o[0].mask[i]&&o[1].mask[i])m.overlap_pixels++;
 m.source_pixels_a=o[0].area;m.source_pixels_b=o[1].area;
 m.min_x_a=o[0].min_x;m.min_y_a=o[0].min_y;m.max_x_a=o[0].max_x;m.max_y_a=o[0].max_y;
 m.min_x_b=o[1].min_x;m.min_y_b=o[1].min_y;m.max_x_b=o[1].max_x;m.max_y_b=o[1].max_y;
 m.horizontal_bbox_gap=gap(o[0].min_x,o[0].max_x,o[1].min_x,o[1].max_x);
 m.vertical_bbox_gap=gap(o[0].min_y,o[0].max_y,o[1].min_y,o[1].max_y);
 m.clipped_a=o[0].clipped;m.clipped_b=o[1].clipped;
 *out=m;result=0;
cleanup:
 free(o[0].mask);free(o[1].mask);return result;
}
