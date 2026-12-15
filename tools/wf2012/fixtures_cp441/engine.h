#ifndef SWF_CP441_FIXTURE_ENGINE_H
#define SWF_CP441_FIXTURE_ENGINE_H
#include <stdint.h>
#define ENG_MAX_OBJS 12
#define CF_PIN_CUE 1u
#define CF_SUB_HOLDER 2u
#define CF_SUB_VICTIM 4u
enum { ST_MOVE=5, ST_HOLD=12, ST_HELD=255 };
typedef struct {
    int active, wrestler, partner;
    uint16_t state, move_id, cue_flags, result;
} eng_obj;
typedef struct { int64_t frame; eng_obj obj[ENG_MAX_OBJS]; } eng_state;
#endif
