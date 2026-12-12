#ifndef SWF_ARCADE_FINALE_H
#define SWF_ARCADE_FINALE_H
#include <stdint.h>
/* Presentation-only. Never writes match or bracket data. */
enum { SWF_FINALE_NONE=0, SWF_FINALE_REVEAL=1, SWF_FINALE_CHAMPION=2 };
#define SWF_FINALE_REVEAL_FRAMES 180
int swf_arcade_finale_phase(int completed,int64_t terminal_frame,int64_t frame);
/* Card announcement is only valid for a genuine decided champion; vacant or
 * unresolved native tournaments do NOT emit a winner presentation event. */
int swf_arcade_finale_card_event(int completed,int winner_state,
                                  int64_t terminal_frame,int64_t frame);
#endif
