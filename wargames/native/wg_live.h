#ifndef SWF_WG_LIVE_H
#define SWF_WG_LIVE_H
#include "engine.h"
void wg_live_begin(eng_state *st);
int wg_live_active(const eng_state *st);
int wg_live_contact(const eng_state *st,int first,int second);
void wg_live_retarget(eng_state *st);
void wg_live_before_motion(eng_state *st,int slot);
void wg_live_after_motion(eng_state *st,int slot);
void wg_live_finish_frame(eng_state *st);
int wg_live_ring(const eng_state *st,int slot);
#endif
