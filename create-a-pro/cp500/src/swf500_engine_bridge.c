#include "swf500_engine_bridge.h"
#include "swf500_engine_compat.h"
/* The CP125 master declares wf_layer_native() in layer.h but does not
 * implement it. Treat the missing optional native-layer function as disabled,
 * so linking this additive module into a copied stock engine is safe.
 * Newer independent native engines can provide the real function. */
#if defined(__clang__) || defined(__GNUC__)
extern int wf_layer_native(void) __attribute__((weak));
#endif
/* Fail closed: no result for ROM arcade, port, modded, scene menus,
 * or Royal Rumble. Host has to provide dynamic actor RGBA sprites. */
int swf500_engine_match_layer_render(const swf500_runtime *runtime,
                                    const swf500_actor *actors,size_t count,
                                    uint8_t *frame,size_t length) {
    if(!runtime||!runtime->enabled)return 0;
    #if defined(__clang__) || defined(__GNUC__)
    if(!wf_layer_native)return 0;
#endif
    if(!wf_layer_native()||eng_scene_get()!=ENG_SCENE_MATCH||eng_gs_rumble())return 0;
    return swf500_runtime_render(runtime,actors,count,frame,length);
}
