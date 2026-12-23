#include "donor_mapping.h"
#include <assert.h>
int main(void) {
    assert(swf_donor_opponent_kind(-1, 269) == SWF_DONOR_OPPONENT_NONE);
    assert(swf_donor_opponent_kind(268, 269) == SWF_DONOR_OPPONENT_LOCAL_ANIMATION);
    assert(swf_donor_opponent_kind(1000, 269) == SWF_DONOR_OPPONENT_EXTERNAL_TOKEN);
    assert(swf_donor_opponent_kind(1002, 269) == SWF_DONOR_OPPONENT_EXTERNAL_TOKEN);
    assert(swf_donor_opponent_kind(999, 269) == SWF_DONOR_OPPONENT_INVALID);
    assert(swf_donor_sprite_range_valid(1086, 1, 1093, false));
    assert(!swf_donor_sprite_range_valid(1093, 1, 1093, false));
    assert(swf_donor_sprite_range_valid(0, 0, 1093, true));
    assert(!swf_donor_sprite_range_valid(0, 0, 1093, false));
    assert(swf_donor_frame_valid(1092, 1093));
    assert(!swf_donor_frame_valid(1093, 1093));
    return 0;
}
