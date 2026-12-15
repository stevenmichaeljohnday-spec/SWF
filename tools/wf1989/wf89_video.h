#ifndef SWF_WF89_VIDEO_H
#define SWF_WF89_VIDEO_H
#include <stddef.h>
#include <stdint.h>
#define WF89_RAM_WORDS 512u
#define WF89_PALETTE_WORDS 384u
#define WF89_TILE_DIM 16u
#define WF89_TILE_PIXELS 256u
#define WF89_MAX_TILES 16384u
#define WF89_SPRITE_PALETTE_BASE 128u
#define WF89_MAX_SPRITES 102u

typedef struct {
    uint16_t tile;
    uint8_t bank, flipx, flipy, chain, enabled;
    int x,y;
} wf89_sprite;
typedef struct {
    uint32_t packets, enabled, tiles_drawn, pixels_drawn;
} wf89_draw_stats;
enum { WF89_VIDEO_OK=0, WF89_VIDEO_BAD=-1 };
/* Five 16-bit words per sprite, matching Technos' original wwfsstar driver.
   Screen-space bounds and screen flip are not wrestler geometry/physics. */
int wf89_sprite_decode(const uint16_t packet[5], int flip_screen, wf89_sprite *out);
void wf89_palette_rgb(uint16_t xbgr444, uint8_t rgb[3]);
/* Draw decoded 4bpp tiles, zero pen transparent, preserving packet order. */
int wf89_render_sprites(const uint16_t *ram, size_t ram_words,
                        const uint16_t *palette, size_t palette_words,
                        const uint8_t *tiles, size_t tile_count,
                        int flip_screen, uint8_t *rgba,
                        unsigned width, unsigned height,
                        wf89_draw_stats *stats);
#endif
