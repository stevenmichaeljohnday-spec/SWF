#include "swf500_engine_bridge.h"
#include "swf500_engine_compat.h"
/* Fail closed: no result for ROM arcade, port, modded, scene menus,
 * or Royal Rumble. Host has to provide dynamic actor RGBA sprites. */
int swf500_engine_match_layer_render(const swf500_runtime *runtime,
                                    const swf500_actor *actors,size_t count,
                                    uint8_t *frame,size_t length) {
    if(!runtime||!runtime->enabled)return 0;
    if(!wf_layer_native()||eng_scene_get()!=ENG_SCENE_MATCH||eng_gs_rumble())return 0;
    return swf500_runtime_render(runtime,actors,count,frame,length);
}
