#ifndef SWFRM_PAIR_H
#define SWFRM_PAIR_H
#include "swfrm_clip.h"
#include <stdint.h>
/* Source association and gameplay certification are intentionally separate.
 * Matching names/lengths never authenticates timing, contacts or moves. */
typedef struct {
  swfrm_clip attacker, receiver;
  uint8_t source_name_correspondence;
  uint8_t animator_pair_reviewed;
  uint8_t source_timing_authenticated;
  uint8_t source_contact_authenticated;
  uint8_t move_library_binding_authenticated;
  uint32_t universal_move_id;
} swfrm_pair;
/* Preview: requires intact authentic original source ordinals for BOTH,
 * distinct performers, matching move names and equal frame counts.
 * This is an ordinal scrub, explicitly NOT real source timing. */
int swfrm_pair_preview_validate(const swfrm_bank *bank,const swfrm_pair *pair);
int swfrm_pair_preview_at_ordinal(const swfrm_bank *bank,const swfrm_pair *pair,
    uint16_t ordinal,uint16_t *attacker_frame,uint16_t *receiver_frame);
/* Gameplay requires independently authenticated per-actor timings, source
 * contact and animation review and explicit Universal Move Library ID. */
int swfrm_pair_gameplay_validate(const swfrm_bank *bank,const swfrm_pair *pair);
int swfrm_pair_gameplay_at_tick(const swfrm_bank *bank,const swfrm_pair *pair,
    uint32_t tick,uint16_t *attacker_frame,uint16_t *receiver_frame);
#endif
