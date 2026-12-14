#include "wf89_pose_render.h"
#include <stdlib.h>
#include <string.h>

int wf89_pose_render(const uint16_t *ram, size_t words,
                     const uint16_t *palette, size_t palette_words,
                     const uint8_t *tiles, size_t tile_count,
                     const uint16_t *indices, size_t count,
                     uint8_t *rgba, size_t rgba_bytes,
                     wf89_pose_render_info *info) {
    if (!ram || words != WF89_RAM_WORDS || !palette ||
        palette_words != WF89_PALETTE_WORDS || !tiles ||
        tile_count != WF89_MAX_TILES || !indices || !count ||
        count > WF89_MAX_SPRITES || !rgba || rgba_bytes != WF89_POSE_BYTES ||
        !info) return WF89_VIDEO_BAD;
    uint8_t seen[WF89_MAX_SPRITES] = {0};
    uint16_t selected_ram[WF89_RAM_WORDS] = {0};
    for (size_t j = 0; j < count; ++j) {
        size_t index = indices[j];
        if (index >= WF89_MAX_SPRITES || seen[index]) return WF89_VIDEO_BAD;
        seen[index] = 1;
        const uint16_t *packet = ram + index * 5u;
        wf89_sprite sprite;
        if (wf89_sprite_decode(packet, 0, &sprite) != WF89_VIDEO_OK ||
            !sprite.enabled || (size_t)sprite.tile + sprite.chain > tile_count)
            return WF89_VIDEO_BAD;
        memcpy(selected_ram + index * 5u, packet, 5u * sizeof(uint16_t));
    }
    uint8_t *temporary = calloc(WF89_POSE_BYTES, 1u);
    if (!temporary) return WF89_VIDEO_BAD;
    wf89_draw_stats draw = {0};
    int code = wf89_render_sprites(selected_ram, WF89_RAM_WORDS,
                                  palette, palette_words, tiles, tile_count,
                                  0, temporary, WF89_POSE_WIDTH,
                                  WF89_POSE_HEIGHT, &draw);
    if (code != WF89_VIDEO_OK) {
        free(temporary);
        return WF89_VIDEO_BAD;
    }
    unsigned x0 = WF89_POSE_WIDTH, y0 = WF89_POSE_HEIGHT, x1 = 0, y1 = 0;
    uint32_t visible = 0;
    for (unsigned y = 0; y < WF89_POSE_HEIGHT; ++y) {
        for (unsigned x = 0; x < WF89_POSE_WIDTH; ++x) {
            size_t at = ((size_t)y * WF89_POSE_WIDTH + x) * 4u + 3u;
            if (!temporary[at]) continue;
            ++visible;
            if (x < x0) x0 = x;
            if (y < y0) y0 = y;
            if (x + 1u > x1) x1 = x + 1u;
            if (y + 1u > y1) y1 = y + 1u;
        }
    }
    if (!visible) {
        free(temporary);
        return WF89_VIDEO_BAD;
    }
    wf89_pose_render_info staged = {
        (uint16_t)count, (uint16_t)x0, (uint16_t)y0,
        (uint16_t)x1, (uint16_t)y1, visible, draw.pixels_drawn
    };
    memcpy(rgba, temporary, WF89_POSE_BYTES);
    *info = staged;
    free(temporary);
    return WF89_VIDEO_OK;
}
