#include "wf1989_rom_tiles.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
 uint8_t *rom=calloc(1,WF1989_SPRITE_REGION_BYTES);
 assert(rom);
 uint8_t pix[256];memset(pix,255,sizeof(pix));
 assert(wf1989_decode_tile(rom,WF1989_SPRITE_REGION_BYTES,0,pix)==0);
 for(int i=0;i<256;i++)assert(pix[i]==0);
 /* All first plane bits set => nibble = 1 throughout tile */
 for(int row=0;row<16;row++)for(int q=0;q<4;q++){
  uint32_t bit=0x100000u*8u+q*16u*8u+row*8u+3u;
  rom[bit/8u]|=(uint8_t)(1u<<(7u-bit%8u));
 }
 assert(!wf1989_decode_tile(rom,WF1989_SPRITE_REGION_BYTES,0,pix));
 for(int row=0;row<16;row++)for(int x=0;x<16;x++)assert(pix[row*16+x]==(x%4==0));
 assert(wf1989_decode_tile(rom,0,0,pix)==WF1989_TILE_ARGUMENT);
 assert(wf1989_decode_tile(rom,WF1989_SPRITE_REGION_BYTES,WF1989_SPRITE_TILE_COUNT,pix)==WF1989_TILE_RANGE);
 assert(wf1989_crc32((const uint8_t*)"123456789",9)==0xcbf43926u);
 free(rom);puts("CP453 MAME layout tile and CRC tests PASS");
 return 0;
}
