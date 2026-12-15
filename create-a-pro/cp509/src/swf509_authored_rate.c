#include "swf509_authored_rate.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
int swf509_sample_default(const swf509_sprite_rate *rate, uint64_t game_tick,
                          double source_fps, uint32_t *ordinal) {
    if (rate == NULL || ordinal == NULL || rate->frame_count == 0U ||
        !isfinite(rate->source_speed) || rate->source_speed < 0.0 ||
        !isfinite(source_fps) || source_fps <= 0.0 || rate->speed_type > 1U)
        return -1;
    double increment = rate->speed_type == 0U ? rate->source_speed/source_fps : rate->source_speed;
    /* For long-running source clips, an unbounded tick must not overflow a native index. */
    double raw = floor((double)game_tick*increment + 1e-10);
    if (!isfinite(raw) || raw < 0.0) return -1;
    if (raw >= (double)rate->frame_count || raw > (double)UINT32_MAX) return 1;
    *ordinal = (uint32_t)raw;
    return 0;
}
