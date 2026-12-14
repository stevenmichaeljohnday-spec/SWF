#include "wf1989_sprite_assembly.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void wbe(uint8_t *ram,size_t off,uint16_t val){ram[off]=(uint8_t)(val>>8);ram[off+1]=(uint8_t)val;}
static void make(uint8_t *ram,uint32_t rec,uint16_t w0,uint16_t w1,
 uint16_t w2,uint16_t w3,uint16_t w4){
 size_t off=(size_t)rec*10;wbe(ram,off,w0);wbe(ram,off+2,w1);
 wbe(ram,off+4,w2);wbe(ram,off+6,w3);wbe(ram,off+8,w4);
}
int main(void){
 uint8_t ram[WF1989_SPR_RAM_BYTES]={0};
 wf1989_sprite_frame f={0};
 assert(wf1989_assemble_sprite_ram(ram,sizeof(ram),0,&f)==WF1989_ASSEMBLY_OK);
 assert(f.count==0&&f.disabled_records==102);
 /* x=32, y=100, chain 2, tile number 22 (even), bank 3 */
 make(ram,0,140,0x0033,0x0000,22,208);
 assert(wf1989_assemble_sprite_ram(ram,sizeof(ram),0,&f)==WF1989_ASSEMBLY_OK);
 assert(f.enabled_records==1&&f.disabled_records==101&&f.count==2);
 assert(f.parts[0].tile==22&&f.parts[1].tile==23);
 assert(f.parts[0].x==32&&f.parts[0].y==84);
 assert(f.parts[1].x==32&&f.parts[1].y==100);
 assert(f.parts[0].palette_bank==3&&!f.parts[0].flipx&&!f.parts[0].flipy);
 /* Flipy swaps composited locations; each 16x16 tile remains flipY. */
 make(ram,0,140,0x0033,0x0040,22,208);
 assert(wf1989_assemble_sprite_ram(ram,sizeof(ram),0,&f)==WF1989_ASSEMBLY_OK);
 assert(f.parts[0].y==100&&f.parts[1].y==84&&f.parts[0].flipy);
 assert(wf1989_assemble_sprite_ram(ram,sizeof(ram),1,&f)==WF1989_ASSEMBLY_OK);
 assert(f.parts[0].x==208&&f.parts[0].y==140);
 assert(f.parts[1].y==156&&f.parts[0].flipx&&!f.parts[0].flipy);
 /* Check low screen coordinate bit 9 and 14-bit tile number packing. */
 make(ram,1,0x0000,0x000du,0x003f,0x00fe,0x00ff);
 assert(wf1989_assemble_sprite_ram(ram,sizeof(ram),0,&f)==WF1989_ASSEMBLY_OK);
 assert(f.enabled_records==2&&f.count==3);
 assert(f.parts[2].tile==0x3ffe&&f.parts[2].x==241&&f.parts[2].y==-16);
 /* Full 102-record capacity and 2 parts per record. */
 memset(ram,0,sizeof(ram));
 for(uint32_t i=0;i<102;i++)make(ram,i,200,0x0003u,0,24,200);
 assert(wf1989_assemble_sprite_ram(ram,sizeof(ram),0,&f)==WF1989_ASSEMBLY_OK);
 assert(f.count==204&&f.enabled_records==102);
 wf1989_sprite_frame keep=f;
 assert(wf1989_assemble_sprite_ram(ram,1000,0,&f)==WF1989_ASSEMBLY_ARGUMENT);
 assert(!memcmp(&f,&keep,sizeof(f)));
 assert(wf1989_assemble_sprite_ram(ram,1024,2,&f)==WF1989_ASSEMBLY_ARGUMENT);
 /* Palette index composition from actual MAME 4-plane decoder, never RGB guessed. */
 uint8_t *region=calloc(1,0x200000);assert(region);
 uint16_t out[64*64];
 memset(ram,0,sizeof(ram));
 make(ram,0,240,0x0041,0x0000,0,240); /* x=0, y=0, bank 4 */
 assert(wf1989_assemble_sprite_ram(ram,1024,0,&f)==0);
 assert(f.count==1&&f.parts[0].palette_bank==4);
 assert(wf1989_render_sprite_indices(region,0x200000,&f,64,64,out,4096)==0);
 for(size_t i=0;i<4096;i++)assert(out[i]==WF1989_SPR_TRANSPARENT);
 /* 0xff region gives pixel pen 15 in every tile, except zero transparent. */
 memset(region,255,0x200000);
 assert(wf1989_render_sprite_indices(region,0x200000,&f,64,64,out,4096)==0);
 assert(out[0]==207u); /* 128+64+15 */
 assert(out[15+15*64]==207u);
 assert(out[16]==WF1989_SPR_TRANSPARENT);
 keep=f;f.parts[0].tile=16384;
 out[0]=123u;
 assert(wf1989_render_sprite_indices(region,0x200000,&f,64,64,out,4096)==WF1989_ASSEMBLY_RANGE);
 assert(out[0]==123u); /* no partial changes on validation error */
 f=keep;
 assert(wf1989_render_sprite_indices(region,0x200000,&f,64,64,out,4096)==0);
 uint8_t pal[0x300]={0},rgba[64*64*4];
 /* xBGR444 word 0x0321 is R=0x1, G=0x2, B=0x3. */
 pal[207*2]=0x03;pal[207*2+1]=0x21;
 assert(wf1989_indices_to_rgba(out,64,64,pal,sizeof(pal),rgba,sizeof(rgba))==WF1989_ASSEMBLY_OK);
 assert(rgba[0]==17&&rgba[1]==34&&rgba[2]==51&&rgba[3]==255);
 assert(rgba[4*16+3]==0);
 out[0]=127u;rgba[0]=45;
 assert(wf1989_indices_to_rgba(out,64,64,pal,sizeof(pal),rgba,sizeof(rgba))==WF1989_ASSEMBLY_RANGE);
 assert(rgba[0]==45);
 free(region);
 puts("CP454 PASS: 102 native records, chain/flip, tile banks, BE decoding, alpha, fail-closed range");
}
