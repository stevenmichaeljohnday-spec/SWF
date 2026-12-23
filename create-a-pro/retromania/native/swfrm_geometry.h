#ifndef SWFRM_GEOMETRY_H
#define SWFRM_GEOMETRY_H
#include <stddef.h>
#include <stdint.h>
/* Source-measured idle bbox and CP475 target body dimensions. Original art preserved. */
typedef struct {
    uint16_t source_w,source_h,source_body_left,source_body_top;
    uint16_t source_body_w,source_body_h,target_body_w,target_body_h;
    uint8_t calibration_present;
} swfrm_geometry_profile;
/* Source colour/pixel-preserving nearest-neighbour, anchored to measured
 * horizontal actor center and foot baseline; never changes source image. */
int swfrm_geometry_transform(const uint8_t *source,size_t source_bytes,
    const swfrm_geometry_profile *profile,uint8_t *dest,size_t dest_bytes);
#endif
