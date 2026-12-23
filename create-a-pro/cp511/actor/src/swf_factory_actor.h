#ifndef SWF_FACTORY_ACTOR_H
#define SWF_FACTORY_ACTOR_H
#include "engine.h"
#include "swf_factory_rgba.h"
#include <stdint.h>
/* CP511 WIP: diagnostic render observer only. Stock actor slots remain unmodified.
 * Actor 0 is visually represented by Savage; actor 2 by Bulldog during this
 * controlled development match; neither gains an independent roster ID here. */
typedef struct {
    unsigned drawn;
    unsigned slot_mask;
    int feet_x[2], feet_y[2];
} swf_factory_actor_result;
int swf_factory_actor_compose(uint32_t *frame, uint32_t w, uint32_t h,
    const eng_state *state, const swf_factory_rgba *savage,
    const swf_factory_rgba *bulldog, swf_factory_actor_result *result);
int swf_factory_actor_capture(const char *assets_dir, const char *out_path,
    uint32_t *frame, uint32_t w, uint32_t h, const eng_state *state);
#endif
