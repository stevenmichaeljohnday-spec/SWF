#ifndef SWFRM_CP494_TEST_ONLY_ENGINE_H
#define SWFRM_CP494_TEST_ONLY_ENGINE_H
/* TEST-ONLY projection of the REAL Golden Master eng_state fields consumed by
 * swfrm_live_engine_bridge.c. This is NOT the original native struct layout.
 * Full-layout compilation uses the original engine.h, rules.def and bus.h
 * in the private Golden Master test package and must be separately verified. */
#include <stdint.h>
#define ENG_MAX_OBJS 12
#define SF_ELIMINATED 0x0010u
typedef struct {
 int active,wrestler;
 uint16_t st_flags,hp,hp_max,state,frame;
 int32_t x,y,z;
} eng_obj;
typedef struct {
 int64_t frame;
 int scene;
 int intro;
 uint8_t rumble_phase,rumble_pending;
 eng_obj obj[ENG_MAX_OBJS];
} eng_state;
#endif
