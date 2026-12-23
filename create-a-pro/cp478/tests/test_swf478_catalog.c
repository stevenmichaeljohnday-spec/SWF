#include "swf478_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void run_one(swf478_source type){
 uint8_t pix[8*8*4];
 for(size_t i=0;i<sizeof pix;i++)pix[i]=(uint8_t)i;
 swf477_image atlas={8,8,sizeof pix,pix};
 swf478_atlas_pin pin={8,8,swf477_fnv64(pix,sizeof pix)};
 swf476_profile p={2,2,4,6};
 swf478_frame_record frames[3]={
  {.ordinal=0,.duration_ticks=3,.source_geometry={2,2,{1,1},{1,0},{1,1},{0,0,2,2}}},
  {.ordinal=1,.atlas_x=2,.atlas_y=1,.duration_ticks=4,.source_geometry={3,2,{1,1},{2,0},{1,1},{0,0,3,2}}},
  {.ordinal=2,.atlas_y=3,.duration_ticks=7,.source_geometry={2,3,{1,2},{1,1},{1,2},{0,0,2,3}}}
 };
 swf478_clip clip={type,13,17,23,3,frames,0,0};
 uint32_t ticks=0;
 assert(swf478_validate_clip(&clip,&pin,&atlas,&p,0,&ticks)==0&&ticks==14);
 assert(swf478_validate_clip(&clip,&pin,&atlas,&p,1,&ticks)==SWF478_UNVERIFIED);
 swf478_sample s={0};
 assert(!swf478_sample_clip(&clip,&pin,&atlas,&p,3,0,&s));
 assert(s.frame_index==1&&s.local_tick==0&&s.target_geometry.width==6);
 assert(!memcmp(s.source_pixels.rgba,pix+(1*8+2)*4,12));
 swf478_release_sample(&s);
 assert(!swf478_sample_clip(&clip,&pin,&atlas,&p,7,0,&s));
 assert(s.frame_index==2&&s.target_geometry.height==9);
 swf478_release_sample(&s);
 assert(swf478_sample_clip(&clip,&pin,&atlas,&p,14,0,&s)==SWF478_OUTSIDE_CLIP);
 ++pin.rgba_fnv64;
 assert(swf478_validate_clip(&clip,&pin,&atlas,&p,0,0)==SWF478_PIN_MISMATCH);
 --pin.rgba_fnv64;
 frames[1].atlas_x=7;
 assert(swf478_validate_clip(&clip,&pin,&atlas,&p,0,0)==SWF478_INVALID);
 frames[1].atlas_x=2;
 frames[1].duration_ticks=36000;
 assert(swf478_validate_clip(&clip,&pin,&atlas,&p,0,0)==SWF478_INVALID);
 frames[1].duration_ticks=4;
 swf_move_event e={.source_actor_id=13,.source_animation_id=17,.native_event_id=23,
  .active_frame_count=14,.phase_frames={0,2,4,7,10}};
 assert(swf478_validate_move_bridge(&clip,&e,14,0)==SWF478_OK);
 assert(swf478_validate_move_bridge(&clip,&e,14,1)==SWF478_UNVERIFIED);
 e.verified_mapping=e.verified_attack_art=e.verified_victim_art=1;
 clip.verified_provenance=clip.verified_crosswalk=1;
 assert(swf478_validate_move_bridge(&clip,&e,14,1)==SWF478_UNVERIFIED);
 for(int i=0;i<3;i++)frames[i].measured_crop=frames[i].measured_landmarks=frames[i].measured_duration=1;
 assert(swf478_validate_move_bridge(&clip,&e,14,1)==SWF478_OK);
 assert(swf478_sample_clip(&clip,&pin,&atlas,&p,6,1,&s)==SWF478_OK);
 swf478_release_sample(&s);
 /* Flags here are exclusively synthetic test fixtures, not donor approvals. */
}
int main(void){
 for(int k=1;k<=4;k++)run_one((swf478_source)k);
 puts("CP478 source catalog synthetic tests PASS (4 libraries, timing, crop, move crosswalk, gates)");
 return 0;
}
