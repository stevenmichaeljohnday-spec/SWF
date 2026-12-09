#ifndef SWF_RR_TARGET_H
#define SWF_RR_TARGET_H
/* Candidate score for opt-in CPU target selection experiments only.
 * This function never modifies a wrestler or calls elimination routines. */
int swf_rr_target_score(int dx, int dy, int target_x, int left_rope,
                        int right_rope, unsigned hp, unsigned hp_max,
                        int event_pressure);
#endif
