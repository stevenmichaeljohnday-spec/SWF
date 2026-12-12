/* CP375 native Arcade result presentation: completion -> 180-frame bracket
 * reveal -> approved winner-specific championship art. */
#include "swf_arcade_finale.h"
int swf_arcade_finale_phase(int completed,int64_t terminal_frame,int64_t frame){
    if(!completed||terminal_frame<0||frame<terminal_frame)return SWF_FINALE_NONE;
    /* Both counters are nonnegative after the guards above, and frame >=
     * terminal_frame; subtraction is mathematically bounded by INT64_MAX. */
    return frame-terminal_frame<SWF_FINALE_REVEAL_FRAMES?
        SWF_FINALE_REVEAL:SWF_FINALE_CHAMPION;
}
/* Terminal presentation remains read-only; winner_state comes from the
 * completed native tournament bracket, never the donor wrestler slot. */
int swf_arcade_finale_card_event(int completed,int winner_state,
                                  int64_t terminal_frame,int64_t frame){
    return winner_state==1 &&
           swf_arcade_finale_phase(completed,terminal_frame,frame)==SWF_FINALE_CHAMPION;
}
