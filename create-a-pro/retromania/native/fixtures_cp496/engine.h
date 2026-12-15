#ifndef SWFRM_CP496_TEST_ENGINE_H
#define SWFRM_CP496_TEST_ENGINE_H
/* TEST-ONLY structure projection, never the private original CP125 ABI. */
#include <stdint.h>
#define ENG_MAX_OBJS 12
#define SF_ELIMINATED 0x0010u
typedef struct {
 int active,wrestler;
 uint16_t state,move_id,react_id,hp,dmg,st_flags,pinning,result;
 int partner,opp;
} eng_obj;
typedef struct {int64_t frame;eng_obj obj[ENG_MAX_OBJS];} eng_state;
#endif
