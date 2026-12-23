#include "cp471_ring_source_probe.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static swf468_profile savage(void){
 swf468_request in={0};
 strcpy(in.canonical_key,"randy_savage");in.billed_inches=72;
 in.base_standing_width_41=54;in.base_standing_height_41=99;
 in.reference_pose_measured=in.source_sha256_verified=1;
 swf468_profile result={0};assert(swf468_calibrate(&in,&result)==SWF468_OK);
 return result;
}
int main(void){
 uint32_t art[54*99]={0};art[0]=0xffff0000u;art[98*54+27]=0xffffff00u;
 static uint32_t ring[512*384];
 for(unsigned i=0;i<512*384;i++)ring[i]=0xff0000ffu;
 swf471_preview_request r={0};r.profile=savage();
 r.src_width=54;r.src_height=99;r.view_width=320;r.view_height=240;
 r.source_foot=(swf468_point){27,98};r.native_screen_foot=(swf468_point){160,165};
 swf471_preview_result out={0};out.composited_pixels=777;
 assert(swf471_preview_source_on_native_ring(&r,art,54*99,ring,512*384,&out)==SWF471_NOT_READY);
 assert(out.composited_pixels==777&&ring[0]==0xff0000ffu);
 r.real_native_frame=r.live_match_scene=r.reviewed_source_hash=1;
 assert(swf471_preview_source_on_native_ring(&r,art,54*99,ring,512*384,&out)==SWF471_OK);
 assert(out.native_frame_used&&out.source_geometry_provisional&&
        out.composited_pixels&&out.opaque_source_pixels&&
        !out.gameplay_certified&&!out.native_combat_enabled&&
        !out.foot_contact_certified&&!out.animation_timing_certified);
 r.view_width=512;r.view_height=384;
 assert(swf471_preview_source_on_native_ring(&r,art,54*99,ring,512*384,&out)==SWF471_OK);
 r.profile.target_standing_height=135;
 const swf471_preview_result old=out;const uint32_t before=ring[0];
 assert(swf471_preview_source_on_native_ring(&r,art,54*99,ring,512*384,&out)==SWF471_BAD);
 assert(!memcmp(&out,&old,sizeof out)&&ring[0]==before);
 r.profile=savage();r.native_screen_foot=(swf468_point){-300,-300};
 assert(swf471_preview_source_on_native_ring(&r,art,54*99,ring,512*384,&out)==SWF471_NO_VISIBLE_ART);
 r.native_screen_foot=(swf468_point){160,165};r.reviewed_source_hash=0;
 assert(swf471_preview_source_on_native_ring(&r,art,54*99,ring,512*384,&out)==SWF471_NOT_READY);
 r.reviewed_source_hash=1;r.view_width=513;
 assert(swf471_preview_source_on_native_ring(&r,art,54*99,ring,512*384,&out)==SWF471_BAD);
 puts("CP471 PASS: CP468 calibrated geometry on native-sized buffer; fail closed; combat OFF");
 return 0;
}
