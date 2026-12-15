#ifndef SWF509_AUTHORED_RATE_H
#define SWF509_AUTHORED_RATE_H
#include <stdint.h>
typedef struct {
    uint32_t frame_count;
    double source_speed;
    uint32_t speed_type; /* 0=frames/sec, 1=frames/engine-step */
} swf509_sprite_rate;
/* 0: valid source ordinal; 1: advanced beyond authored source sequence; -1: invalid input.
 * Source-authored default sampling ONLY. Never implies matching runtime image_speed,
 * animation looping, attack/recipient pairing, or verified in-game synchronisation. */
int swf509_sample_default(const swf509_sprite_rate *rate, uint64_t game_tick,
                          double source_fps, uint32_t *ordinal);
#endif
