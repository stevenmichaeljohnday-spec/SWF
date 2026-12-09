#include "swf_rr_event.h"
#include <string.h>

int swf_rr_event_begin(swf_rr_event *ev, const uint8_t *ids, size_t count)
{
    swf_rr_event fresh = {0};
    if (!ev) return 0;
    if (count > SWF_RR_QUEUE_MAX || (count && !ids)) goto reject;
    for (size_t i = 0; i < count; i++)
        for (size_t j = 0; j < i; j++)
            if (ids[i] == ids[j]) goto reject;
    fresh.enabled = 1;
    fresh.count = (uint8_t)count;
    if (count) memcpy(fresh.queue, ids, count);
    *ev = fresh;
    return 1;
reject:
    *ev = fresh;             /* fail CLOSED: stale roster cannot survive */
    return 0;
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

/* CP348: EXPLICIT test-only duplicate artwork IDs. Production constructor
 * above continues to reject duplicate wrestler identities without exception.
 * The host must opt in from an isolated headless fixture. */
int swf_rr_event_begin_duplicate_fixture(swf_rr_event *ev, const uint8_t *ids, size_t count)
{
    swf_rr_event fresh = {0};
    if (!ev) return 0;
    if (count > SWF_RR_QUEUE_MAX || (count && !ids)) {
        *ev = fresh;
        return 0;
    }
    fresh.enabled = 1;
    fresh.count = (uint8_t)count;
    if (count) memcpy(fresh.queue, ids, count);
    *ev = fresh;
    return 1;
}
