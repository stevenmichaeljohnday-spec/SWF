#ifndef SWFRM_PAIR_SESSION_H
#define SWFRM_PAIR_SESSION_H
#include "swfrm_pair.h"
#include "swfrm_stage.h"
#include <stddef.h>
#include <stdint.h>
/* Game-step clock: independent actor timelines and explicit paired events.
 * Evidence flags are external reviewer assertions, never inferred from
 * sprite names, authored defaults, pixel overlap or candidate counts. */
typedef struct {
 uint32_t tick;
 uint16_t attacker_ordinal, receiver_ordinal;
} swfrm_sync_anchor;
typedef struct {
 swfrm_sync_anchor contact, release;
 uint32_t end_tick;
 uint8_t event_anchors_authenticated;
 uint8_t attacker_terminal_hold_authenticated;
 uint8_t receiver_terminal_hold_authenticated;
} swfrm_pair_sync_proof;
typedef struct {
 const swfrm_bank *bank;
 swfrm_pair pair;
 swfrm_pair_sync_proof proof;
 uint32_t next_tick;
 uint8_t active;
} swfrm_pair_session;
typedef struct {
 uint32_t tick, universal_move_id;
 uint16_t attacker_ordinal, receiver_ordinal;
 uint8_t impact_now, release_now, recovery_complete;
 uint8_t attacker_terminal_hold, receiver_terminal_hold;
} swfrm_pair_sample;
enum {SWFRM_SESSION_OK=0,SWFRM_SESSION_INVALID=-1,
      SWFRM_SESSION_UNVERIFIED=-2,SWFRM_SESSION_FINISHED=-3,
      SWFRM_SESSION_RENDER_FAILED=-4};
int swfrm_pair_session_start(const swfrm_bank *bank,const swfrm_pair *pair,
 const swfrm_pair_sync_proof *proof,swfrm_pair_session *out);
int swfrm_pair_session_peek(const swfrm_pair_session *session,swfrm_pair_sample *out);
int swfrm_pair_session_advance(swfrm_pair_session *session,swfrm_pair_sample *out);
/* Native stage bridge. Reviewed coordinates and geometry are caller supplied;
 * this does not automatically approve hitboxes, arena or damage logic.
 * Output and clock remain unchanged on failure. */
int swfrm_pair_session_render_next(swfrm_pair_session *session,
 const swfrm_stage_actor actors[2],const uint8_t *background,size_t background_bytes,
 uint8_t *destination,size_t destination_bytes,swfrm_stage_diagnostics diagnostics[2],
 swfrm_pair_sample *sample);
#endif
