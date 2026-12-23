#include "wf_native_pair_engine_adapter.h"
#include "wf_native_pair_observer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static wf_native_pair_observer history;
static int enabled(void) {
    const char *lab = getenv("WF2012_LAB_ENABLE");
    const char *probe = getenv("WF_NATIVE_SUB_PROBE");
    return lab && !strcmp(lab, "1") && probe && !strcmp(probe, "1");
}
static void record_event(const wf_native_pair_event *e, void *unused) {
    (void)unused;
    fprintf(stderr,
        "CP441_NATIVE_SUB %s frame=%llu attacker_obj=%u victim_obj=%u "
        "attacker_identity=%u victim_identity=%u move=0x%02x "
        "mechanics=unaltered source_animation=unverified\n",
        e->kind == WF_NATIVE_PAIR_BEGIN ? "begin" : "end",
        (unsigned long long)e->frame, e->attacker, e->victim,
        e->attacker_identity, e->victim_identity, e->native_move);
}
void wf_native_pair_engine_reset(void) { wf_native_pair_reset(&history); }
uint64_t wf_native_pair_engine_starts(void) { return history.total_starts; }
uint64_t wf_native_pair_engine_ends(void) { return history.total_ends; }
void wf_native_pair_engine_tick(const eng_state *st, int rumble_armed) {
    if (!st || !enabled()) { wf_native_pair_reset(&history); return; }
    wf_native_pair_actor actors[ENG_MAX_OBJS];
    for (int i = 0; i < ENG_MAX_OBJS; ++i) {
        const eng_obj *o = &st->obj[i];
        const unsigned state = o->state & 0xffu;
        actors[i] = (wf_native_pair_actor){
            (uint16_t)o->wrestler, (uint16_t)(o->move_id & 0xffu),
            (int16_t)o->partner,
            (uint8_t)!!o->active, (uint8_t)!!o->result,
            (uint8_t)!!(o->cue_flags & CF_SUB_HOLDER),
            (uint8_t)!!(o->cue_flags & CF_SUB_VICTIM),
            (uint8_t)(state == ST_MOVE || state == ST_HOLD),
            (uint8_t)(state == ST_MOVE || state == ST_HELD),
            (uint8_t)!!(o->cue_flags & CF_PIN_CUE)
        };
    }
    const wf_native_pair_frame frame = {actors, ENG_MAX_OBJS,
        st->frame < 0 ? 0u : (uint64_t)st->frame, rumble_armed};
    (void)wf_native_pair_observe(&history, &frame, record_event, NULL);
}
