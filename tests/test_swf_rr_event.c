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
    printf("swf rr event scheduler: PASS (unique ids, timed entrances, capacity hold, finite exhaustion)\n");
    return 0;
}
