#include "swf_rr_target.h"
#include "swf_rr_rope_pressure.h"
#include <limits.h>
static unsigned magnitude(int x) { return x < 0 ? (unsigned)(-(long long)x) : (unsigned)x; }
int swf_rr_target_score(int dx, int dy, int target_x, int left_rope,
                        int right_rope, unsigned hp, unsigned hp_max,
                        int event_pressure)
{
    unsigned raw = magnitude(dx) / 2u + magnitude(dy);
    int score = raw > INT_MAX ? INT_MAX : (int)raw;
    if (!event_pressure || !hp_max || left_rope >= right_rope)
        return score;
    /* Prefer a weak opponent already close to the real side-rope geometry.
     * No fabricated knockback, collision, elimination or slot recycling. */
    if (swf_rr_rope_attempt(target_x, left_rope, right_rope,
                            hp, hp_max) == SWF_RR_ROPE_EXIT)
        score -= 140;
    else if ((unsigned long long)hp * 3u <= (unsigned long long)hp_max * 2u)
        score -= 16;
    return score;
}
