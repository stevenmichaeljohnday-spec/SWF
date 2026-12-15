#ifndef SWFM_TEST_ONLY_ENGINE_H
#define SWFM_TEST_ONLY_ENGINE_H
#include <stdint.h>
/* CI-ONLY structural projection. The local full-engine test compiles
 * against the real Golden Master engine.h separately. */
#define SF_QUEUED 0x8000u
#define ENG_MAX_OBJS 12
typedef struct { int active; uint16_t spr; int32_t y; int16_t sx,sy; uint16_t st_flags; int apron; int list; } eng_obj;
typedef struct { int scene; int64_t frame; eng_obj obj[ENG_MAX_OBJS]; } eng_state;
#endif
