#ifndef SWF_WF2012_PAIR_PREVIEW_H
#define SWF_WF2012_PAIR_PREVIEW_H
#include <stdint.h>
/* Opt-in native renderer laboratory. Does NOT replace combat state, hit detection,
 * frame pacing, recovery or 1991 mechanics. Frames are original 2012 positions.
 */
int wf2012_pair_preview_pose(int wrestler, int64_t frame,
                             unsigned *pose, int *offset_x);
/* 14 source attacker samples paired with 12 source victim samples. */
int wf2012_pair_victim_index(int attacker_ordinal);
extern const unsigned char wf2012_pair_native_role_mask[76];
#endif
