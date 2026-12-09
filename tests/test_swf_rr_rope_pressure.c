#include "swf_rr_rope_pressure.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    assert(swf_rr_rope_attempt(600, 400, 800, 1, 100) == SWF_RR_ROPE_SAFE);
    assert(swf_rr_rope_attempt(430, 400, 800, 100, 100) == SWF_RR_ROPE_RESIST);
    assert(swf_rr_rope_attempt(430, 400, 800, 66, 100) == SWF_RR_ROPE_EXIT);
    assert(swf_rr_rope_attempt(430, 400, 800, 67, 100) == SWF_RR_ROPE_RESIST);
    assert(swf_rr_rope_attempt(765, 400, 800, 0, 100) == SWF_RR_ROPE_EXIT);
    assert(swf_rr_rope_attempt(385, 400, 800, 10, 100) == SWF_RR_ROPE_SAFE);
    assert(swf_rr_rope_attempt(430, 400, 800, 10, 0) == SWF_RR_ROPE_SAFE);
    assert(swf_rr_rope_attempt(430, 800, 400, 10, 100) == SWF_RR_ROPE_SAFE);
    puts("CP345: rope proximity, energy resistance, exit PASS");
    return 0;
}
