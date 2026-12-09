#include "swf_rr_rope_pressure.h"
swf_rr_rope_result swf_rr_rope_attempt(int x, int left_rope, int right_rope,
                                       unsigned hp, unsigned hp_max)
{
    if (left_rope >= right_rope || hp_max == 0) return SWF_RR_ROPE_SAFE;
    /* Throw must start within 44 world pixels of an actual rope. */
    if (x > left_rope + 44 && x < right_rope - 44) return SWF_RR_ROPE_SAFE;
    if (x < left_rope - 8 || x > right_rope + 8) return SWF_RR_ROPE_SAFE;
    /* Resistance is initially deterministic: at > 2/3 hp, the existing
     * slam lands normally. Low-energy men can be ejected by genuine throws. */
    if ((unsigned long long)hp * 3u > (unsigned long long)hp_max * 2u)
        return SWF_RR_ROPE_RESIST;
    return SWF_RR_ROPE_EXIT;
}
