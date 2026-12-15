#ifndef SWFRM_CLIP_H
#define SWFRM_CLIP_H
#include "swfrm_native.h"
#include <stdint.h>
/* Original source order is guaranteed; original timings / paired native
 * action routes must be independently authenticated before gameplay. */
typedef struct {
 uint16_t actor_id;
 uint32_t sprite_id;
 uint16_t frame_count;
 uint32_t native_event_id;
 const uint16_t *durations_ticks;
 uint8_t timing_verified,move_verified,paired_art_verified;
} swfrm_clip;
int swfrm_clip_validate(const swfrm_bank *,const swfrm_clip *,int require_gameplay);
int swfrm_clip_frame_at_tick(const swfrm_bank *,const swfrm_clip *,uint32_t tick,uint16_t *ordinal);
#endif
