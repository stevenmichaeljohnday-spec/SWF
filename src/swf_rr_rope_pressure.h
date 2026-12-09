#ifndef SWF_RR_ROPE_PRESSURE_H
#define SWF_RR_ROPE_PRESSURE_H
/* CP345: deterministic, isolated eligibility for a genuine grapple slam
 * to become an over-the-top-rope Rumble throw. No animation duplication. */
typedef enum {
    SWF_RR_ROPE_SAFE = 0,
    SWF_RR_ROPE_RESIST = 1,
    SWF_RR_ROPE_EXIT = 2
} swf_rr_rope_result;
/* World x coordinates are 16-bit world units, not screen coordinates.
 * near_edges enforces a legitimate rope contact; hp controls resistance. */
swf_rr_rope_result swf_rr_rope_attempt(int x, int left_rope, int right_rope,
                                       unsigned hp, unsigned hp_max);
#endif
