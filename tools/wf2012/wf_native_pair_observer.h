#ifndef SWF_WF_NATIVE_PAIR_OBSERVER_H
#define SWF_WF_NATIVE_PAIR_OBSERVER_H
#include <stddef.h>
#include <stdint.h>

/* Engine-to-observer snapshot: these fields are copied, never patched.
 * The host translates real engine role and cue bitfields into booleans. */
#define WF_NATIVE_PAIR_MAX_ACTORS 16u
typedef struct {
    uint16_t identity;
    uint16_t move_id;
    int16_t partner;
    uint8_t active, terminal, holder_cue, victim_cue;
    uint8_t move_state, held_state, pin_cue;
} wf_native_pair_actor;
typedef struct {
    const wf_native_pair_actor *actors;
    size_t count;
    uint64_t frame;
    int rumble;
} wf_native_pair_frame;
typedef enum {
    WF_NATIVE_PAIR_BEGIN = 1, WF_NATIVE_PAIR_END = 2
} wf_native_pair_kind;
typedef struct {
    wf_native_pair_kind kind;
    uint64_t frame;
    uint16_t attacker, victim, attacker_identity, victim_identity, native_move;
} wf_native_pair_event;
typedef struct {
    uint8_t occupied;
    uint16_t attacker_identity, victim_identity, native_move, victim;
} wf_native_pair_session;
typedef struct {
    wf_native_pair_session slots[WF_NATIVE_PAIR_MAX_ACTORS];
    uint64_t previous_frame;
    uint8_t started;
    uint64_t total_starts, total_ends;
} wf_native_pair_observer;
typedef void (*wf_native_pair_sink)(const wf_native_pair_event *event, void *opaque);
void wf_native_pair_reset(wf_native_pair_observer *observer);
/* Returns number of start/end observations. Never infers tap-out, rope-break,
 * damage or completion from a transient submission cue. */
int wf_native_pair_observe(wf_native_pair_observer *observer,
                           const wf_native_pair_frame *frame,
                           wf_native_pair_sink sink, void *opaque);
size_t wf_native_pair_active(const wf_native_pair_observer *observer);
#endif
