#include "pose_engine_probe.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
 cap0_match_actor actors[2];cap0_match_session s;cap0_match_ticket t;
 swf_pose_draw_intent d={0};
 assert(cap0_match_init(&s,actors,2)==CAP0_MATCH_OK);
 swf_pose_engine_observe(0,0,160,180,0,-1);
 assert(swf_pose_engine_counts().raw_events==1);
 swf_pose_engine_probe_attach(&s,987654321,7201);
 assert(cap0_match_bind(&s,0,987654321,7201,44,&t)==CAP0_MATCH_OK);
 swf_pose_engine_observe(0,0,160,180,0,-1);
 assert(swf_pose_engine_last(&d)&&d.donor_id==0);
 swf_pose_engine_observe(0,360,140,185,2,-1);
 assert(swf_pose_engine_last(&d)&&d.anchor_x_scaled_micro==25997044);
 swf_pose_engine_observe(0,360,140,185,2,1);
 assert(swf_pose_engine_counts().rejected==1 && swf_pose_engine_counts().resolved==2);
 assert(cap0_match_unbind(&s,t)==CAP0_MATCH_OK);
 swf_pose_engine_observe(0,0,160,180,0,-1);
 assert(swf_pose_engine_counts().resolved==2);
 swf_pose_engine_probe_detach();
 assert(!swf_pose_engine_last(&d));
 puts("CP407 PASS: real sprite-emission observer, identity-bound, side-effect-free");
 return 0;
}
