#ifndef SWF_ACTOR_H
#define SWF_ACTOR_H
#include <stdint.h>
typedef struct {
    int handle;
    uint16_t walk, run, reach, depth, cadence, fire_hits, recovery_frames;
    uint16_t strike, alternate;
    unsigned height_mm, weight_g;
} swf_actor;
#include "engine.h"
typedef struct { swf_actor actors[ENG_MAX_OBJS]; } swf_match;
const swf_actor *swf_bound(const eng_obj *o);
int swf_step(eng_state *, const swf_match *);
#endif
