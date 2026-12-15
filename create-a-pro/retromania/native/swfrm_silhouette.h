#ifndef SWFRM_SILHOUETTE_H
#define SWFRM_SILHOUETTE_H
#include "swfrm_stage.h"
#include <stdint.h>
/* Diagnostic only: per-source-frame visible silhouette overlap is NOT a
 * gameplay hit, original move timing, or an authenticated paired animation. */
typedef struct {
 uint32_t source_pixels_a, source_pixels_b, overlap_pixels;
 uint16_t min_x_a,min_y_a,max_x_a,max_y_a;
 uint16_t min_x_b,min_y_b,max_x_b,max_y_b;
 uint16_t horizontal_bbox_gap,vertical_bbox_gap;
 uint8_t clipped_a,clipped_b;
} swfrm_silhouette_measure;
/* Requires two distinct approved-source actors and valid authentic frame IDs.
 * Returns 0 only for full, non-clipped source silhouettes; on errors output
 * remains unchanged. Bounds are inclusive and measured in stage pixels. */
int swfrm_measure_source_silhouettes(const swfrm_bank *bank,
 const swfrm_stage_actor actors[2],swfrm_silhouette_measure *out);
#endif
