#ifndef SWF_RR_EVENT_H
#define SWF_RR_EVENT_H
/* Super WrestleFest native event participant scheduler.
 * Isolated from rendering, physics, control ownership and arcade credits.
 * The first two wrestlers are already present when this queue is created. */
#include <stddef.h>
#include <stdint.h>
#define SWF_RR_QUEUE_MAX 28

typedef struct {
    uint8_t enabled, count, next;
    uint8_t queue[SWF_RR_QUEUE_MAX];
    uint16_t clock;
} swf_rr_event;

/* Returns 1 on success, 0 on invalid or duplicate entrants. */
int swf_rr_event_begin(swf_rr_event *ev, const uint8_t *ids, size_t count);
/* Explicit headless-only duplicate-asset capacity fixture; production unaffected. */
int swf_rr_event_begin_duplicate_fixture(swf_rr_event *ev, const uint8_t *ids, size_t count);
/* Peeks the next entrant only after the timer has elapsed and capacity exists.
 * A peek never advances the cursor: caller must confirm a native spawn. */
int swf_rr_event_poll(swf_rr_event *ev, unsigned interval, unsigned occupied,
                      unsigned capacity, int *id);
int swf_rr_event_commit(swf_rr_event *ev);
int swf_rr_event_pending(const swf_rr_event *ev);
#endif
