#include "wf89_video.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void xy(uint16_t p[5],int x,int y,int bank,unsigned num,int chained,int fx,int fy){
    /* reverse original MAME position encoding for synthetic fixtures */
    unsigned xx=(256u-(unsigned)(x+16))&511u;
    unsigned yy=(256u-(unsigned)(y+16))&511u;
    p[0]=(uint16_t)(yy&255u);
    p[1]=(uint16_t)(1u|((unsigned)bank<<4)|(chained?2u:0u)|((yy>>6)&4u)|((xx>>5)&8u));
    p[2]=(uint16_t)(((num>>8)&63u)|(fx?128u:0u)|(fy?64u:0u));
    p[3]=(uint16_t)(num&255u);p[4]=(uint16_t)(xx&255u);
}
int main(void){
    uint8_t rgb[3];wf89_palette_rgb(0x0a3f,rgb);
    assert(rgb[0]==255&&rgb[1]==51&&rgb[2]==170);
    wf89_sprite s;uint16_t p[5]={0};
    xy(p,40,65,3,6,1,0,0);
    assert(wf89_sprite_decode(p,0,&s)==WF89_VIDEO_OK);
    assert(s.enabled&&s.x==40&&s.y==65&&s.bank==3&&s.chain==2&&s.tile==6);
    assert(wf89_sprite_decode(p,1,&s)==WF89_VIDEO_OK);
    assert(s.x==200&&s.y==175&&s.flipx&&s.flipy);
    uint16_t ram[WF89_RAM_WORDS]={0},pal[WF89_PALETTE_WORDS]={0};
    uint8_t tiles[8*WF89_TILE_PIXELS]={0};
    uint8_t *rgba=calloc((size_t)256*240*4,1);assert(rgba);
    xy(ram,40,65,3,6,1,0,0); /* top tile #6 at y49; bottom #7 at y65 */
    tiles[6*256+0]=1;tiles[7*256+0]=2;
    pal[WF89_SPRITE_PALETTE_BASE+3*16+1]=0x000f;
    pal[WF89_SPRITE_PALETTE_BASE+3*16+2]=0x00f0;
    wf89_draw_stats stats;
    assert(wf89_render_sprites(ram,WF89_RAM_WORDS,pal,WF89_PALETTE_WORDS,
               tiles,8,0,rgba,256,240,&stats)==WF89_VIDEO_OK);
    assert(stats.packets==102 && stats.enabled==1 && stats.tiles_drawn==2 && stats.pixels_drawn==2);
    size_t red=((49u*256+40)*4);size_t green=((65u*256+40)*4);
    assert(rgba[red]==255 && rgba[red+1]==0 && rgba[red+3]==255);
    assert(rgba[green]==0 && rgba[green+1]==255 && rgba[green+3]==255);
    assert(rgba[4*((50u*256)+40)+3]==0);
    memset(rgba,0,(size_t)256*240*4);
    assert(wf89_render_sprites(ram,WF89_RAM_WORDS,pal,WF89_PALETTE_WORDS,
               tiles,8,1,rgba,256,240,&stats)==WF89_VIDEO_OK);
    /* Mirror position and both tile orientations, including chained order. */
    size_t flipped=((206u*256+215u)*4u);
    assert(rgba[flipped]==255&&rgba[flipped+3]==255);
    assert(wf89_render_sprites(ram,511,pal,WF89_PALETTE_WORDS,tiles,8,0,rgba,256,240,&stats)==WF89_VIDEO_BAD);
    assert(wf89_render_sprites(ram,WF89_RAM_WORDS,pal,WF89_PALETTE_WORDS,tiles,6,0,rgba,256,240,&stats)==WF89_VIDEO_BAD);
    assert(wf89_sprite_decode(NULL,0,&s)==WF89_VIDEO_BAD);
    assert(wf89_sprite_decode(p,4,&s)==WF89_VIDEO_BAD);
    free(rgba);
    puts("CP423_TECHNOS_VIDEO_COMPOSITOR_PASS");
    return 0;
}
