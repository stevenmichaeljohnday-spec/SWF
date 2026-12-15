#include "swfrm_stage.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>
#include <limits.h>
static int get(const char *s,long low,long hi,long *v){
 char *end=NULL;errno=0;long n=strtol(s,&end,10);
 if(errno||!s[0]||*end||n<low||n>hi)return -1;
 *v=n;return 0;
}
int main(int argc,char **argv){
 if(argc<5){fprintf(stderr,"usage: swfrm_stage_cli BANK OUTPUT ACTOR_COUNT [13 actor fields: actor_id sprite_id ordinal sheet bbox_x bbox_y bbox_w bbox_h target_w target_h foot_x foot_y z]\n");return 2;}
 long n=0;if(get(argv[3],1,SWFRM_STAGE_MAX_ACTORS,&n)||argc!=4+13*n)return 2;
 swfrm_stage_actor a[SWFRM_STAGE_MAX_ACTORS]={{0}};
 for(int i=0;i<n;i++){
  int off=4+13*i;long val[12]={0};
  const long mn[12]={0,0,0,0,0,1,1,1,1,INT16_MIN,INT16_MIN,INT16_MIN};
  const long mx[12]={UINT16_MAX,UINT32_MAX,UINT16_MAX,UINT16_MAX,UINT16_MAX,UINT16_MAX,UINT16_MAX,UINT16_MAX,UINT16_MAX,INT16_MAX,INT16_MAX,INT16_MAX};
  /* Field 3 is sheet pathname. */
  for(int j=0;j<12;j++){
   int field=off+j+(j>=3);
   if(get(argv[field],mn[j],mx[j],&val[j]))return 2;
  }
  a[i].actor_id=(uint16_t)val[0];a[i].sprite_id=(uint32_t)val[1];a[i].frame_ordinal=(uint16_t)val[2];
  a[i].original_sheet_png=argv[off+3];
  /* Original idle bbox pivot is preserved across all action frames. */
  a[i].geometry=(swfrm_geometry_profile){140,140,(uint16_t)val[3],(uint16_t)val[4],
   (uint16_t)val[5],(uint16_t)val[6],(uint16_t)val[7],(uint16_t)val[8],1};
  a[i].foot_x=(int16_t)val[9];a[i].foot_y=(int16_t)val[10];a[i].z_order=(int16_t)val[11];
  a[i].geometry_approved=1;
 }
 swfrm_bank bank={0};if(swfrm_open(&bank,argv[1]))return 3;
 size_t bytes=SWFRM_STAGE_W*SWFRM_STAGE_H*4u;
 uint8_t *back=malloc(bytes),*out=malloc(bytes);
 if(!back||!out){free(back);free(out);swfrm_close(&bank);return 4;}
 /* Visual diagnostic backdrop: neutral solid, NOT a sourced arena. */
 for(uint32_t y=0;y<SWFRM_STAGE_H;y++)for(uint32_t x=0;x<SWFRM_STAGE_W;x++){
   size_t o=((size_t)y*SWFRM_STAGE_W+x)*4;
   back[o]=(uint8_t)(y>=190?39:21);
   back[o+1]=(uint8_t)(y>=190?42:24);
   back[o+2]=(uint8_t)(y>=190?46:30);
   back[o+3]=255;
 }
 swfrm_stage_diagnostics dg[SWFRM_STAGE_MAX_ACTORS]={{0}};
 int rc=swfrm_stage_render_diagnostic(&bank,a,(size_t)n,back,bytes,out,bytes,dg);
 if(rc){fprintf(stderr,"Native stage refused frame: %d\n",rc);free(back);free(out);swfrm_close(&bank);return 5;}
 FILE *f=fopen(argv[2],"wb");if(!f){free(back);free(out);swfrm_close(&bank);return 6;}
 int ok=fwrite(out,1,bytes,f)==bytes;fclose(f);
 for(int i=0;i<n;i++)fprintf(stderr,"actor=%u source=%u transformed=%u drawn=%u border=%u/%u clip=%u\n",
   a[i].actor_id,dg[i].source_opaque_pixels,dg[i].transformed_opaque_pixels,dg[i].composited_pixels,
   dg[i].source_border_pixels,dg[i].transformed_border_pixels,dg[i].cropped_by_viewport);
 free(back);free(out);swfrm_close(&bank);return ok?0:7;
}
