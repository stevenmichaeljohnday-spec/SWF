#ifndef SWF482_SPRITE_CONVERSION_H
#define SWF482_SPRITE_CONVERSION_H
#include <stdint.h>
#include "swf481_retro_map.h"
#include "swf477_yytex.h"
typedef struct { uint32_t left, top, width, height; uint32_t opaque_pixels; } swf482_pose_box;
/* Reconstructs the exact source sprite canvas. This performs no scaling, timing
 * inference, retouching or gameplay acceptance. Caller frees output. */
int swf482_reconstruct_source(const swf481_page *page,
                             const swf477_image *atlas, swf477_image *out);
/* Source alpha bounding box. Zero-sized box means fully transparent. */
int swf482_measure_pose(const swf477_image *canvas,swf482_pose_box *out);
/* Deterministic, strictly nearest-neighbour transform for an experimental
 * art-treatment preview only. Does NOT approve an SWF conversion. */
int swf482_preview_nearest(const swf477_image *source,
                           uint32_t target_width,uint32_t target_height,
                           swf477_image *out);
#endif
