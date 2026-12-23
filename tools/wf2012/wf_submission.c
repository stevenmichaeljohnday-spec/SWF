#include "wf_submission.h"
#include <string.h>

int wf_sub_begin(wf_submission *s, const wf_sub_config *cfg, uint64_t tick) {
    if (!s || !cfg || cfg->attacker == cfg->defender || !cfg->move_id ||
        !cfg->tap_threshold || !cfg->pressure_per_tick ||
        !cfg->escape_per_tick) return WF_SUB_BAD_INPUT;
    if (s->state == WF_SUB_HELD) return WF_SUB_CONFLICT;
    memset(s, 0, sizeof(*s));
    s->config = *cfg;
    s->pressure = 0;
    s->last_tick = tick;
    s->state = WF_SUB_HELD;
    return WF_SUB_OK;
}

int wf_sub_advance(wf_submission *s, uint64_t tick, int defending,
                   wf_sub_event event, wf_sub_state *out) {
    if (!s || !out || (defending != 0 && defending != 1) ||
        event < WF_SUB_EVENT_NONE || event > WF_SUB_EVENT_TAP)
        return WF_SUB_BAD_INPUT;
    if (s->state != WF_SUB_HELD) return WF_SUB_INACTIVE;
    if (tick < s->last_tick) return WF_SUB_CLOCK_ERROR;
    const uint64_t dt = tick - s->last_tick;
    s->last_tick = tick;
    /* Explicit referee/player action resolves immediately, even at dt==0. */
    if (event == WF_SUB_EVENT_ROPE) s->state = WF_SUB_ROPE_BREAK;
    else if (event == WF_SUB_EVENT_RELEASE) s->state = WF_SUB_RELEASED;
    else if (event == WF_SUB_EVENT_ESCAPE) s->state = WF_SUB_ESCAPED;
    else if (event == WF_SUB_EVENT_TAP) s->state = WF_SUB_TAPPED;
    else if (dt != 0) {
        const uint64_t rate = defending ? s->config.escape_per_tick :
                                            s->config.pressure_per_tick;
        const uint64_t remaining = defending ? s->pressure :
                               (uint64_t)s->config.tap_threshold - s->pressure;
        /* Divide before multiplying: robust to enormous frame deltas. */
        const uint64_t ticks_to_finish = (remaining + rate - 1u) / rate;
        if (dt >= ticks_to_finish) {
            s->pressure = defending ? 0 : s->config.tap_threshold;
            s->state = defending ? WF_SUB_ESCAPED : WF_SUB_TAPPED;
        } else {
            const uint64_t amount = dt * rate; /* amount < remaining <= UINT16_MAX */
            s->pressure = (uint16_t)(defending ? s->pressure - amount :
                                                 s->pressure + amount);
        }
    }
    *out = s->state;
    return WF_SUB_OK;
}

int wf_sub_cancel(wf_submission *s, wf_sub_state *out) {
    if (!s || !out) return WF_SUB_BAD_INPUT;
    if (s->state != WF_SUB_HELD) return WF_SUB_INACTIVE;
    s->state = WF_SUB_RELEASED;
    *out = s->state;
    return WF_SUB_OK;
}
