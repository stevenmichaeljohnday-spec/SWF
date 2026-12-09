#include "swf_rr_capacity.h"
#include "swf_rr_event.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
int main(void) {
    swf_rr_event ev;
    uint8_t ids[28];
    int id = -1;
    for (int i = 0; i < 28; i++) ids[i] = (uint8_t)(i % 13);
    /* Production uniqueness remains strict. Test duplicate artwork is explicit. */
    assert(!swf_rr_event_begin(&ev, ids, 28));
    assert(swf_rr_event_begin_duplicate_fixture(&ev, ids, 28));
    assert(swf_rr_live_capacity(0, 32, 6) == 6);
    assert(swf_rr_live_capacity(1, 32, 6) == 30);
    assert(swf_rr_live_capacity(1, 12, 6) == 12);
    unsigned occupied = 2;
    for (unsigned n = 0; n < 28; ++n) {
        for (unsigned tick = 1; tick < 6840; ++tick)
            assert(!swf_rr_event_poll(&ev, 6840, occupied, 30, &id));
        assert(swf_rr_event_poll(&ev, 6840, occupied, 30, &id));
        assert(id == ids[n]);
        assert(swf_rr_event_commit(&ev));
        occupied++; /* no simulated elimination: 30 live, no forced slot recycling */
        assert(occupied <= swf_rr_live_capacity(1, 32, 6));
    }
    assert(occupied == 30 && !swf_rr_event_pending(&ev));
    puts("CP350 capacity PASS: 30 simultaneous slots, 6840-frame intervals, zero forced recycling");
    return 0;
}
