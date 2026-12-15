#include "swfrm_pair_diagnostic.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#define MUST(x) do{if(!(x)){fprintf(stderr,"FAIL %s line %d\n",#x,__LINE__);return 1;}}while(0)
int main(int argc,char **argv){
 if(argc!=3)return 2;
 swfrm_bank b={0};MUST(swfrm_open(&b,argv[1])==0);
 swfrm_pair pair={0};
 pair.attacker=(swfrm_clip){.actor_id=0,.sprite_id=11,.frame_count=1};
 pair.receiver=(swfrm_clip){.actor_id=1,.sprite_id=22,.frame_count=1};
 pair.source_name_correspondence=1;
 swfrm_stage_actor a[2]={0};
 for(int i=0;i<2;i++){
    a[i].actor_id=(uint16_t)i;
    a[i].sprite_id=(uint32_t)(i==0?11:22);
    a[i].frame_ordinal=0;
    a[i].original_sheet_png=argv[2];
    a[i].geometry=(swfrm_geometry_profile){140,140,50,30,50,100,50,100,1};
    a[i].foot_x=(int16_t)(i?163:150);
    a[i].foot_y=180;
    a[i].z_order=(int16_t)i;
    a[i].geometry_approved=1;
 }
 size_t bytes=(size_t)SWFRM_STAGE_W*SWFRM_STAGE_H*4;
 uint8_t *out=malloc(bytes);MUST(out!=NULL);
 memset(out,0xA5,bytes);
 swfrm_pair_diagnostic d={0};
 MUST(swfrm_pair_diagnostic_frame(&b,&pair,0,a,NULL,0,out,bytes,&d)==0);
 MUST(d.source_ordinal_verified==1&&d.ordinal==0);
 MUST(!d.gameplay_authorized&&!d.spatial_overlap_is_hit);
 MUST(d.silhouette.source_pixels_a==16&&d.silhouette.source_pixels_b==16);
 MUST(d.silhouette.overlap_pixels==0);
 for(int fail=0;fail<6;fail++){
   swfrm_stage_actor old[2]={a[0],a[1]};
   swfrm_pair p=pair;
   int ord=0;size_t size=bytes;
   switch(fail){
     case 0:ord=1;break;
     case 1:a[1].sprite_id=11;break;
     case 2:a[0].geometry_approved=0;break;
     case 3:a[0].foot_x=-100;break;
     case 4:a[1].actor_id=0;break;
     case 5:a[0].original_sheet_png="/definitely/not/a/sheet.png";break;
   }
   memset(out,0xA5,bytes);memset(&d,0xCC,sizeof d);
   uint8_t d_backup[sizeof d];memcpy(d_backup,&d,sizeof d);
   MUST(swfrm_pair_diagnostic_frame(&b,&p,(uint16_t)ord,a,NULL,0,out,size,&d)!=0);
   for(size_t k=0;k<bytes;k++)MUST(out[k]==0xA5);
   MUST(memcmp(d_backup,&d,sizeof d)==0);
   a[0]=old[0];a[1]=old[1];
 }
 free(out);swfrm_close(&b);
 puts("CP487 PASS source pair diagnostic, pixel-space measurement, six atomic refusal cases");
 return 0;
}
