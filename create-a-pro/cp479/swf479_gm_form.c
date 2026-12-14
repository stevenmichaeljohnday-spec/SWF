#include "swf479_gm_form.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define MAX_FORM_CHUNKS 4096u
#define MAX_FORM_BYTES (1024u * 1024u * 1024u)
static uint32_t rd32(const uint8_t *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static int valid_tag(const uint8_t *p){for(int i=0;i<4;i++)if(!((p[i]>='A'&&p[i]<='Z')||(p[i]>='0'&&p[i]<='9')))return 0;return 1;}
static uint64_t tagbit(const char *tag){
 const char *names[]={"SPRT","TPAG","TXTR","OBJT","CODE","STRG","GEN8","ROOM"};
 for(unsigned i=0;i<sizeof(names)/sizeof(names[0]);i++)if(!memcmp(tag,names[i],4))return UINT64_C(1)<<i;
 return 0;
}
void swf479_free(swf479_directory *d){if(!d)return;free(d->chunks);*d=(swf479_directory){0};}
int swf479_parse_form(const uint8_t *data,size_t length,swf479_directory *out){
 if(!data||!out||length<8||length>MAX_FORM_BYTES||memcmp(data,"FORM",4))return SWF479_INVALID;
 uint32_t size=rd32(data+4);
 if((uint64_t)size+8u!=length)return SWF479_SIZE;
 swf479_directory tmp={0};tmp.size=size;
 size_t offset=8;uint32_t capacity=0;
 while(offset<length){
  if(length-offset<8||!valid_tag(data+offset)){swf479_free(&tmp);return SWF479_INVALID;}
  uint32_t n=rd32(data+offset+4);
  size_t payload=offset+8;
  if(n>length-payload){swf479_free(&tmp);return SWF479_SIZE;}
  if(tmp.count>=MAX_FORM_CHUNKS){swf479_free(&tmp);return SWF479_SIZE;}
  for(uint32_t j=0;j<tmp.count;j++)if(!memcmp(tmp.chunks[j].tag,data+offset,4)){
   swf479_free(&tmp);return SWF479_DUPLICATE;
  }
  if(tmp.count==capacity){
   uint32_t next=capacity?capacity*2u:16u;
   swf479_chunk *grown=realloc(tmp.chunks,(size_t)next*sizeof(*grown));
   if(!grown){swf479_free(&tmp);return SWF479_MEMORY;}
   tmp.chunks=grown;capacity=next;
  }
  swf479_chunk *c=&tmp.chunks[tmp.count++];
  memcpy(c->tag,data+offset,4);c->tag[4]='\0';c->offset=payload;c->length=n;
  tmp.present_mask|=tagbit(c->tag);
  offset=payload+(size_t)n;
 }
 if(offset!=length){swf479_free(&tmp);return SWF479_SIZE;}
 *out=tmp;return SWF479_OK;
}
int swf479_find_chunk(const swf479_directory *d,const char tag[4],const swf479_chunk **out){
 if(!d||!tag||!out)return SWF479_INVALID;
 for(uint32_t i=0;i<d->count;i++)if(!memcmp(d->chunks[i].tag,tag,4)){*out=&d->chunks[i];return SWF479_OK;}
 return SWF479_INVALID;
}
int swf479_has_sprite_directory(const swf479_directory *d){
 if(!d)return 0;
 uint64_t required=(UINT64_C(1)<<SWF479_SPRT)|(UINT64_C(1)<<SWF479_TPAG)|(UINT64_C(1)<<SWF479_TXTR);
 return (d->present_mask&required)==required;
}
