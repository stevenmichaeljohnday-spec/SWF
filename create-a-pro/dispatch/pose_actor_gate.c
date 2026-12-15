#include "pose_actor_gate.h"
#include <string.h>
#include <limits.h>
static swf_pose_actor_gate *active_native_gate;
void swf_pose_gate_detach(swf_pose_actor_gate *g) {
  if (!g) return;
  if (active_native_gate==g) active_native_gate=0;
  memset(g,0,sizeof *g);
}
swf_gate_status swf_pose_gate_register(swf_pose_actor_gate *g,
  const cap0_match_session *session,cap0_match_ticket ticket,
  uint64_t performer_id,uint32_t config_id,bool verified) {
  if (!g || !session) return SWF_GATE_NULL;
  /* Only an authoritative, live CP390 ticket can establish the roster ID. */
  const cap0_match_actor *actor=cap0_match_get(session,ticket);
  if (!actor || actor->performer_id!=performer_id ||
      actor->config_id!=config_id) return SWF_GATE_STALE;
  if (actor->package_id<SWF_GATE_INDEPENDENT_PKG_MIN || actor->package_id>INT_MAX)
      return SWF_GATE_STOCK;
  swf_pose_actor_gate result={0};
  result.session=session;result.ticket=ticket;
  result.performer_id=performer_id;result.config_id=config_id;
  result.package_id=actor->package_id;
  result.donor_assets_verified=verified;result.registered=true;
  if (active_native_gate==g) active_native_gate=0;
  *g=result;
  return verified?SWF_GATE_OK:SWF_GATE_ASSETS_UNVERIFIED;
}
swf_gate_status swf_pose_gate_observe(swf_pose_actor_gate *g,
  unsigned actor_index,bool engine_active,int engine_wrestler,
  unsigned pose_word,int sx,int sy,unsigned list,int partner,
  swf_pose_draw_intent *out) {
  if(!g || !out) return SWF_GATE_NULL;
  if(!g->registered || !g->session) return SWF_GATE_UNREGISTERED;
  g->observed++;
  const cap0_match_actor *actor=cap0_match_get(g->session,g->ticket);
  if(!actor || actor->performer_id!=g->performer_id ||
     actor->config_id!=g->config_id || actor->package_id!=g->package_id) {
      g->rejected++;g->has_last=false;return SWF_GATE_STALE;
  }
  if (!g->donor_assets_verified) {
      g->rejected++;g->has_last=false;return SWF_GATE_ASSETS_UNVERIFIED;
  }
  if (!engine_active || actor_index!=g->ticket.actor ||
      engine_wrestler<0 || (uint32_t)engine_wrestler!=g->package_id) {
      g->rejected++;g->has_last=false;return SWF_GATE_ENGINE_MISMATCH;
  }
  swf_pose_draw_intent intent;
  if(swf_pose_dispatch_capture(g->session,g->ticket,g->performer_id,
     g->config_id,pose_word,sx,sy,list,partner,&intent)!=SWF_DISPATCH_OK) {
      g->rejected++;g->has_last=false;return SWF_GATE_POSE_REFUSED;
  }
  *out=intent;g->last=intent;g->has_last=true;g->resolved++;
  return SWF_GATE_OK;
}
void swf_pose_gate_native_attach(swf_pose_actor_gate *g) {
  /* Never publish a gate without an explicitly bound, verified donor. */
  active_native_gate=g && g->registered && g->donor_assets_verified ? g : 0;
}
void swf_pose_gate_native_detach(void) { active_native_gate=0; }
void swf_pose_gate_native_observe(unsigned actor,int active,int wrestler,
 unsigned pose_word,int sx,int sy,unsigned list,int partner) {
  if(!active_native_gate) return;
  swf_pose_draw_intent discard;
  (void)swf_pose_gate_observe(active_native_gate,actor,active!=0,wrestler,
    pose_word,sx,sy,list,partner,&discard);
}
