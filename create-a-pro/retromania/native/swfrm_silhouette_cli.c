#include "swfrm_silhouette.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
static int parse(const char *s,long lo,long hi,long *v){
 char *end=NULL;errno=0;long n=strtol(s,&end,10);
 if(errno||!s[0]||*end||n<lo||n>hi)return -1;*v=n;return 0;
}
int main(int argc,char **argv){
 /* Original source-index / actor fields match CP484 stage CLI exactly. */
 if(argc!=28){fprintf(stderr,"usage: swfrm_silhouette_cli index [actor-id sprite-id ordinal original-sheet bbox-left bbox-top body-w body-h target-w target-h foot-x foot-y z] x2\n");return 2;}
 swfrm_bank bank={0};if(swfrm_open(&bank,argv[1]))return 3;
 swfrm_stage_actor actors[2]={{0}};
 for(int i=0;i<2;i++){
  int k=2+13*i;long v[12];
  for(int j=0;j<12;j++){
   long lo=0,hi=UINT16_MAX;int pos=k+j+(j>=3);
   if(j==1)hi=UINT32_MAX;
   if(j>=9){lo=INT16_MIN;hi=INT16_MAX;}
   if(parse(argv[pos],lo,hi,&v[j])){swfrm_close(&bank);return 2;}
  }
  actors[i].actor_id=(uint16_t)v[0];actors[i].sprite_id=(uint32_t)v[1];actors[i].frame_ordinal=(uint16_t)v[2];
  actors[i].original_sheet_png=argv[k+3];
  actors[i].geometry=(swfrm_geometry_profile){140,140,(uint16_t)v[3],(uint16_t)v[4],(uint16_t)v[5],(uint16_t)v[6],(uint16_t)v[7],(uint16_t)v[8],1};
  actors[i].geometry_approved=1;actors[i].foot_x=(int16_t)v[9];actors[i].foot_y=(int16_t)v[10];actors[i].z_order=(int16_t)v[11];
 }
 swfrm_silhouette_measure m={0};int status=swfrm_measure_source_silhouettes(&bank,actors,&m);
 swfrm_close(&bank);if(status){fprintf(stderr,"silhouette measurement refused: %d\n",status);return 4;}
 printf("{\"source_pixels_a\":%u,\"source_pixels_b\":%u,\"overlap_pixels\":%u,\"aabb_a\":[%u,%u,%u,%u],\"aabb_b\":[%u,%u,%u,%u],\"horizontal_bbox_gap\":%u,\"vertical_bbox_gap\":%u,\"clipped_a\":%u,\"clipped_b\":%u,\"combat_verified\":false}\n",
 m.source_pixels_a,m.source_pixels_b,m.overlap_pixels,m.min_x_a,m.min_y_a,m.max_x_a,m.max_y_a,m.min_x_b,m.min_y_b,m.max_x_b,m.max_y_b,m.horizontal_bbox_gap,m.vertical_bbox_gap,m.clipped_a,m.clipped_b);
 return 0;
}
