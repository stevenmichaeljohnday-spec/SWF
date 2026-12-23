#include "swfrm_geometry.h"
#include "swfrm_clip.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 uint8_t src[20*20*4]={0},out[20*20*4]={0};
 swfrm_geometry_profile p={20,20,6,4,8,12,10,9,1};
 for(int y=4;y<16;y++)for(int x=6;x<14;x++){
  size_t i=((size_t)y*20+x)*4;src[i]=(uint8_t)x;src[i+1]=(uint8_t)y;src[i+2]=99;src[i+3]=255;
 }
 CHECK(swfrm_geometry_transform(src,sizeof src,&p,out,sizeof out)==0);
 CHECK(memcmp(src,out,sizeof src)!=0);
 p.target_body_w=p.source_body_w;p.target_body_h=p.source_body_h;
 CHECK(swfrm_geometry_transform(src,sizeof src,&p,out,sizeof out)==0);
 CHECK(memcmp(src,out,sizeof src)==0);
 p.calibration_present=0;CHECK(swfrm_geometry_transform(src,sizeof src,&p,out,sizeof out)!=0);
 p.calibration_present=1;p.source_body_left=20;
 CHECK(swfrm_geometry_transform(src,sizeof src,&p,out,sizeof out)!=0);
 swfrm_frame frames[3]={{.actor_id=0,.sprite_id=9,.ordinal=0},
                        {.actor_id=0,.sprite_id=9,.ordinal=1},
                        {.actor_id=0,.sprite_id=9,.ordinal=2}};
 swfrm_bank bank={frames,3,1};
 swfrm_clip c={.actor_id=0,.sprite_id=9,.frame_count=3};
 CHECK(swfrm_clip_validate(&bank,&c,0)==0);
 CHECK(swfrm_clip_validate(&bank,&c,1)!=0);
 uint16_t o=77;CHECK(swfrm_clip_frame_at_tick(&bank,&c,0,&o)!=0&&o==77);
 uint16_t durations[]={3,4,5};
 c.durations_ticks=durations;c.timing_verified=1;c.move_verified=1;c.paired_art_verified=1;c.native_event_id=71;
 CHECK(swfrm_clip_validate(&bank,&c,1)==0);
 CHECK(swfrm_clip_frame_at_tick(&bank,&c,0,&o)==0&&o==0);
 CHECK(swfrm_clip_frame_at_tick(&bank,&c,3,&o)==0&&o==1);
 CHECK(swfrm_clip_frame_at_tick(&bank,&c,7,&o)==0&&o==2);
 CHECK(swfrm_clip_frame_at_tick(&bank,&c,12,&o)!=0);
 c.frame_count=2;CHECK(swfrm_clip_validate(&bank,&c,0)!=0);
 c.frame_count=3;c.durations_ticks=NULL;CHECK(swfrm_clip_validate(&bank,&c,1)!=0);
 puts("CP483 PASS geometry and fail-closed source animation event gate");
 return 0;
}
