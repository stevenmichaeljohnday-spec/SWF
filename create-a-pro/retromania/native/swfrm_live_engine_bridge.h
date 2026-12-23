#ifndef SWFRM_LIVE_ENGINE_BRIDGE_H
#define SWFRM_LIVE_ENGINE_BRIDGE_H
#include "engine.h"   /* Actual protected CP125 Golden Master native/src/engine.h */
#include "swfrm_engine_clock.h"
#include <stdint.h>
#include <stddef.h>

#define SWFRM_LIVE_MAX_EVENTS SWFRM_ENGINE_MAX_EVENTS
/* One-to-one binding: explicit source actor -> live native engine object.
 * Binding never infers a move from stock animation indices. */
typedef struct {
  uint8_t native_slot;
  uint16_t source_actor_id;
  int native_wrestler_id;
} swfrm_live_binding;
typedef struct {
  swfrm_engine_clock clock;
  swfrm_effect_runtime shadow;
  swfrm_live_binding bind[SWFRM_COORD_MAX_ACTORS];
  size_t count;
  int64_t last_native_frame;
  uint8_t enabled;
} swfrm_live_bridge;
typedef struct {
  uint8_t native_slot;
  uint16_t source_actor_id;
  uint16_t native_health_before, native_health_after;
  uint16_t source_health_before, source_health_after;
  uint16_t proposed_shadow_damage; /* Diagnostic only: NEVER write to eng_obj. */
  uint16_t native_state, native_anim_frame;
  int32_t native_x, native_y, native_z;
} swfrm_live_actor_snapshot;
typedef struct {
  uint32_t source_step;
  uint32_t universal_move_id;
  uint8_t native_attacker_slot, native_receiver_slot;
  uint8_t kind;
} swfrm_live_event;
typedef struct {
  int64_t native_frame;
  uint8_t source_steps;
  size_t event_count;
  swfrm_live_event events[SWFRM_LIVE_MAX_EVENTS];
  swfrm_live_actor_snapshot actors[SWFRM_COORD_MAX_ACTORS];
} swfrm_live_observation;
enum { SWFRM_LIVE_OK=0, SWFRM_LIVE_BAD=-1, SWFRM_LIVE_UNVERIFIED=-2,
       SWFRM_LIVE_UNSAFE_SCENE=-3, SWFRM_LIVE_RENDER_FAILED=-4 };
/* Both snapshots originate from eng_state, never synthetic proxies.
 * Requires opt-in, non-rumble in-ring scene and reviewed actor bindings. */
int swfrm_live_bridge_init(swfrm_live_bridge *out,
 const eng_state *actual,const swfrm_effect_runtime *approved_shadow,
 const swfrm_live_binding *bindings,size_t count,int explicit_opt_in);
/* Observe exactly one completed eng_update step. Transactionally advances
 * the source sidecar, returns native-slot-mapped event intents and renders
 * source preview. Never changes eng_state, dmg, hp, state or input. */
int swfrm_live_bridge_observe(swfrm_live_bridge *bridge,
 const eng_state *before,const eng_state *after,
 const uint8_t *bg,size_t bg_bytes,
 uint8_t *dst,size_t dst_bytes,
 swfrm_stage_diagnostics *diag,size_t diag_capacity,
 swfrm_live_observation *observation);
#endif
