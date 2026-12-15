#ifndef SWF_WF2012_PAIR_H
#define SWF_WF2012_PAIR_H
#include "wf2012_anim.h"
/* Source-ordinal choreography only: not FPS, collision or contact certification. */
typedef enum {
 WF2012_PAIR_OK=0, WF2012_PAIR_NONE, WF2012_PAIR_EXTERNAL,
 WF2012_PAIR_MISSING, WF2012_PAIR_NOT_RECIPROCAL, WF2012_PAIR_BAD_INPUT
} wf2012_pair_status;
typedef struct {
 uint16_t attacker_anim,victim_anim;
 uint8_t attacker_ordinal,victim_ordinal;
 int16_t attacker_sprite,victim_sprite;
 float source_xoffset,attacker_facing,victim_facing;
 uint16_t attacker_bottom_priority,attacker_upper_priority;
 uint16_t victim_bottom_priority,victim_upper_priority;
 float source_hurt_timming;
} wf2012_pair_sample;
wf2012_pair_status wf2012_pair_at(const wf2012_anim*,size_t,uint16_t,unsigned,wf2012_pair_sample*);
#endif
