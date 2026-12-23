#include "swf479_gm_form.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
static void put32(uint8_t *b,uint32_t v){b[0]=(uint8_t)v;b[1]=(uint8_t)(v>>8);b[2]=(uint8_t)(v>>16);b[3]=(uint8_t)(v>>24);}
int main(void){
 uint8_t buf[256]={0};memcpy(buf,"FORM",4);size_t pos=8;
 const char *tags[]={"GEN8","SPRT","TPAG","TXTR","OBJT","CODE","STRG","ROOM"};
 for(int i=0;i<8;i++){
  memcpy(buf+pos,tags[i],4);put32(buf+pos+4,4);put32(buf+pos+8,(uint32_t)i);pos+=12;
 }
 put32(buf+4,(uint32_t)(pos-8));swf479_directory d={0};
 assert(swf479_parse_form(buf,pos,&d)==SWF479_OK);
 assert(d.count==8&&swf479_has_sprite_directory(&d));
 const swf479_chunk *c=0;assert(swf479_find_chunk(&d,"SPRT",&c)==0&&c->length==4);
 swf479_free(&d);
 assert(swf479_parse_form(buf,pos-1,&d)==SWF479_SIZE);
 assert(swf479_parse_form(buf,7,&d)==SWF479_INVALID);
 uint8_t orig=buf[8];buf[8]='!';assert(swf479_parse_form(buf,pos,&d)==SWF479_INVALID);buf[8]=orig;
 memcpy(buf+20,"GEN8",4);assert(swf479_parse_form(buf,pos,&d)==SWF479_DUPLICATE);
 memcpy(buf+20,"SPRT",4);
 put32(buf+24,0xffffffffu);assert(swf479_parse_form(buf,pos,&d)==SWF479_SIZE);
 put32(buf+24,4);
 assert(swf479_parse_form(buf,pos,&d)==SWF479_OK);swf479_free(&d);
 d.count=123;assert(swf479_parse_form(buf,pos-1,&d)==SWF479_SIZE&&d.count==123);
 puts("CP479 FORM audit 8 chunks, truncation, duplicate, invalid tag, bounds, atomicity PASS");
 return 0;
}
