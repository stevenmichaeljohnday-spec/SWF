#include "wf_submission_pool.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static wf_sub_config spec(unsigned a, unsigned b) {
    wf_sub_config c = {(uint16_t)a, (uint16_t)b, 88, 100, 10, 15};
    return c;
}

int main(void) {
    wf_sub_pool pool;
    wf_sub_pool_init(&pool);
    assert(wf_sub_pool_active_count(&pool) == 0);
    wf_sub_handle one = {0}, two = {0}, rejected = {123, 44};
    wf_sub_state state = WF_SUB_IDLE;
    wf_submission snapshot;
    wf_sub_config a = spec(12, 17), b = spec(20, 21), overlapping = spec(17, 25);
    assert(wf_sub_pool_begin(&pool, &a, 10, &one) == WF_SUB_OK);
    assert(wf_sub_pool_begin(&pool, &b, 10, &two) == WF_SUB_OK);
    assert(one.index != two.index);
    assert(wf_sub_pool_active_count(&pool) == 2);
    assert(wf_sub_pool_begin(&pool, &overlapping, 11, &rejected) == WF_SUB_CONFLICT);
    assert(rejected.index == 123 && rejected.generation == 44);
    assert(wf_sub_pool_active_count(&pool) == 2);
    assert(wf_sub_pool_advance(&pool, one, 13, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_HELD);
    assert(wf_sub_pool_snapshot(&pool, one, &snapshot) == WF_SUB_OK);
    assert(snapshot.pressure == 30);
    assert(wf_sub_pool_snapshot(&pool, two, &snapshot) == WF_SUB_OK);
    assert(snapshot.pressure == 0 && snapshot.config.attacker == 20);
    assert(wf_sub_pool_advance(&pool, two, 12, 0, WF_SUB_EVENT_ROPE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_ROPE_BREAK && wf_sub_pool_active_count(&pool) == 1);
    assert(wf_sub_pool_cancel_actor(&pool, 21) == 0);
    assert(wf_sub_pool_cancel_actor(&pool, 17) == 1);
    assert(wf_sub_pool_cancel_actor(&pool, 17) == 0);
    assert(wf_sub_pool_snapshot(&pool, one, &snapshot) == WF_SUB_OK);
    assert(snapshot.state == WF_SUB_RELEASED);
    assert(wf_sub_pool_active_count(&pool) == 0);

    /* Fills with simultaneous disjoint 16-actor pairs, rejects saturation. */
    wf_sub_pool_init(&pool);
    wf_sub_handle all[WF_SUB_POOL_CAP];
    for (unsigned i = 0; i < WF_SUB_POOL_CAP; ++i) {
        wf_sub_config c = spec(2*i, 2*i+1);
        assert(wf_sub_pool_begin(&pool, &c, 0, &all[i]) == WF_SUB_OK);
    }
    assert(wf_sub_pool_active_count(&pool) == WF_SUB_POOL_CAP);
    wf_sub_config beyond = spec(100, 101);
    assert(wf_sub_pool_begin(&pool, &beyond, 0, &rejected) == WF_SUB_POOL_FULL);
    assert(wf_sub_pool_active_count(&pool) == WF_SUB_POOL_CAP);
    assert(wf_sub_pool_advance(&pool, all[0], 1, 0, WF_SUB_EVENT_TAP, &state) == WF_SUB_OK);
    assert(state == WF_SUB_TAPPED);
    assert(wf_sub_pool_begin(&pool, &beyond, 2, &rejected) == WF_SUB_OK);
    assert(rejected.index == all[0].index && rejected.generation != all[0].generation);
    assert(wf_sub_pool_advance(&pool, all[0], 3, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_INACTIVE);
    assert(wf_sub_pool_snapshot(&pool, all[0], &snapshot) == WF_SUB_INACTIVE);
    assert(wf_sub_pool_snapshot(&pool, rejected, &snapshot) == WF_SUB_OK);
    assert(snapshot.config.attacker == 100 && snapshot.state == WF_SUB_HELD);
    assert(wf_sub_pool_active_count(&pool) == WF_SUB_POOL_CAP);
    assert(wf_sub_pool_cancel_actor(&pool, 100) == 1);
    assert(wf_sub_pool_active_count(&pool) == WF_SUB_POOL_CAP-1);
    assert(wf_sub_pool_advance(&pool, rejected, 4, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_INACTIVE);
    assert(wf_sub_pool_advance(NULL, rejected, 4, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_BAD_INPUT);
    assert(wf_sub_pool_snapshot(&pool, rejected, NULL) == WF_SUB_BAD_INPUT);
    assert(wf_sub_pool_begin(NULL, &beyond, 0, &rejected) == WF_SUB_BAD_INPUT);
    assert(wf_sub_pool_cancel_actor(NULL, 7) == 0);
    puts("PASS CP440 independent simultaneous submissions, overlap rejection and stale-handle safety");
    return 0;
}
