#ifndef SWF_CP407_POSE_DISPATCH_H
#define SWF_CP407_POSE_DISPATCH_H
#include "pose_catalog.h"
#include "../historical/historical_pose.h"
#include <stdbool.h>
#include <stdint.h>
typedef enum {
    SWF_DISPATCH_OK=0, SWF_DISPATCH_NULL, SWF_DISPATCH_STALE,
    SWF_DISPATCH_UNMAPPED, SWF_DISPATCH_HIDDEN,
    SWF_DISPATCH_PAIRED_UNVERIFIED, SWF_DISPATCH_BAD_LIST
} swf_dispatch_status;
typedef struct {
    uint32_t actor_index, generation;
    uint64_t performer_id;
    uint32_t config_id;
    uint16_t native_pose, donor_id;
    bool flipped;
    uint8_t sprite_list; /* native hardware draw order: 4/2/1/0 */
    int32_t engine_sx, engine_sy;
    int64_t anchor_x_scaled_micro, anchor_y_scaled_micro;
    uint16_t source_w, source_h, draw_w, draw_h;
    const char *private_donor_filename;
    /* Not an approved hitbox or screen rectangle. */
} swf_pose_draw_intent;
swf_dispatch_status swf_pose_dispatch_capture(
    const cap0_match_session *session, cap0_match_ticket ticket,
    uint64_t expected_performer, uint32_t expected_config,
    unsigned engine_pose_word, int32_t engine_sx, int32_t engine_sy,
    unsigned hardware_sprite_list, int partner_actor,
    swf_pose_draw_intent *out);
#endif
