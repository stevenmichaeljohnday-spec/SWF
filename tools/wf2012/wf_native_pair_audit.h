#ifndef WF_NATIVE_PAIR_AUDIT_H
#define WF_NATIVE_PAIR_AUDIT_H
#include "engine.h"
#include <stddef.h>
#include <stdint.h>
/* Diagnostic ONLY: native event records; NEVER an animation owner map. */
typedef struct {
    int attacker, victim, attacker_wrestler, victim_wrestler;
    uint16_t move, native_phase, native_count;
} wf_native_pair_event;
typedef struct {
    int64_t frame;
    unsigned count;
    wf_native_pair_event event[ENG_MAX_OBJS / 2];
} wf_native_pair_report;
/* Does not mutate st; failure never mutates out. Returns 0 on success. */
int wf_native_pair_scan(const eng_state *st, wf_native_pair_report *out);
/* Environment-gated read-only observer for the cloned engine (not Royal Rumble). */
void wf_native_pair_audit_tick(const eng_state *st);
#endif
