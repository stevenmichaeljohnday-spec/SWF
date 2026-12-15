#ifndef SWF_SCENE_CATALOG_H
#define SWF_SCENE_CATALOG_H
#include "scene_timeline.h"
enum {
 SWF_ID_WM3_CART=3003, SWF_ID_WM6_CART=3006,
 SWF_ID_ALT_RAMP=4001, SWF_ID_BACKSTAGE=4002,
 SWF_ID_AMBULANCE=4003, SWF_ID_BURIED_ALIVE=4004, SWF_ID_MDM_ANDRE=4005
};
const swf_sequence *swf_catalog_get(uint32_t scene_id);
size_t swf_catalog_size(void);
#endif
