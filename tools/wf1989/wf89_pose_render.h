#ifndef SWF_WF89_POSE_RENDER_H
#define SWF_WF89_POSE_RENDER_H
#include "wf89_video.h"
#include <stddef.h>
#include <stdint.h>
#define WF89_POSE_WIDTH 256u
#define WF89_POSE_HEIGHT 240u
#define WF89_POSE_BYTES (WF89_POSE_WIDTH * WF89_POSE_HEIGHT * 4u)
typedef struct {
    uint16_t selected_packet_count;
    uint16_t x0, y0, x1, y1;
    uint32_t visible_pixels;
    uint32_t compositor_pixels_drawn;
} wf89_pose_render_info;
/* Original 4bpp source-only pixel compositor: selected packets only.
   Does not establish source wrestler ownership. On error both output and info
   remain unchanged. Source canvas is always 256 x 240 pixels. */
int wf89_pose_render(const uint16_t *sprite_ram, size_t sprite_words,
                     const uint16_t *palette, size_t palette_words,
                     const uint8_t *tiles, size_t tile_count,
                     const uint16_t *packet_indices, size_t packet_count,
                     uint8_t *rgba, size_t rgba_bytes,
                     wf89_pose_render_info *info);
#endif
