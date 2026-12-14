#include "wf_submission_pool.h"
#include <string.h>

void wf_sub_pool_init(wf_sub_pool *pool) {
    if (pool) memset(pool, 0, sizeof(*pool));
}

static int holds_actor(const wf_submission *s, uint16_t actor) {
    return s->state == WF_SUB_HELD &&
           (s->config.attacker == actor || s->config.defender == actor);
}

static int live_slot(const wf_sub_pool *pool, wf_sub_handle handle) {
    return handle.index < WF_SUB_POOL_CAP &&
           pool->slots[handle.index].used &&
           handle.generation != 0 &&
           pool->slots[handle.index].generation == handle.generation;
}

int wf_sub_pool_begin(wf_sub_pool *pool, const wf_sub_config *config,
                      uint64_t tick, wf_sub_handle *out) {
    if (!pool || !config || !out || config->attacker == config->defender ||
        !config->move_id || !config->tap_threshold ||
        !config->pressure_per_tick || !config->escape_per_tick)
        return WF_SUB_BAD_INPUT;
    size_t free_slot = WF_SUB_POOL_CAP, old_slot = WF_SUB_POOL_CAP;
    for (size_t i = 0; i < WF_SUB_POOL_CAP; ++i) {
        const wf_sub_slot *slot = &pool->slots[i];
        if (slot->used && slot->submission.state == WF_SUB_HELD) {
            if (holds_actor(&slot->submission, config->attacker) ||
                holds_actor(&slot->submission, config->defender))
                return WF_SUB_CONFLICT;
        } else if (!slot->used && free_slot == WF_SUB_POOL_CAP) {
            free_slot = i;
        } else if (slot->used && old_slot == WF_SUB_POOL_CAP) {
            old_slot = i;
        }
    }
    const size_t idx = free_slot != WF_SUB_POOL_CAP ? free_slot : old_slot;
    if (idx == WF_SUB_POOL_CAP) return WF_SUB_POOL_FULL;
    wf_sub_slot *slot = &pool->slots[idx];
    wf_submission fresh = {0};
    int r = wf_sub_begin(&fresh, config, tick);
    if (r != WF_SUB_OK) return r;
    uint32_t generation = slot->generation + 1u;
    if (generation == 0) generation = 1;
    slot->submission = fresh;
    slot->generation = generation;
    slot->used = 1;
    *out = (wf_sub_handle){(uint16_t)idx, generation};
    return WF_SUB_OK;
}

int wf_sub_pool_advance(wf_sub_pool *pool, wf_sub_handle handle,
                        uint64_t tick, int defending, wf_sub_event event,
                        wf_sub_state *out) {
    if (!pool || !out) return WF_SUB_BAD_INPUT;
    if (!live_slot(pool, handle)) return WF_SUB_INACTIVE;
    return wf_sub_advance(&pool->slots[handle.index].submission,
                          tick, defending, event, out);
}

int wf_sub_pool_snapshot(const wf_sub_pool *pool, wf_sub_handle handle,
                         wf_submission *out) {
    if (!pool || !out) return WF_SUB_BAD_INPUT;
    if (!live_slot(pool, handle)) return WF_SUB_INACTIVE;
    *out = pool->slots[handle.index].submission;
    return WF_SUB_OK;
}

size_t wf_sub_pool_cancel_actor(wf_sub_pool *pool, uint16_t actor) {
    if (!pool) return 0;
    size_t count = 0;
    for (size_t i = 0; i < WF_SUB_POOL_CAP; ++i) {
        wf_sub_slot *slot = &pool->slots[i];
        if (slot->used && holds_actor(&slot->submission, actor)) {
            wf_sub_state outcome;
            if (wf_sub_cancel(&slot->submission, &outcome) == WF_SUB_OK)
                ++count;
        }
    }
    return count;
}

size_t wf_sub_pool_active_count(const wf_sub_pool *pool) {
    if (!pool) return 0;
    size_t count = 0;
    for (size_t i = 0; i < WF_SUB_POOL_CAP; ++i)
        if (pool->slots[i].used &&
            pool->slots[i].submission.state == WF_SUB_HELD) ++count;
    return count;
}
