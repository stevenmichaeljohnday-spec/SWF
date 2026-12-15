#ifndef SWF_CP403_SAVAGE_PIXELS_H
#define SWF_CP403_SAVAGE_PIXELS_H
#include "savage_player.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
typedef struct {
    uint8_t *rgba;
    uint16_t width, height;
    size_t byte_count;
} swf_savage_pixels;
typedef enum {
    SWF_SAVAGE_PIX_OK=0, SWF_SAVAGE_PIX_NULL, SWF_SAVAGE_PIX_INVALID,
    SWF_SAVAGE_PIX_GEOMETRY, SWF_SAVAGE_PIX_TRUNCATED, SWF_SAVAGE_PIX_MEMORY
} swf_savage_pix_status;
/* Exact CP399 original donor decoder PAM P7, matched to a generation-checked
   CP402 draw command. Commercial donor pixels do not enter the repository. */
swf_savage_pix_status swf_savage_pixels_load(FILE *file,
    const savage_draw_command *command, swf_savage_pixels *out);
void swf_savage_pixels_free(swf_savage_pixels *pixels);
/* Preview-only compositing into an opaque 0xFFRRGGBB framebuffer. */
swf_savage_pix_status swf_savage_pixels_blit(const swf_savage_pixels *pixels,
    const savage_draw_command *command, uint32_t *target,
    uint32_t target_width, uint32_t target_height, size_t target_length);
#endif
