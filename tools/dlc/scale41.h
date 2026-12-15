/* CP399: exact fixed-point 41% sprite geometry, source pixels untouched. */
#ifndef SWF_SCALE41_H
#define SWF_SCALE41_H
#include <stdint.h>
static inline int32_t swf_scale41(int32_t n) {
    int64_t v = (int64_t)n * 41;
    return (int32_t)(v >= 0 ? (v + 50) / 100 : -((-v + 50) / 100));
}
#endif
