#include "swf_rr_event.h"
#include <string.h>

int swf_rr_event_begin(swf_rr_event *ev, const uint8_t *ids, size_t count)
{
    if (!ev || count > SWF_RR_QUEUE_MAX || (count && !ids)) return 0;
    for (size_t i = 0; i < count; i++)
        for (size_t j = 0; j < i; j++) if (ids[i] == ids[j]) return 0;
    memset(ev, 0, sizeof *ev);
    ev->enabled = 1;
    ev->count = (uint8_t)count;
    if (count) memcpy(ev->queue, ids, count);
    return 1;
}

int swf_rr_event_pending(const swf_rr_event *ev)
{
    return ev && ev->enabled && ev->next < ev->count;
}

int swf_rr_event_poll(swf_rr_event *ev, unsigned interval, unsigned occupied,
                      unsigned capacity, int *id)
{
    if (!swf_rr_event_pending(ev) || !id) return 0;
    if (interval < 1) interval = 1;
    if (interval > UINT16_MAX) interval = UINT16_MAX;
    /* The event timer runs even while the ring is full. It holds at expiry,
     * then admits the next queued wrestler when the venue has room. */
    if (ev->clock < interval) ev->clock++;
    if (ev->clock < interval || occupied >= capacity) return 0;
    *id = ev->queue[ev->next];
    return 1;
}

int swf_rr_event_commit(swf_rr_event *ev)
{
    if (!swf_rr_event_pending(ev)) return 0;
    ev->next++;
    ev->clock = 0;
    return 1;
}
