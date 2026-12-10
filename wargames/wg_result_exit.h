#ifndef SWF_WG_RESULT_EXIT_H
#define SWF_WG_RESULT_EXIT_H
/* A genuine two-team completed match can be dismissed only after its
 * result was visible for 90 frames and P1 presses START. Never awards wins. */
int wg_result_exit_allowed(int winner_team,int result_frames,
                           unsigned player_input,int enabled);
#endif
