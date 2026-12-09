#include "swf_rr_elimination_rules.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    assert(swf_rr_ropes_only(1, 1));
    assert(!swf_rr_ropes_only(0, 1));
    assert(!swf_rr_ropes_only(1, 0));
    assert(swf_rr_elimination_permitted(1, 1, SWF_RR_ELIM_OVER_TOP_ROPE));
    assert(!swf_rr_elimination_permitted(1, 1, SWF_RR_ELIM_PINFALL));
    assert(!swf_rr_elimination_permitted(1, 1, SWF_RR_ELIM_SUBMISSION));
    assert(!swf_rr_elimination_permitted(1, 1, SWF_RR_ELIM_ENERGY_KO));
    for (int reason=1; reason<=4; ++reason) {
        assert(swf_rr_elimination_permitted(0, 1, (swf_rr_elimination_cause)reason));
        assert(swf_rr_elimination_permitted(1, 0, (swf_rr_elimination_cause)reason));
    }
    puts("swf-rr-elimination: PASS over-top-only native event; original rules untouched");
    return 0;
}
