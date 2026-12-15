#include <assert.h>
#include <stdint.h>
#include <stdio.h>
enum { STOCK=12, CAP=76, CLASS0=39, FIRST_NEW=44, SPAN=0x6000,
       NEW_BASE=0xEC000, ROW_MATCH=0x100, ROW_AISLE=0x200,
       ROW_CONT=0x300, ROW_TITLE=0x400 };
static uint32_t tile_base(unsigned id) {
 assert(id>=STOCK && id<CAP);
 return id<FIRST_NEW ? 0x10000u+(id-STOCK)*SPAN
                      : NEW_BASE+(id-FIRST_NEW)*SPAN;
}
static uint32_t portrait(unsigned id){return tile_base(id)+SPAN-32u;}
static unsigned vrow(unsigned kind, unsigned id){
 assert(id>=STOCK && id<CAP);
 return kind+(id-STOCK);
}
static uint32_t record_decode(uint8_t lo,uint8_t mid,uint8_t hi){
 return (uint32_t)lo|((uint32_t)mid<<8)|((uint32_t)hi<<16);
}
int main(void) {
 assert(CAP-STOCK==64 && CLASS0==39);
 assert(tile_base(12)==0x10000u);
 assert(tile_base(43)+SPAN==0xD0000u);
 assert(tile_base(44)==0xEC000u);
 assert(tile_base(75)==0x1A6000u);
 assert(portrait(75)<0x1AC000u);
 for(unsigned id=STOCK;id<CAP;id++){
  assert(portrait(id)>=tile_base(id) && portrait(id)+32u==tile_base(id)+SPAN);
  for(unsigned j=id+1;j<CAP;j++){
   uint32_t x=tile_base(id),y=tile_base(j);
   assert(x+SPAN<=y || y+SPAN<=x);
  }
  for(unsigned j=id+1;j<CAP;j++)
   for(unsigned d=ROW_MATCH;d<=ROW_TITLE;d+=0x100)
    for(unsigned e=ROW_MATCH;e<=ROW_TITLE;e+=0x100)
     assert(vrow(d,id)!=vrow(e,j));
  assert(vrow(ROW_MATCH,id)>=0x100u && vrow(ROW_TITLE,id)<=0x43Fu);
 }
 uint32_t high=tile_base(75);
 assert((high>>16)>0xFu);
 assert(record_decode((uint8_t)high,(uint8_t)(high>>8),(uint8_t)(high>>16))==high);
 assert((high&0xFFFFFu)!=high);
 puts("CP409 address layout PASS: 64 virtual slots, 4 disjoint row domains, 21-bit art, preserved class IDs");
 return 0;
}
