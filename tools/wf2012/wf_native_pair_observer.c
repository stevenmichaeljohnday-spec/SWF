#include "wf_native_pair_observer.h"
#include <string.h>

void wf_native_pair_reset(wf_native_pair_observer *o) {
    if (o) memset(o, 0, sizeof(*o));
}

static int valid(const wf_native_pair_frame *f, size_t i, size_t *victim) {
    const wf_native_pair_actor *a = &f->actors[i];
    if (!a->active || a->terminal || !a->holder_cue || a->pin_cue ||
        !a->move_state || a->partner < 0 || (size_t)a->partner >= f->count ||
        (size_t)a->partner == i) return 0;
    size_t j = (size_t)a->partner;
    const wf_native_pair_actor *v = &f->actors[j];
    if (!v->active || v->terminal || !v->victim_cue || v->pin_cue ||
        !v->held_state || v->partner != (int16_t)i) return 0;
    *victim = j;
    return 1;
}

static void emit(wf_native_pair_observer *o, wf_native_pair_kind kind,
                 size_t i, const wf_native_pair_session *s, uint64_t frame,
                 wf_native_pair_sink sink, void *opaque) {
    wf_native_pair_event e = {kind, frame, (uint16_t)i, s->victim,
        s->attacker_identity, s->victim_identity, s->native_move};
    if (kind == WF_NATIVE_PAIR_BEGIN) o->total_starts++;
    else o->total_ends++;
    if (sink) sink(&e, opaque);
}

int wf_native_pair_observe(wf_native_pair_observer *o,
                           const wf_native_pair_frame *f,
                           wf_native_pair_sink sink, void *opaque) {
    if (!o || !f || !f->actors || f->count > WF_NATIVE_PAIR_MAX_ACTORS ||
        f->count == 0) return -1;
    /* Rumble never acquires observers; invalidate any prior normal-match
     * sessions on mode switch. Frame rollback is a reset, not a transition. */
    if (f->rumble || (o->started && f->frame < o->previous_frame)) {
        memset(o->slots, 0, sizeof(o->slots));
        o->previous_frame = f->frame;
        o->started = 1;
        return 0;
    }
    o->previous_frame = f->frame;
    o->started = 1;
    int count = 0;
    uint8_t occupied[WF_NATIVE_PAIR_MAX_ACTORS] = {0};
    /* End stale sessions first: a new pairing can then start in this frame. */
    for (size_t i = 0; i < WF_NATIVE_PAIR_MAX_ACTORS; ++i) {
        wf_native_pair_session *s = &o->slots[i];
        if (!s->occupied) continue;
        size_t victim = 0;
        if (i >= f->count || !valid(f, i, &victim) ||
            victim != s->victim ||
            f->actors[i].identity != s->attacker_identity ||
            f->actors[victim].identity != s->victim_identity ||
            f->actors[i].move_id != s->native_move) {
            wf_native_pair_session prior = *s;
            memset(s, 0, sizeof(*s));
            emit(o, WF_NATIVE_PAIR_END, i, &prior, f->frame, sink, opaque);
            count++;
        } else {
            occupied[i] = 1;
            occupied[victim] = 1;
        }
    }
    for (size_t i = 0; i < f->count; ++i) {
        size_t victim = 0;
        if (occupied[i] || !valid(f, i, &victim) || occupied[victim]) continue;
        const wf_native_pair_actor *a = &f->actors[i];
        const wf_native_pair_actor *v = &f->actors[victim];
        wf_native_pair_session *s = &o->slots[i];
        *s = (wf_native_pair_session){1, a->identity, v->identity, a->move_id,
                                       (uint16_t)victim};
        occupied[i] = 1;
        occupied[victim] = 1;
        emit(o, WF_NATIVE_PAIR_BEGIN, i, s, f->frame, sink, opaque);
        count++;
    }
    return count;
}

size_t wf_native_pair_active(const wf_native_pair_observer *o) {
    if (!o) return 0;
    size_t count = 0;
    for (size_t i = 0; i < WF_NATIVE_PAIR_MAX_ACTORS; ++i)
        if (o->slots[i].occupied) count++;
    return count;
}
