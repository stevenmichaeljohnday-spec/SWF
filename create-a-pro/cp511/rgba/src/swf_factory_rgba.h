#ifndef SWF_FACTORY_RGBA_H
#define SWF_FACTORY_RGBA_H
#include <stdint.h>
#include <stddef.h>
/* Native renderer uses opaque ARGB8888. No palette/colour-count restriction. */
typedef struct { uint32_t w,h; uint8_t *rgba; } swf_factory_rgba;
int swf_factory_rgba_load(const char *path, swf_factory_rgba *out);
void swf_factory_rgba_free(swf_factory_rgba *src);
int swf_factory_rgba_blit(uint32_t *pixels, uint32_t w, uint32_t h, uint32_t stride,
                          const swf_factory_rgba *src, int left, int top);
/* Renders supplied approved artwork on top of a real native-engine frame.
 * It is a diagnostic, NOT a game actor binding, collision or playable slot. */
int swf_factory_rgba_preview(const char *directory, const char *out_path,
                             const uint32_t *native_pixels, uint32_t w, uint32_t h);
#endif
