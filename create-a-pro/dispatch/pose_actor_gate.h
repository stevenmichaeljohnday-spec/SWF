#ifndef SWF_CP408_POSE_ACTOR_GATE_H
#define SWF_CP408_POSE_ACTOR_GATE_H
#include "pose_dispatch.h"
#include <stdint.h>
#include <stdbool.h>
/* Explicit independent roster authorisation: never infer performer identity
 * from a sprite filename, stock wrestler or existing game object. */
/* The supplied native engine reserves 0..11 for stock and 12..43 for
 * borrowed clone rows. 44+ is an independent-package namespace, but is
 * NOT yet accepted by the legacy engine: ENG_WS_EXT_MAX is 44 exclusive. */
#define SWF_GATE_INDEPENDENT_PKG_MIN 44u
typedef enum {
  SWF_GATE_OK=0, SWF_GATE_NULL, SWF_GATE_UNREGISTERED,
  SWF_GATE_STALE, SWF_GATE_STOCK, SWF_GATE_ENGINE_MISMATCH,
  SWF_GATE_ASSETS_UNVERIFIED, SWF_GATE_POSE_REFUSED
} swf_gate_status;
typedef struct {
  const cap0_match_session *session;
  cap0_match_ticket ticket;
  uint64_t performer_id;
  uint32_t config_id, package_id;
  /* Source manifest has been verified independently on the intended machine.
   * This flag is a caller assertion, not a substitute for pixel inspection. */
  bool donor_assets_verified;
  bool registered;
  uint64_t observed, resolved, rejected;
  swf_pose_draw_intent last;
  bool has_last;
} swf_pose_actor_gate;
swf_gate_status swf_pose_gate_register(swf_pose_actor_gate *g,
  const cap0_match_session *session,cap0_match_ticket ticket,
  uint64_t performer_id,uint32_t config_id, bool donor_assets_verified);
void swf_pose_gate_detach(swf_pose_actor_gate *g);
swf_gate_status swf_pose_gate_observe(swf_pose_actor_gate *g,
  unsigned actor_index,bool engine_active,int engine_wrestler,
  unsigned pose_word,int sx,int sy,unsigned sprite_list,int partner,
  swf_pose_draw_intent *out);
/* Optional, explicitly attached match-scoped observer. It never mutates
 * native engine state, sprites, gameplay, timing or camera coordinates. */
void swf_pose_gate_native_attach(swf_pose_actor_gate *g);
void swf_pose_gate_native_detach(void);
void swf_pose_gate_native_observe(unsigned actor_index,int engine_active,
  int engine_wrestler,unsigned pose_word,int sx,int sy,
  unsigned sprite_list,int partner);
#endif
