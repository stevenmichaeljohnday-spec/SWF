#include "wf1989_rom_tiles.h"
#include <string.h>
static const uint32_t x_offsets_bits[16]={3,2,1,0,16u*8+3,16u*8+2,16u*8+1,16u*8+0,
 32u*8+3,32u*8+2,32u*8+1,32u*8+0,48u*8+3,48u*8+2,48u*8+1,48u*8+0};
int wf1989_decode_tile(const uint8_t *rom,size_t n,uint32_t tile_id,uint8_t out[256]){
 if(!rom||!out||n!=WF1989_SPRITE_REGION_BYTES)return WF1989_TILE_ARGUMENT;
 if(tile_id>=WF1989_SPRITE_TILE_COUNT)return WF1989_TILE_RANGE;
 const uint32_t half=0x100000u*8u;
 const uint32_t planes[4]={half,half+4u,0u,4u};
 const uint32_t base=tile_id*64u*8u;
 uint8_t tmp[256];
 for(uint32_t y=0;y<16;y++)for(uint32_t x=0;x<16;x++){
  uint8_t pix=0;
  for(uint32_t p=0;p<4;p++){
   uint32_t bit=base+planes[p]+x_offsets_bits[x]+y*8u;
   /* MAME layout bit 0 refers to the MSB of the addressed byte. */
   pix|=(uint8_t)(((rom[bit/8u]>>(7u-(bit%8u)))&1u)<<p);
  }
  tmp[y*16u+x]=pix;
 }
 memcpy(out,tmp,sizeof(tmp));
 return WF1989_TILE_OK;
}
uint32_t wf1989_crc32(const uint8_t *p,size_t n){
 uint32_t crc=0xffffffffu;
 if(!p)return 0;
 for(size_t i=0;i<n;i++){
  crc^=p[i];for(int k=0;k<8;k++)crc=(crc>>1)^(0xedb88320u&-(crc&1u));
 }
 return ~crc;
}
