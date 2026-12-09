#include "swf_rr_event.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    swf_rr_event ev;
    uint8_t ids[] = {3, 12, 7};
    uint8_t duplicate[] = {3, 3};
    int id = -1;
    assert(!swf_rr_event_begin(&ev, duplicate, 2));
    assert(!swf_rr_event_begin(&ev, ids, SWF_RR_QUEUE_MAX+1));
    assert(swf_rr_event_begin(&ev, ids, 3));
    assert(ev.enabled && ev.count == 3 && ev.next == 0);
    for (int i = 0; i < 9; i++) assert(!swf_rr_event_poll(&ev, 10, 2, 6, &id));
    assert(swf_rr_event_poll(&ev, 10, 2, 6, &id) && id == 3);
    assert(ev.next == 0);
    assert(swf_rr_event_commit(&ev) && ev.next == 1);
    for (int i = 0; i < 20; i++) assert(!swf_rr_event_poll(&ev, 10, 6, 6, &id));
    assert(ev.clock == 10 && ev.next == 1);
    assert(swf_rr_event_poll(&ev, 10, 5, 6, &id) && id == 12);
    assert(swf_rr_event_commit(&ev));
    for (int i = 0; i < 9; i++) assert(!swf_rr_event_poll(&ev, 10, 3, 6, &id));
    assert(swf_rr_event_poll(&ev, 10, 3, 6, &id) && id == 7);
    assert(swf_rr_event_commit(&ev));
    assert(!swf_rr_event_pending(&ev));
    assert(!swf_rr_event_poll(&ev, 10, 1, 6, &id));
    assert(!swf_rr_event_commit(&ev));
    {
        uint8_t full[SWF_RR_QUEUE_MAX];
        for (int k = 0; k < SWF_RR_QUEUE_MAX; k++) full[k] = (uint8_t)(k + 10);
        assert(swf_rr_event_begin(&ev, full, SWF_RR_QUEUE_MAX));
        for (int k = 0; k < SWF_RR_QUEUE_MAX; k++) {
            assert(swf_rr_event_poll(&ev, 1, 2, 12, &id) && id == k + 10);
            assert(swf_rr_event_commit(&ev));
        }
        assert(!swf_rr_event_pending(&ev));
        assert(!swf_rr_event_begin(&ev, duplicate, 2));
        assert(!ev.enabled && ev.count == 0 && !swf_rr_event_pending(&ev));
    }
    {
        uint8_t repeated[SWF_RR_QUEUE_MAX];
        for (int k = 0; k < SWF_RR_QUEUE_MAX; ++k)
            repeated[k] = (uint8_t)(k % 12);
        assert(!swf_rr_event_begin(&ev, repeated, SWF_RR_QUEUE_MAX));
        assert(swf_rr_event_begin_duplicate_fixture(&ev, repeated, SWF_RR_QUEUE_MAX));
        /* The complete 28-entrant timed queue honours 120 seconds for
         * every entrance, even when an art ID occurs multiple times. */
        const unsigned two_minutes = 57u * 120u;
        for (int k = 0; k < SWF_RR_QUEUE_MAX; ++k) {
            for (unsigned tick = 1; tick < two_minutes; ++tick)
                assert(!swf_rr_event_poll(&ev, two_minutes, 2, 8, &id));
            assert(swf_rr_event_poll(&ev, two_minutes, 2, 8, &id));
            assert(id == repeated[k]);
            assert(swf_rr_event_commit(&ev));
        }
        assert(ev.next == 28 && !swf_rr_event_pending(&ev));
    }
    printf("swf rr event scheduler: PASS (unique ids, timed entrances, capacity hold, finite exhaustion)\n");
    return 0;
}
