#ifndef SWF_DONOR_2012_MAPPING_H
#define SWF_DONOR_2012_MAPPING_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Reference-only data contract for the 2012 donor. Not a native engine ABI. */
typedef enum {
    SWF_DONOR_OPPONENT_NONE = 0,
    SWF_DONOR_OPPONENT_LOCAL_ANIMATION = 1,
    SWF_DONOR_OPPONENT_EXTERNAL_TOKEN = 2,
    SWF_DONOR_OPPONENT_INVALID = 3
} SWFDonorOpponentKind;

/* 1000-1002 occur as nonlocal references in the 2012 weapon-animation records.
 * Do not reinterpret them as native animation IDs or invent behavior for them. */
static inline SWFDonorOpponentKind swf_donor_opponent_kind(
    int32_t reference, size_t local_animation_count) {
    if (reference == -1) return SWF_DONOR_OPPONENT_NONE;
    if (reference >= 0 && (uint32_t)reference < local_animation_count)
        return SWF_DONOR_OPPONENT_LOCAL_ANIMATION;
    if (reference >= 1000 && reference <= 1002)
        return SWF_DONOR_OPPONENT_EXTERNAL_TOKEN;
    return SWF_DONOR_OPPONENT_INVALID;
}

static inline bool swf_donor_sprite_range_valid(
    uint32_t index, uint32_t count, size_t available,
    bool explicitly_unmapped_action) {
    if (count == 0) return explicitly_unmapped_action && index == 0;
    return index < available && count <= available - index;
}

static inline bool swf_donor_frame_valid(int32_t frame, size_t sprite_count) {
    return frame >= 0 && (uint32_t)frame < sprite_count;
}

#endif
