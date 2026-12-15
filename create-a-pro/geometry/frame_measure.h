#ifndef SWF_CP394_FRAME_MEASURE_H
#define SWF_CP394_FRAME_MEASURE_H
#include "contact_audit.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
/* Pixel-level occupied silhouette, NOT physics / hitbox / anatomical landmarks.
 * Foreground 1..255, transparent 0. Coordinates are in one 320x240 stage.
 * image_bytes is required to prevent out-of-bounds caller allocations. */
typedef struct {
    const uint8_t *pixels;
    size_t image_bytes;
    uint16_t width, height, stride;
    uint32_t frame_id;
    bool source_verified; /* must derive from an authentic, identified frame */
} swf_frame_mask;
typedef struct {
    uint16_t x0, y0, x1, y1; /* half-open occupied bbox */
    uint32_t occupied_pixels;
} swf_frame_bounds;
/* Fails closed on empty mask, invalid dimensions or mismatched buffers. */
swf_geo_status swf_measure_frame(const swf_frame_mask *frame, swf_frame_bounds *out);
/* Actual measured contour pixels at same raster row; no inferred body parts. */
swf_geo_status swf_frame_edge(const swf_frame_mask *frame, uint16_t row,
                              bool rightmost, swf_geo_point *out);
/* Bridges two measured silhouettes to CP393's numerical sample. Always
 * requires separate human review of actual animations, action and hitboxes. */
swf_geo_status swf_contact_from_frame_masks(const swf_frame_mask *attacker,
    const swf_frame_mask *victim, uint16_t scanline, int32_t tolerance_x,
    int32_t tolerance_y, swf_contact_result *result);
#endif
