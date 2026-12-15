#ifndef SWF_CP444_SYNTH_ENGINE_H
#define SWF_CP444_SYNTH_ENGINE_H
#include <stdint.h>
#define ENG_MAX_OBJS 12
typedef struct {
 int active;
 int16_t sx,sy;
 uint16_t spr,grap44;
 uint8_t apron,list;
} eng_obj;
typedef struct {int64_t frame;eng_obj obj[ENG_MAX_OBJS];} eng_state;
int eng_rumble_armed(void);
int eng_demo_active(void);
#endif
