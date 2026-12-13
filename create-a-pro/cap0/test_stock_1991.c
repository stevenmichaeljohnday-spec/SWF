#include "cap0.h"
#include "stock_1991_hex.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static int nibble(char c) {
 if(c>='0'&&c<='9')return c-'0';
 if(c>='a'&&c<='f')return c-'a'+10;
 return -1;
}
static uint32_t crc32_step(uint32_t crc,uint8_t octet){
 crc^=octet;
 for(unsigned i=0;i<8;i++)crc=(crc>>1)^((crc&1u)?UINT32_C(0xedb88320):0u);
 return crc;
}
int main(void){
 uint8_t moves[12][64];
 uint32_t crc=UINT32_MAX;
 for(size_t slot=0;slot<12;slot++){
  const char *hex=cap0_stock_1991_hex[slot];
  assert(strlen(hex)==128);
  for(size_t i=0;i<64;i++){
   int hi=nibble(hex[2*i]),lo=nibble(hex[2*i+1]);
   assert(hi>=0&&lo>=0);
   moves[slot][i]=(uint8_t)((hi<<4)|lo);
   crc=crc32_step(crc,moves[slot][i]);
  }
 }
 crc^=UINT32_MAX;
 assert(crc==UINT32_C(0xd77c3811));
 cap0_wrestler profiles[24],*created=NULL;
 cap0_registry r;
 assert(cap0_registry_init(&r,profiles,24)==CAP0_SUCCESS);
 for(uint16_t i=0;i<12;i++){
  char name[32];(void)snprintf(name,sizeof(name),"Original Slot %u",(unsigned)i);
  assert(cap0_import_stock(&r,i,name,moves[i],&created)==CAP0_SUCCESS);
  assert(created->id==i && created->original_slot==i);
  assert(memcmp(created->combat.input_to_move,moves[i],64)==0);
  assert(cap0_validate(created,false)==CAP0_SUCCESS);
 }
 for(uint16_t i=0;i<12;i++){
  char name[32];(void)snprintf(name,sizeof(name),"Alternative %u",(unsigned)i);
  assert(cap0_duplicate_as(&r,i,100+i,name,&created)==CAP0_SUCCESS);
  assert(created->parent_id==i && created->original_slot==UINT16_MAX);
  created->combat.input_to_move[4]=99;
  assert(memcmp(cap0_find(&r,i)->combat.input_to_move,moves[i],64)==0);
  assert(cap0_validate(created,true)==CAP0_ERR_NOT_READY);
 }
 assert(r.count==24);
 puts("CP386: 12 stock + 12 independent duplicates, original CRC32 and 768 bytes PASS");
 return 0;
}
