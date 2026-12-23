#ifndef SWF_CP472_TEST_ENGINE_H
#define SWF_CP472_TEST_ENGINE_H
#include <stdint.h>
/* CI-ONLY minimal type fixture. The ACTUAL original engine was compiled and
 * traced separately using CP125 in the isolated local native stage. */
#define ENG_MAX_OBJS 4
typedef struct {
 int active,wrestler;
 int16_t sx,sy;
 int32_t x,y,z;
 uint8_t landed;
 uint16_t state,anim_sel,frame,move_id,react_id;
 int partner;
 uint16_t hold_t,hit_mask;
} eng_obj;
typedef struct {
 int64_t frame;
 int scene;
 uint8_t rumble_phase;
 int32_t cam_x,cam_y;
 eng_obj obj[ENG_MAX_OBJS];
} eng_state;
#endif
