#ifndef SWFRM_AUTHORED_SPEED_H
#define SWFRM_AUTHORED_SPEED_H
#include "swfrm_pair.h"
#include <stdint.h>
/* Read-only reproduction of original GameMaker SPRT speed metadata.
 * NO claim of verified wrestler-state image_speed, paired synchronization
 * or effective animation timing. */
typedef struct {
 uint32_t source_sprite_id;
 uint16_t original_frame_count;
 float original_resource_speed;
 uint8_t resource_speed_type; /* 0=FPS; 1=frames/game step */
} swfrm_authored_rate;
typedef struct {
 uint16_t attacker_source_ordinal,receiver_source_ordinal;
 uint32_t source_game_step;
 uint8_t default_resource_speed_sample;
 uint8_t wrestler_state_timing_verified;
 uint8_t attacker_receiver_sync_verified;
 uint8_t gameplay_authorized;
} swfrm_authored_pose;
int swfrm_authored_ordinal_at_step(const swfrm_authored_rate *,
 float source_game_fps,uint32_t game_step,uint16_t *ordinal);
int swfrm_authored_pair_at_step(const swfrm_bank *,const swfrm_pair *,
 const swfrm_authored_rate *attacker,const swfrm_authored_rate *receiver,
 float source_game_fps,uint32_t game_step,swfrm_authored_pose *out);
#endif
