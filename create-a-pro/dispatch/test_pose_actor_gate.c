#include "pose_actor_gate.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
int main(void) {
  cap0_match_actor memory[3]; cap0_match_session session;
  cap0_match_ticket ticket,next;swf_pose_actor_gate gate={0};
  swf_pose_draw_intent draw={0};
  assert(cap0_match_init(&session,memory,3)==CAP0_MATCH_OK);
  assert(swf_pose_gate_register(&gate,&session,(cap0_match_ticket){0,1},123,8502,true)==SWF_GATE_STALE);
  /* No fabricated stock OR reused legacy clone avatar gets labelled Savage. */
  cap0_match_ticket clone;
  assert(cap0_match_bind(&session,1,123,8503,43,&clone)==CAP0_MATCH_OK);
  assert(swf_pose_gate_register(&gate,&session,clone,123,8503,true)==SWF_GATE_STOCK);
  assert(cap0_match_unbind(&session,clone)==CAP0_MATCH_OK);
  assert(cap0_match_bind(&session,0,123,8502,44,&ticket)==CAP0_MATCH_OK);
  assert(swf_pose_gate_register(&gate,&session,ticket,123,8503,true)==SWF_GATE_STALE);
  assert(swf_pose_gate_register(&gate,&session,ticket,123,8502,false)==SWF_GATE_ASSETS_UNVERIFIED);
  assert(swf_pose_gate_observe(&gate,0,true,44,0,160,200,0,-1,&draw)==SWF_GATE_ASSETS_UNVERIFIED);
  assert(swf_pose_gate_register(&gate,&session,ticket,123,8502,true)==SWF_GATE_OK);
  assert(swf_pose_gate_observe(&gate,0,true,0,0,160,200,0,-1,&draw)==SWF_GATE_ENGINE_MISMATCH);
  assert(swf_pose_gate_observe(&gate,0,true,11,0,160,200,0,-1,&draw)==SWF_GATE_ENGINE_MISMATCH);
  assert(swf_pose_gate_observe(&gate,0,false,44,0,160,200,0,-1,&draw)==SWF_GATE_ENGINE_MISMATCH);
  assert(swf_pose_gate_observe(&gate,1,true,44,0,160,200,0,-1,&draw)==SWF_GATE_ENGINE_MISMATCH);
  assert(!gate.has_last);
  assert(swf_pose_gate_observe(&gate,0,true,44,0,160,200,0,-1,&draw)==SWF_GATE_OK);
  assert(draw.donor_id==0 && draw.actor_index==0 && draw.generation==ticket.generation);
  assert(!strcmp(draw.private_donor_filename,"idle.sst"));
  assert(swf_pose_gate_observe(&gate,0,true,44,360,160,200,2,-1,&draw)==SWF_GATE_OK);
  assert(draw.anchor_x_scaled_micro==25997044);
  assert(swf_pose_gate_observe(&gate,0,true,44,0,160,200,0,1,&draw)==SWF_GATE_POSE_REFUSED);
  assert(swf_pose_gate_observe(&gate,0,true,44,0x7fff,160,200,0,-1,&draw)==SWF_GATE_POSE_REFUSED);
  assert(!gate.has_last);
  swf_pose_gate_native_attach(&gate);
  swf_pose_gate_native_observe(0,1,44,0,160,200,0,-1);
  assert(gate.has_last && gate.last.donor_id==0);
  swf_pose_gate_native_observe(0,1,3,0,160,200,0,-1);
  assert(!gate.has_last);
  assert(cap0_match_unbind(&session,ticket)==CAP0_MATCH_OK);
  assert(swf_pose_gate_observe(&gate,0,true,44,0,160,200,0,-1,&draw)==SWF_GATE_STALE);
  assert(cap0_match_bind(&session,0,123,8502,44,&next)==CAP0_MATCH_OK);
  assert(next.generation!=ticket.generation);
  assert(swf_pose_gate_observe(&gate,0,true,44,0,160,200,0,-1,&draw)==SWF_GATE_STALE);
  swf_pose_gate_native_detach();
  assert(swf_pose_gate_register(&gate,&session,next,123,8502,true)==SWF_GATE_OK);
  for(unsigned i=0;i<50000;i++) {
      swf_gate_status state=swf_pose_gate_observe(&gate,0,true,44,i%2?1:0,
          (int)(i%320),185,0,-1,&draw);
      assert(state==SWF_GATE_OK);
      assert(draw.donor_id==(i%2?1:0));
  }
  assert(gate.resolved==50000 && gate.rejected==0);
  swf_pose_gate_detach(&gate);
  assert(swf_pose_gate_observe(&gate,0,true,44,0,160,200,0,-1,&draw)==SWF_GATE_UNREGISTERED);
  printf("CP408 PASS: native package handshake, original source 41pct, 50000 frames, stock/partner/hidden/stale-generation fail closed\n");
}
