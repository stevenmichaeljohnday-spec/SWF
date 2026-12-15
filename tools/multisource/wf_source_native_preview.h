#ifndef SWF_SOURCE_NATIVE_PREVIEW_H
#define SWF_SOURCE_NATIVE_PREVIEW_H
#include "engine.h"
#include <stdint.h>
/* Optional read-only visual smoke. Does not mutate gameplay or substitute
 * stock combat. Explicit source wrestler IDs and source animation ordinals
 * are required because verified 2012->1991 move crosswalks do not exist yet. */
int wf_source_native_preview_should_replace(const eng_state *st,int object_index);
void wf_source_native_preview_draw(const eng_state *st,
                                   uint32_t *pixels,unsigned w,unsigned h);
#endif
