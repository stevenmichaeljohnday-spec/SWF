#include "cp473_native_pair_timeline.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const char *header="native_frame,slot,wrestler,scene,hotspot_sx,hotspot_sy,world_x16,world_y16,world_z16,cam_x16,cam_y16,landed_flag,state,animation_selector,animation_frame,move_id,reaction_id,partner,hold_count,hit_mask\n";
static void row(FILE *f,int frame,int slot,int partner,int x,int ordinal){
 fprintf(f,"%d,%d,0,0,%d,80,0,0,0,0,0,1,20,20,%d,0,0,%d,0,0\n",frame,slot,x,ordinal,partner);
}
int main(int argc,char **argv){
 assert(argc==1||argc==2);
 swf473_native_timeline_report r={0};
 if(argc==2){
   assert(swf473_analyse_native_csv(argv[1],0,2,&r)==SWF473_OK);
   assert(r.frames_observed==420&&r.mutual_pair_frames==351&&r.pairing_episodes==1);
   assert(r.first_mutual_frame==70&&r.last_mutual_frame==420);
   assert(r.mutual_hotspot_coincidences==351&&r.paired_pose_unchanged_frames==317);
   assert(!r.foot_position_measured&&!r.impact_timing_certified&&!r.gameplay_certified);
 }
 const char *p="/tmp/swf473_synthetic_trace.csv";
 FILE *f=fopen(p,"wb");assert(f);fputs(header,f);
 row(f,1,0,-1,10,0);row(f,1,2,-1,20,0);
 row(f,2,0,2,10,0);row(f,2,2,0,10,0);
 row(f,3,0,2,10,1);row(f,3,2,0,10,1);
 row(f,4,0,-1,10,0);row(f,4,2,-1,20,0);
 fclose(f);
 assert(swf473_analyse_native_csv(p,0,2,&r)==SWF473_OK);
 assert(r.frames_observed==4&&r.mutual_pair_frames==2&&r.pairing_episodes==1);
 assert(r.mutual_hotspot_coincidences==2&&r.slot_a_frame_advances==1);
 swf473_native_timeline_report before=r;
 f=fopen(p,"wb");assert(f);fputs(header,f);row(f,1,0,2,10,0);fclose(f);
 assert(swf473_analyse_native_csv(p,0,2,&r)==SWF473_INCOMPLETE);
 assert(!memcmp(&before,&r,sizeof r));
 f=fopen(p,"wb");assert(f);fputs(header,f);
 row(f,1,0,2,10,0);row(f,1,2,0,10,0);
 row(f,3,0,2,10,1);row(f,3,2,0,10,1);fclose(f);
 assert(swf473_analyse_native_csv(p,0,2,&r)==SWF473_INCOMPLETE);
 assert(!memcmp(&before,&r,sizeof r));
 f=fopen(p,"wb");assert(f);fputs(header,f);
 row(f,1,0,2,10,0);row(f,1,0,2,10,0);row(f,1,2,0,10,0);fclose(f);
 assert(swf473_analyse_native_csv(p,0,2,&r)==SWF473_MALFORMED);
 assert(!memcmp(&before,&r,sizeof r));
 assert(swf473_analyse_native_csv(p,0,0,&r)==SWF473_BAD);
 remove(p);
 puts("CP473 actual native trace + malformed/duplicate/missing/out-of-order tests PASS");
}
