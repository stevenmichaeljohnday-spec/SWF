#ifndef SWFRM_MATCH_COORDINATOR_H
#define SWFRM_MATCH_COORDINATOR_H
#include "swfrm_pair_session.h"
#include <stddef.h>
#include <stdint.h>

/* Diagnostic match-level scheduler. Four approved source actors, at most two
 * non-overlapping authenticated paired actions, one shared game-step clock.
 * No damage, collision, rules, or production-match dispatch is inferred. */
#define SWFRM_COORD_MAX_ACTORS 4u
#define SWFRM_COORD_MAX_ACTIONS 2u
#define SWFRM_COORD_MAX_EVENTS 6u

typedef enum {
 SWFRM_EVENT_CONTACT=1,
 SWFRM_EVENT_RELEASE=2,
 SWFRM_EVENT_RECOVERY=3
} swfrm_coord_event_kind;
typedef struct {
 uint32_t game_step, universal_move_id;
 uint16_t attacker_actor, receiver_actor;
 uint8_t action_slot, kind;
} swfrm_coord_event;
typedef struct {
 uint32_t game_step;
 size_t event_count;
 swfrm_coord_event events[SWFRM_COORD_MAX_EVENTS];
 uint16_t ordinals[SWFRM_COORD_MAX_ACTORS];
 uint8_t terminal_holds[SWFRM_COORD_MAX_ACTORS];
 uint8_t active_action_count;
} swfrm_coord_sample;
typedef struct {
 swfrm_pair_session session;
 uint8_t active, attacker_slot, receiver_slot;
} swfrm_coord_action;
typedef struct {
 const swfrm_bank *bank;
 swfrm_stage_actor actors[SWFRM_COORD_MAX_ACTORS];
 swfrm_coord_action actions[SWFRM_COORD_MAX_ACTIONS];
 size_t actor_count;
 uint32_t game_step;
} swfrm_match_coordinator;
enum { SWFRM_COORD_OK=0,SWFRM_COORD_BAD=-1,
 SWFRM_COORD_BUSY=-2,SWFRM_COORD_UNVERIFIED=-3,
 SWFRM_COORD_RENDER_ERROR=-4,SWFRM_COORD_OVERFLOW=-5 };

int swfrm_coord_init(swfrm_match_coordinator *out,const swfrm_bank *bank,
 const swfrm_stage_actor *actors,size_t count);
/* Start a source-authenticated action at this match step. No overlap is allowed
 * for either wrestler, including if multiple actor slots use one source ID. */
int swfrm_coord_start(swfrm_match_coordinator *match,
 const swfrm_pair *pair,const swfrm_pair_sync_proof *proof,
 uint8_t attacker_slot,uint8_t receiver_slot);
/* Transactional render + gameplay-event scheduling: if any source PNG,
 * geometry, frame or compositor check fails, every caller output and
 * coordinator clock/action state remains unchanged. The consumer may handle
 * explicit events only after this function returns OK. */
int swfrm_coord_step(swfrm_match_coordinator *match,
 const uint8_t *background,size_t background_bytes,
 uint8_t *destination,size_t destination_bytes,
 swfrm_stage_diagnostics *diagnostics,size_t diagnostics_capacity,
 swfrm_coord_sample *sample);
#endif
