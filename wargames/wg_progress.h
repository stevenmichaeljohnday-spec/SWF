#ifndef SWF_WG_PROGRESS_H
#define SWF_WG_PROGRESS_H
#include <stdint.h>
/* Passive diagnostic for fully-entered WarGames matches. No gameplay effects. */
typedef struct {unsigned last_hp;unsigned idle_frames;int initialized;} wg_progress;
void wg_progress_reset(wg_progress *p);
unsigned wg_progress_update(wg_progress *p,unsigned hp_total,int match_beyond);
#endif
