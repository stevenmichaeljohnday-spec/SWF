#ifndef SWF500_ENGINE_COMPAT_H
#define SWF500_ENGINE_COMPAT_H
/* CP500 integration contract. In the native game build, use the original
 * Golden Master scene.h and layer.h: -DSWF500_USE_ORIGINAL_GM_HEADERS.
 * CI without the proprietary engine only checks this documented ABI seam. */
#ifdef SWF500_USE_ORIGINAL_GM_HEADERS
#include "scene.h"
#include "layer.h"
#else
typedef enum {
    ENG_SCENE_MATCH = 0,
    ENG_SCENE_GAMESELECT = 1,
    ENG_SCENE_CHARSELECT = 2
} eng_scene_id;
eng_scene_id eng_scene_get(void);
int eng_gs_rumble(void);
int wf_layer_native(void);
#endif
#endif
