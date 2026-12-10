/* CP359: pure opt-in WarGames result-dismissal safety policy. */
#include "wg_result_exit.h"
int wg_result_exit_allowed(int winner_team,int result_frames,
                           unsigned player_input,int enabled){
    return enabled && (winner_team==0||winner_team==1) &&
           result_frames>=90 && (player_input&0x40u)!=0;
}
