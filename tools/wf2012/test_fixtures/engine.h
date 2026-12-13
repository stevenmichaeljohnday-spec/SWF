#ifndef CP418_TEST_FIXTURE_ENGINE_H
#define CP418_TEST_FIXTURE_ENGINE_H
/* Minimal synthetic mirror. The full native build uses the real engine.h. */
#include <stdint.h>
#define ENG_MAX_OBJS 12
enum {ST_MOVE=5,ST_REACT=4,ST_HELD=255};
typedef struct {
    int active,wrestler,partner;
    uint16_t state,move_id,frame,count,result,spr;
} eng_obj;
typedef struct {int64_t frame; eng_obj obj[ENG_MAX_OBJS];} eng_state;
int eng_rumble_armed(void);
#endif
