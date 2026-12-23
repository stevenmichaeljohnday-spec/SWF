#ifndef SWF_WF2012_PAIR_LIVE_H
#define SWF_WF2012_PAIR_LIVE_H
#include "engine.h"
/* Source-derived frame compositor for a genuine NATIVE backbreaker action.
 * No damage, state, collision or input override. Only activated in a
 * deliberate lab run. Timing and x offset remain provisional.
 */
void wf2012_pair_live_reset(void);
void wf2012_pair_live_observe(const eng_state *st);
int wf2012_pair_live_pose(const eng_state *st,int object_index,
                          unsigned *pose,int *anchor_obj,int *offset_x);
#endif
