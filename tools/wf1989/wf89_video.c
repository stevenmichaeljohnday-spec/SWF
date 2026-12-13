#include "wf89_video.h"
#include <string.h>
#include <stdint.h>
#include <limits.h>

int wf89_sprite_decode(const uint16_t packet[5], int flip_screen, wf89_sprite *out) {
    if (!packet || !out || (flip_screen != 0 && flip_screen != 1)) return WF89_VIDEO_BAD;
    memset(out, 0, sizeof *out);
    out->enabled = (uint8_t)(packet[1] & 1u);
    if (!out->enabled) return WF89_VIDEO_OK;
    unsigned yy=(packet[0]&0xffu)|((packet[1]&4u)<<6);
    unsigned xx=(packet[4]&0xffu)|((packet[1]&8u)<<5);
    out->y=(int)(((256u-yy)&0x1ffu))-16;
    out->x=(int)(((256u-xx)&0x1ffu))-16;
    out->flipy=(uint8_t)((packet[2]>>6)&1u);
    out->flipx=(uint8_t)((packet[2]>>7)&1u);
    out->chain=(uint8_t)(1u+((packet[1]>>1)&1u));
    out->bank=(uint8_t)((packet[1]>>4)&15u);
    out->tile=(uint16_t)(((packet[3]&0xffu)|((packet[2]&0x3fu)<<8)) & ~(unsigned)(out->chain-1u));
    if (flip_screen) {
        out->flipy^=1u;out->flipx^=1u;
        out->y=240-out->y;out->x=240-out->x;
    }
    return WF89_VIDEO_OK;
}
void wf89_palette_rgb(uint16_t word,uint8_t rgb[3]) {
    if (!rgb) return;
    rgb[0]=(uint8_t)((word&0xfu)*17u);
    rgb[1]=(uint8_t)(((word>>4)&0xfu)*17u);
    rgb[2]=(uint8_t)(((word>>8)&0xfu)*17u);
}
int wf89_render_sprites(const uint16_t *ram,size_t ram_words,
                        const uint16_t *palette,size_t palette_words,
                        const uint8_t *tiles,size_t tile_count,
                        int flip_screen,uint8_t *rgba,
                        unsigned width,unsigned height,wf89_draw_stats *stats) {
    if (stats) memset(stats,0,sizeof *stats);
    if (!ram||ram_words!=WF89_RAM_WORDS||!palette||palette_words!=WF89_PALETTE_WORDS||
        !tiles||!tile_count||tile_count>WF89_MAX_TILES||!rgba||
        !width||!height||width>4096||height>4096||
        (flip_screen!=0&&flip_screen!=1)) return WF89_VIDEO_BAD;
    wf89_draw_stats result={0};
    for (size_t offset=0;offset+5<=ram_words;offset+=5) {
        wf89_sprite s;
        if (wf89_sprite_decode(ram+offset,flip_screen,&s)!=WF89_VIDEO_OK) return WF89_VIDEO_BAD;
        result.packets++;
        if (!s.enabled) continue;
        result.enabled++;
        for (unsigned step=0;step<s.chain;step++) {
            unsigned tile_num=(unsigned)s.tile+step;
            if (tile_num>=tile_count) return WF89_VIDEO_BAD;
            int dx=s.x;
            int dy;
            if (flip_screen)
                dy=!s.flipy?s.y+(int)(16*step):s.y+(int)(16*(s.chain-1u-step));
            else
                dy=!s.flipy?s.y-(int)(16*(s.chain-1u-step)):s.y-(int)(16*step);
            result.tiles_drawn++;
            const uint8_t *tile=tiles+(size_t)tile_num*WF89_TILE_PIXELS;
            for (unsigned py=0;py<WF89_TILE_DIM;py++) {
                int screen_y=dy+(int)py;
                if (screen_y<0||screen_y>=(int)height) continue;
                unsigned sy=s.flipy?(WF89_TILE_DIM-1u-py):py;
                for (unsigned px=0;px<WF89_TILE_DIM;px++) {
                    int screen_x=dx+(int)px;
                    if (screen_x<0||screen_x>=(int)width) continue;
                    unsigned sx=s.flipx?(WF89_TILE_DIM-1u-px):px;
                    unsigned pen=tile[sy*WF89_TILE_DIM+sx];
                    if (pen>15) return WF89_VIDEO_BAD;
                    if (!pen) continue;
                    unsigned colour=WF89_SPRITE_PALETTE_BASE+(unsigned)s.bank*16u+pen;
                    uint8_t rgb[3];wf89_palette_rgb(palette[colour],rgb);
                    size_t at=((size_t)screen_y*width+(unsigned)screen_x)*4u;
                    rgba[at]=rgb[0];rgba[at+1]=rgb[1];rgba[at+2]=rgb[2];rgba[at+3]=255u;
                    result.pixels_drawn++;
                }
            }
        }
    }
    if (stats) *stats=result;
    return WF89_VIDEO_OK;
}
