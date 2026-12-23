#include "wf_submission.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    wf_submission s = {0};
    wf_sub_state state = WF_SUB_IDLE;
    wf_sub_config cfg = {12, 17, 88, 100, 10, 15};
    assert(wf_sub_begin(&s, &cfg, 100) == WF_SUB_OK);
    assert(wf_sub_begin(&s, &cfg, 100) == WF_SUB_CONFLICT);
    assert(wf_sub_advance(&s, 99, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_CLOCK_ERROR);
    assert(s.last_tick == 100 && s.pressure == 0);
    assert(wf_sub_advance(&s, 103, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(s.pressure == 30 && state == WF_SUB_HELD);
    assert(wf_sub_advance(&s, 104, 1, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(s.pressure == 15 && state == WF_SUB_HELD);
    assert(wf_sub_advance(&s, 105, 1, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(s.pressure == 0 && state == WF_SUB_ESCAPED);
    assert(wf_sub_begin(&s, &cfg, 105) == WF_SUB_OK);
    assert(wf_sub_advance(&s, 106, 0, WF_SUB_EVENT_ROPE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_ROPE_BREAK && s.pressure == 0);
    assert(wf_sub_advance(&s, 110, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_INACTIVE);
    assert(wf_sub_begin(&s, &cfg, 110) == WF_SUB_OK);
    assert(wf_sub_advance(&s, UINT64_MAX, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_TAPPED && s.pressure == 100);
    assert(wf_sub_begin(&s, &cfg, 0) == WF_SUB_OK);
    assert(wf_sub_advance(&s, 1, 0, WF_SUB_EVENT_ESCAPE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_ESCAPED);
    assert(wf_sub_begin(&s, &cfg, 0) == WF_SUB_OK);
    assert(wf_sub_cancel(&s, &state) == WF_SUB_OK && state == WF_SUB_RELEASED);
    assert(wf_sub_begin(&s, &cfg, 0) == WF_SUB_OK);
    assert(wf_sub_advance(&s, 0, 0, WF_SUB_EVENT_TAP, &state) == WF_SUB_OK);
    assert(state == WF_SUB_TAPPED);
    cfg.defender = cfg.attacker;
    assert(wf_sub_begin(&s, &cfg, 10) == WF_SUB_BAD_INPUT);
    cfg.defender = 17; cfg.move_id = 0;
    assert(wf_sub_begin(&s, &cfg, 10) == WF_SUB_BAD_INPUT);
    assert(wf_sub_advance(NULL, 0, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_BAD_INPUT);
    assert(wf_sub_begin(&s, &(wf_sub_config){3,4,1,1,1,1}, 0) == WF_SUB_OK);
    assert(wf_sub_advance(&s, 1, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_TAPPED && s.pressure == 1);
    assert(wf_sub_begin(&s, &(wf_sub_config){3,4,1,65535,65535,65535}, 0) == WF_SUB_OK);
    assert(wf_sub_advance(&s, UINT64_MAX, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_TAPPED && s.pressure == 65535);
    assert(wf_sub_begin(&s, &(wf_sub_config){3,4,1,65535,65535,65535}, 0) == WF_SUB_OK);
    assert(wf_sub_advance(&s, 1, 1, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_ESCAPED && s.pressure == 0);
    assert(wf_sub_begin(&s, &(wf_sub_config){3,4,1,100,5,3}, 0) == WF_SUB_OK);
    assert(wf_sub_advance(&s, 1, 0, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(wf_sub_advance(&s, 1, 1, WF_SUB_EVENT_NONE, &state) == WF_SUB_OK);
    assert(state == WF_SUB_HELD && s.pressure == 5);
    puts("PASS CP439 deterministic submission mechanics");
    return 0;
}
