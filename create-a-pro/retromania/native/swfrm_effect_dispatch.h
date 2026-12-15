#ifndef SWFRM_EFFECT_DISPATCH_H
#define SWFRM_EFFECT_DISPATCH_H
#include "swfrm_match_coordinator.h"
#include <stddef.h>
#include <stdint.h>
/* Explicitly gated, source-neutral effect-state adapter for the CP491 stage.
 * This does not claim that synthetic health/damage values are original gameplay.
 * No effects are inferred from artwork, move names, or collision of pixels. */
#define SWFRM_EFFECT_MAX_HEALTH 1000u
#define SWFRM_EFFECT_MAX_DAMAGE 1000u
#define SWFRM_EFFECT_MAX_STUN 600u
typedef struct {
 uint32_t universal_move_id;
 uint16_t attacker_actor, receiver_actor;
 uint16_t impact_damage, stun_steps;
 uint8_t event_identity_reviewed, impact_model_reviewed, lifecycle_reviewed;
} swfrm_effect_authority;
typedef struct {
 uint16_t actor_id;
 uint16_t health, stun_remaining;
 uint32_t impacts_received, releases_received, recoveries_received;
} swfrm_effect_actor;
typedef struct {
 swfrm_match_coordinator coordinator;
 swfrm_effect_authority active_authorities[SWFRM_COORD_MAX_ACTIONS];
 uint8_t authority_present[SWFRM_COORD_MAX_ACTIONS];
 swfrm_effect_actor actors[SWFRM_COORD_MAX_ACTORS];
} swfrm_effect_runtime;
typedef struct {
 swfrm_coord_sample stage;
 uint16_t health_after[SWFRM_COORD_MAX_ACTORS];
 uint16_t stun_after[SWFRM_COORD_MAX_ACTORS];
 uint8_t health_changed[SWFRM_COORD_MAX_ACTORS];
} swfrm_effect_sample;
enum { SWFRM_EFFECT_OK=0, SWFRM_EFFECT_BAD=-1,
       SWFRM_EFFECT_UNVERIFIED=-2, SWFRM_EFFECT_RENDER_FAILED=-3 };
int swfrm_effect_init(swfrm_effect_runtime *out,const swfrm_bank *bank,
 const swfrm_stage_actor *actors,size_t count);
int swfrm_effect_start(swfrm_effect_runtime *runtime,
 const swfrm_pair *pair,const swfrm_pair_sync_proof *proof,
 uint8_t attacker_slot,uint8_t receiver_slot,
 const swfrm_effect_authority *authority);
int swfrm_effect_step(swfrm_effect_runtime *runtime,
 const uint8_t *background,size_t background_bytes,
 uint8_t *destination,size_t destination_bytes,
 swfrm_stage_diagnostics *diagnostics,size_t diagnostics_capacity,
 swfrm_effect_sample *sample);
#endif
