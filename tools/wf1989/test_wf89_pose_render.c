#include "wf89_pose_render.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void packet(uint16_t *p, int x, int y, unsigned tile, unsigned bank) {
    unsigned xx = (256u - (unsigned)(x + 16)) & 511u;
    unsigned yy = (256u - (unsigned)(y + 16)) & 511u;
    p[0] = (uint16_t)(yy & 255u);
    p[1] = (uint16_t)(1u | (bank << 4) | ((yy >> 6) & 4u) | ((xx >> 5) & 8u));
    p[2] = (uint16_t)((tile >> 8) & 63u);
    p[3] = (uint16_t)(tile & 255u);
    p[4] = (uint16_t)(xx & 255u);
}
int main(void) {
    uint8_t *tiles = calloc(WF89_MAX_TILES, WF89_TILE_PIXELS);
    uint8_t *rgba = malloc(WF89_POSE_BYTES);
    assert(tiles && rgba);
    tiles[42u * WF89_TILE_PIXELS + 1u] = 1;
    tiles[55u * WF89_TILE_PIXELS + 2u] = 2;
    uint16_t palette[WF89_PALETTE_WORDS] = {0};
    palette[WF89_SPRITE_PALETTE_BASE + 3u * 16u + 1u] = 0x0321u;
    palette[WF89_SPRITE_PALETTE_BASE + 4u * 16u + 2u] = 0x0765u;
    uint16_t ram[WF89_RAM_WORDS] = {0};
    packet(ram, 30, 60, 42, 3);
    packet(ram + 5, 120, 60, 55, 4);
    uint16_t index = 0;
    wf89_pose_render_info info = {0};
    memset(rgba, 0xa5, WF89_POSE_BYTES);
    assert(wf89_pose_render(ram, WF89_RAM_WORDS, palette, WF89_PALETTE_WORDS,
                            tiles, WF89_MAX_TILES, &index, 1,
                            rgba, WF89_POSE_BYTES, &info) == WF89_VIDEO_OK);
    assert(info.selected_packet_count == 1 && info.visible_pixels == 1);
    assert(info.x0 == 31 && info.y0 == 60 && info.x1 == 32 && info.y1 == 61);
    size_t at = ((size_t)60 * WF89_POSE_WIDTH + 31u) * 4u;
    assert(rgba[at] == 17 && rgba[at+1] == 34 &&
           rgba[at+2] == 51 && rgba[at+3] == 255);
    assert(rgba[((size_t)60 * WF89_POSE_WIDTH + 122u) * 4u + 3u] == 0);
    uint16_t selected[2] = {1,0};
    assert(wf89_pose_render(ram, WF89_RAM_WORDS, palette, WF89_PALETTE_WORDS,
                            tiles, WF89_MAX_TILES, selected, 2,
                            rgba, WF89_POSE_BYTES, &info) == WF89_VIDEO_OK);
    assert(info.visible_pixels == 2 && info.x0 == 31 && info.x1 == 123);
    selected[1] = 1;
    unsigned char previous = rgba[at];
    wf89_pose_render_info before = info;
    assert(wf89_pose_render(ram, WF89_RAM_WORDS, palette, WF89_PALETTE_WORDS,
                            tiles, WF89_MAX_TILES, selected, 2,
                            rgba, WF89_POSE_BYTES, &info) == WF89_VIDEO_BAD);
    assert(rgba[at] == previous && memcmp(&info, &before, sizeof(info)) == 0);
    selected[0] = 2;
    assert(wf89_pose_render(ram, WF89_RAM_WORDS, palette, WF89_PALETTE_WORDS,
                            tiles, WF89_MAX_TILES, selected, 1,
                            rgba, WF89_POSE_BYTES, &info) == WF89_VIDEO_BAD);
    selected[0] = 0;
    assert(wf89_pose_render(ram, WF89_RAM_WORDS, palette, WF89_PALETTE_WORDS,
                            tiles, WF89_MAX_TILES, selected, 1,
                            rgba, WF89_POSE_BYTES - 1u, &info) == WF89_VIDEO_BAD);
    packet(ram, 400, 400, 42, 3);
    assert(wf89_pose_render(ram, WF89_RAM_WORDS, palette, WF89_PALETTE_WORDS,
                            tiles, WF89_MAX_TILES, selected, 1,
                            rgba, WF89_POSE_BYTES, &info) == WF89_VIDEO_BAD);
    free(tiles); free(rgba);
    puts("CP431_SOURCE_PACKET_POSE_PASS");
    return 0;
}
