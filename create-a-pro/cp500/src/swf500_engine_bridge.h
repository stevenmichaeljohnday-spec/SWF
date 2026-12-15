#ifndef SWF500_ENGINE_BRIDGE_H
#define SWF500_ENGINE_BRIDGE_H
#include "swf500_scene.h"
/* Optional host integration seam. Must only be invoked from a native
 * post-match-scene rendering callback; it deliberately does not patch
 * protected engine core, ROM, scene dispatcher or Royal Rumble. */
int swf500_engine_match_layer_render(const swf500_runtime *runtime,
                                    const swf500_actor *actors,size_t n,
                                    uint8_t *frame,size_t length);
#endif
