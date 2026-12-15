#include "wf1989_sprite_assembly.h"
#include "wf1989_rom_tiles.h"
#include <string.h>
static uint16_t read_be16(const uint8_t *p){return (uint16_t)(((uint16_t)p[0]<<8)|p[1]);}
int wf1989_assemble_sprite_ram(const uint8_t *bytes,size_t size,int screen_flipped,
 wf1989_sprite_frame *out){
 if(!bytes||!out||size!=WF1989_SPR_RAM_BYTES||(screen_flipped!=0&&screen_flipped!=1))
  return WF1989_ASSEMBLY_ARGUMENT;
 wf1989_sprite_frame tmp;memset(&tmp,0,sizeof(tmp));
 for(uint32_t i=0;i<WF1989_SPR_RECORD_COUNT;i++){
  const uint8_t *q=bytes+(size_t)i*WF1989_SPR_RECORD_BYTES;
  uint16_t w0=read_be16(q),w1=read_be16(q+2),w2=read_be16(q+4);
  uint16_t w3=read_be16(q+6),w4=read_be16(q+8);
  if(!(w1&1u)){tmp.disabled_records++;continue;}
  tmp.enabled_records++;
  int32_t y=((int32_t)(256-((w0&255u)|((w1&4u)<<6)))&511)-16;
  int32_t x=((int32_t)(256-((w4&255u)|((w1&8u)<<5)))&511)-16;
  uint32_t tile=(w3&255u)|((w2&63u)<<8);
  uint32_t bank=(w1>>4)&15u;
  uint32_t chain=1u+((w1>>1)&1u);
  uint32_t fx=(w2>>7)&1u,fy=(w2>>6)&1u;
  tile&=~(chain-1u);
  if(tile+chain>WF1989_SPR_TILE_COUNT)return WF1989_ASSEMBLY_RANGE;
  if(screen_flipped){fx^=1u;fy^=1u;x=240-x;y=240-y;}
  for(uint32_t c=0;c<chain;c++){
   wf1989_sprite_part p;
   p.tile=(uint16_t)(tile+c);p.x=x;
   p.y=screen_flipped?(!fy?y+16*(int32_t)c:y+16*((int32_t)chain-1-(int32_t)c)):
      (!fy?y-16*((int32_t)chain-1)+(int32_t)(16*c):y-16*(int32_t)c);
   p.flipx=(uint8_t)fx;p.flipy=(uint8_t)fy;
   p.palette_bank=(uint8_t)bank;p.record_index=(uint16_t)i;
   if(tmp.count>=WF1989_SPR_MAX_PARTS)return WF1989_ASSEMBLY_RANGE;
   tmp.parts[tmp.count++]=p;
  }
 }
 *out=tmp;return WF1989_ASSEMBLY_OK;
}
int wf1989_render_sprite_indices(const uint8_t *rom,size_t rom_len,
 const wf1989_sprite_frame *frame,uint32_t w,uint32_t h,
 uint16_t *out,size_t out_elements){
 if(!rom||!frame||!out||!w||!h||w>4096||h>4096||
   out_elements<(size_t)w*h ||rom_len!=WF1989_SPRITE_REGION_BYTES||
   frame->count>WF1989_SPR_MAX_PARTS)return WF1989_ASSEMBLY_ARGUMENT;
 for(uint32_t i=0;i<frame->count;i++){
  const wf1989_sprite_part *p=&frame->parts[i];
  if(p->tile>=WF1989_SPR_TILE_COUNT||p->palette_bank>15||p->flipx>1||p->flipy>1)
   return WF1989_ASSEMBLY_RANGE;
 }
 for(size_t i=0;i<(size_t)w*h;i++)out[i]=WF1989_SPR_TRANSPARENT;
 for(uint32_t i=0;i<frame->count;i++){
  const wf1989_sprite_part *p=&frame->parts[i];uint8_t pix[256];
  if(wf1989_decode_tile(rom,rom_len,p->tile,pix)!=WF1989_TILE_OK)
   return WF1989_ASSEMBLY_RANGE;
  for(uint32_t yy=0;yy<16;yy++)for(uint32_t xx=0;xx<16;xx++){
   int64_t dx=(int64_t)p->x+xx,dy=(int64_t)p->y+yy;
   if(dx<0||dy<0||dx>=w||dy>=h)continue;
   uint32_t sx=p->flipx?15-xx:xx,sy=p->flipy?15-yy:yy;
   uint8_t pen=pix[sy*16u+sx];
   if(pen)out[(size_t)dy*w+(size_t)dx]=(uint16_t)(128u+16u*p->palette_bank+pen);
  }
 }
 return WF1989_ASSEMBLY_OK;
}

int wf1989_indices_to_rgba(const uint16_t *indices,uint32_t w,uint32_t h,
 const uint8_t *pal,size_t pal_len,uint8_t *dst,size_t dst_len){
 if(!indices||!pal||!dst||!w||!h||w>4096||h>4096||
    pal_len!=WF1989_PALETTE_RAM_BYTES||dst_len<(size_t)w*h*4u)
  return WF1989_ASSEMBLY_ARGUMENT;
 for(size_t i=0;i<(size_t)w*h;i++){
  uint16_t color=indices[i];
  if(color!=WF1989_SPR_TRANSPARENT && (color<128||color>383))
   return WF1989_ASSEMBLY_RANGE;
 }
 for(size_t i=0;i<(size_t)w*h;i++){
  uint16_t index=indices[i];uint8_t *rgba=dst+4u*i;
  if(index==WF1989_SPR_TRANSPARENT){memset(rgba,0,4);continue;}
  uint16_t word=read_be16(pal+2u*index);
  rgba[0]=(uint8_t)((word&15u)*17u);
  rgba[1]=(uint8_t)(((word>>4)&15u)*17u);
  rgba[2]=(uint8_t)(((word>>8)&15u)*17u);
  rgba[3]=255;
 }
 return WF1989_ASSEMBLY_OK;
}
