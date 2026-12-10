#include "wg_progress.h"
#include <limits.h>
void wg_progress_reset(wg_progress *p){if(p){p->last_hp=0;p->idle_frames=0;p->initialized=0;}}
unsigned wg_progress_update(wg_progress *p,unsigned hp_total,int match_beyond){
 if(!p)return 0;
 if(!match_beyond){wg_progress_reset(p);return 0;}
 if(!p->initialized||hp_total!=p->last_hp){
   p->initialized=1;p->last_hp=hp_total;p->idle_frames=0;
 }else if(p->idle_frames<UINT_MAX)p->idle_frames++;
 return p->idle_frames;
}
