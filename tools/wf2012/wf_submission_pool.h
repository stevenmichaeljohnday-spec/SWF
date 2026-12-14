#ifndef SWF_WF_SUBMISSION_POOL_H
#define SWF_WF_SUBMISSION_POOL_H
#include "wf_submission.h"
#include <stddef.h>
#include <stdint.h>

/* Game-neutral multi-actor arbitration. A match may have disjoint holds, but
 * one actor cannot participate in two active submission holds. */
#define WF_SUB_POOL_CAP 16u
enum { WF_SUB_POOL_FULL = -5 };
typedef struct {
    uint16_t index;
    uint32_t generation;
} wf_sub_handle;
typedef struct {
    wf_submission submission;
    uint32_t generation;
    uint8_t used;
} wf_sub_slot;
typedef struct {
    wf_sub_slot slots[WF_SUB_POOL_CAP];
} wf_sub_pool;

void wf_sub_pool_init(wf_sub_pool *pool);
/* No partial mutation on failure. Handles invalidate when their slot is reused. */
int wf_sub_pool_begin(wf_sub_pool *pool, const wf_sub_config *config,
                      uint64_t tick, wf_sub_handle *out);
int wf_sub_pool_advance(wf_sub_pool *pool, wf_sub_handle handle,
                        uint64_t tick, int defending, wf_sub_event event,
                        wf_sub_state *out);
/* A snapshot can inspect a terminal event until its slot is recycled. */
int wf_sub_pool_snapshot(const wf_sub_pool *pool, wf_sub_handle handle,
                         wf_submission *out);
/* Cancel all active holds involving this wrestler after invalidation (tag,
 * pinfall, actor switch, etc). Not tied to native object limits. */
size_t wf_sub_pool_cancel_actor(wf_sub_pool *pool, uint16_t wrestler);
size_t wf_sub_pool_active_count(const wf_sub_pool *pool);
#endif
