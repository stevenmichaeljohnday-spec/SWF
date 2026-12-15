#ifndef SWF_WF_SUBMISSION_H
#define SWF_WF_SUBMISSION_H
#include <stdint.h>

/* Engine-neutral, deterministic submission mechanics. No sprite assumptions.
 * A referee/gameplay adapter supplies each observed event; no implicit state
 * mutation, HP damage, or invented move IDs are performed by this library. */
typedef enum {
    WF_SUB_IDLE = 0, WF_SUB_HELD = 1, WF_SUB_ESCAPED = 2,
    WF_SUB_ROPE_BREAK = 3, WF_SUB_RELEASED = 4, WF_SUB_TAPPED = 5
} wf_sub_state;
typedef enum {
    WF_SUB_OK = 0, WF_SUB_BAD_INPUT = -1, WF_SUB_CONFLICT = -2,
    WF_SUB_INACTIVE = -3, WF_SUB_CLOCK_ERROR = -4
} wf_sub_result;
typedef enum {
    WF_SUB_EVENT_NONE = 0, WF_SUB_EVENT_ESCAPE = 1,
    WF_SUB_EVENT_ROPE = 2, WF_SUB_EVENT_RELEASE = 3,
    WF_SUB_EVENT_TAP = 4
} wf_sub_event;
typedef struct {
    uint16_t attacker;
    uint16_t defender;
    uint16_t move_id; /* Explicit engine move identity; 0 is unassigned. */
    uint16_t tap_threshold;
    uint16_t pressure_per_tick;
    uint16_t escape_per_tick;
} wf_sub_config;
typedef struct {
    wf_sub_config config;
    wf_sub_state state;
    uint16_t pressure;
    uint64_t last_tick;
} wf_submission;

/* Starts only with two distinct actors and a concrete move ID.
 * tap_threshold/pressure/escape are game-balancing parameters supplied by
 * the caller, not source-verified RetroMania values. */
int wf_sub_begin(wf_submission *s, const wf_sub_config *cfg, uint64_t tick);
/* Exactly one external decision per tick interval, not auto-selected by AI.
 * Pressure and escape are mutually exclusive; event has priority. A submission
 * reaches TAPPED when pressure reaches the threshold; resisting
 * reduces accumulated pressure and can lead to ESCAPED. */
int wf_sub_advance(wf_submission *s, uint64_t tick, int defending,
                   wf_sub_event event, wf_sub_state *out);
/* Active bouts can be cancelled on state/actor invalidation. */
int wf_sub_cancel(wf_submission *s, wf_sub_state *out);
#endif
