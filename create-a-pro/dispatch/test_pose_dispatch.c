#include "pose_dispatch.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
int main(void) {
 cap0_match_actor actors[2];cap0_match_session s;cap0_match_ticket t,u;
 swf_pose_draw_intent d={0};swf_hist_pose hp;swf_hist_anchor anchor;
 assert(cap0_match_init(&s,actors,2)==CAP0_MATCH_OK);
 assert(swf_hist_count()==189 && swf_pose_asset_count()==104);
 assert(cap0_match_bind(&s,0,1090001,8510,44,&t)==CAP0_MATCH_OK);
 size_t mapped=0;
 for(unsigned pose=0;pose<=535;pose++) {
   if(swf_hist_lookup(pose,&hp,&anchor)==SWF_HIST_NOT_FOUND)continue;
   assert(swf_pose_dispatch_capture(&s,t,1090001,8510,pose,160,220,0,-1,&d)==SWF_DISPATCH_OK);
   assert(d.native_pose==pose && d.donor_id==hp.donor_sprite_id);
   assert(d.draw_w==((unsigned)d.source_w*41u+50u)/100u);
   assert(d.draw_h==((unsigned)d.source_h*41u+50u)/100u);
   assert(d.private_donor_filename && *d.private_donor_filename);
   mapped++;
 }
 assert(mapped==189);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,0,160,220,0,-1,&d)==SWF_DISPATCH_OK);
 assert(d.donor_id==0 && !strcmp(d.private_donor_filename,"idle.sst") && d.draw_w==54 && d.draw_h==99);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,360,160,220,2,-1,&d)==SWF_DISPATCH_OK && d.anchor_x_scaled_micro==25997044);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,361,160,220,1,-1,&d)==SWF_DISPATCH_OK && d.anchor_x_scaled_micro==45677048);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,0x8000u,160,220,4,-1,&d)==SWF_DISPATCH_OK && d.flipped);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,0x7fffu,160,220,0,-1,&d)==SWF_DISPATCH_HIDDEN);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,0,160,220,3,-1,&d)==SWF_DISPATCH_BAD_LIST);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,0,160,220,0,1,&d)==SWF_DISPATCH_PAIRED_UNVERIFIED);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,9999,160,220,0,-1,&d)==SWF_DISPATCH_UNMAPPED);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8511,0,160,220,0,-1,&d)==SWF_DISPATCH_STALE);
 assert(cap0_match_unbind(&s,t)==CAP0_MATCH_OK);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,0,160,220,0,-1,&d)==SWF_DISPATCH_STALE);
 assert(cap0_match_bind(&s,0,1090001,8510,44,&u)==CAP0_MATCH_OK && u.generation!=t.generation);
 assert(swf_pose_dispatch_capture(&s,t,1090001,8510,0,160,220,0,-1,&d)==SWF_DISPATCH_STALE);
 puts("CP407 PASS: 189 historical native poses, 104 assets, 41% scaled, identity/list/partner guards");
 return 0;
}
