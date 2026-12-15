/* SWF505: reusable native donor sprite-frame reader; names are not gameplay semantics.
 * Format: 36 byte header, 20 byte clip records, 4 byte frame refs,
 * 52 byte compressed-frame index, zlib-deflated RGBA8888 (140x140).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <zlib.h>
#include "swf505_bank.h"
#define CANVAS_SIZE 78400U
#define HEADER_SIZE 36U
#define CLIP_SIZE 20U
#define FRAME_ENTRY_SIZE 52U
#define MAX_CLIPS 100000U
#define MAX_REFS 2000000U
#define MAX_IMAGES 2000000U
#define MAX_FILE_BYTES UINT64_C(2000000000)
static const unsigned char magic[8]={'S','W','F','5','0','5','B','1'};
typedef struct {uint64_t offset;uint32_t comp_len,crc,raw_len;unsigned char sha[32];} Frame;
typedef struct {uint32_t candidate,role,sprite,first,count;} Clip;
typedef struct {unsigned char *buf;size_t length;uint32_t clip_count,ref_count,image_count;Clip *clips;uint32_t *refs;Frame *images;} Bank;
static uint32_t get32(const unsigned char *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static uint64_t get64(const unsigned char *p){return (uint64_t)get32(p)|((uint64_t)get32(p+4)<<32);}
static void bank_free(Bank *b){free(b->images);free(b->refs);free(b->clips);free(b->buf);memset(b,0,sizeof(*b));}
static int range_check(uint64_t off,uint64_t count,uint64_t size){return off<=size && count<=size-off;}
static int bank_load(const char *path,Bank *b){
 FILE *f=fopen(path,"rb");uint64_t size,offset;unsigned char *h;size_t got;
 if(!f)return 0;
 if(fseek(f,0,SEEK_END)!=0){fclose(f);return 0;}
 long ln=ftell(f);if(ln<0 || (uint64_t)ln<HEADER_SIZE || (uint64_t)ln>MAX_FILE_BYTES){fclose(f);return 0;}
 size=(uint64_t)ln;if(fseek(f,0,SEEK_SET)!=0){fclose(f);return 0;}
 b->length=(size_t)size;b->buf=malloc(b->length);if(!b->buf){fclose(f);return 0;}
 got=fread(b->buf,1,b->length,f);fclose(f);if(got!=b->length)return 0;
 h=b->buf;
 if(memcmp(h,magic,8)!=0 || get32(h+8)!=1U || get32(h+12)!=140U || get32(h+16)!=140U || get32(h+32)!=0U)return 0;
 b->clip_count=get32(h+20);b->ref_count=get32(h+24);b->image_count=get32(h+28);
 if(b->clip_count==0U || b->clip_count>MAX_CLIPS || b->ref_count==0U || b->ref_count>MAX_REFS || b->image_count==0U || b->image_count>MAX_IMAGES)return 0;
 uint64_t tables=(uint64_t)b->clip_count*CLIP_SIZE+(uint64_t)b->ref_count*4U+(uint64_t)b->image_count*FRAME_ENTRY_SIZE;
 if(!range_check(HEADER_SIZE,tables,size))return 0;
 b->clips=calloc(b->clip_count,sizeof(Clip));b->refs=calloc(b->ref_count,sizeof(uint32_t));b->images=calloc(b->image_count,sizeof(Frame));
 if(!b->clips || !b->refs || !b->images)return 0;
 offset=HEADER_SIZE;
 for(uint32_t i=0;i<b->clip_count;i++){
  const unsigned char *p=b->buf+(size_t)offset;Clip *c=&b->clips[i];c->candidate=get32(p);c->role=get32(p+4);c->sprite=get32(p+8);c->first=get32(p+12);c->count=get32(p+16);
  if(c->role>1U || c->count==0U || !range_check(c->first,c->count,b->ref_count))return 0;
  offset+=CLIP_SIZE;
 }
 for(uint32_t i=0;i<b->ref_count;i++){b->refs[i]=get32(b->buf+(size_t)offset);if(b->refs[i]>=b->image_count)return 0;offset+=4U;}
 uint64_t expected=HEADER_SIZE+tables;
 for(uint32_t i=0;i<b->image_count;i++){
  const unsigned char *p=b->buf+(size_t)offset;Frame *e=&b->images[i];e->offset=get64(p);e->comp_len=get32(p+8);e->crc=get32(p+12);e->raw_len=get32(p+16);memcpy(e->sha,p+20,32);
  if(e->raw_len!=CANVAS_SIZE || e->comp_len==0U || (uint64_t)e->offset!=expected || !range_check(expected,e->comp_len,size))return 0;
  expected+=e->comp_len;offset+=FRAME_ENTRY_SIZE;
 }
 if(expected!=size)return 0;
 /* Exporter emits clips in candidate-index order, two roles per candidate. */
 if(b->clip_count%2U!=0U)return 0;
 uint32_t next=0U;
 for(uint32_t i=0;i<b->clip_count;i++){
  Clip *c=&b->clips[i];if(c->candidate!=i/2U || c->role!=i%2U || c->first!=next)return 0;
  next+=c->count;
 }
 return next==b->ref_count;
}
static int unpack_frame(const Bank *b,uint32_t image,unsigned char *out){
 if(image>=b->image_count)return 0;
 const Frame *e=&b->images[image];uLongf actual=(uLongf)CANVAS_SIZE;
 if(uncompress(out,&actual,b->buf+(size_t)e->offset,(uLong)e->comp_len)!=Z_OK || actual!=CANVAS_SIZE)return 0;
 return (uint32_t)crc32(0,out,CANVAS_SIZE)==e->crc;
}
struct swf505_bank {Bank internal;};
swf505_bank *swf505_asset_open(const char *path){
 if(!path)return NULL;
 swf505_bank *b=calloc(1,sizeof(*b));if(!b)return NULL;
 if(!bank_load(path,&b->internal)){bank_free(&b->internal);free(b);return NULL;}
 return b;
}
int swf505_asset_query(const swf505_bank *b,uint32_t candidate,uint32_t role,uint32_t *sprite_id,uint32_t *frame_count){
 if(!b || !sprite_id || !frame_count || role>1U || candidate>=b->internal.clip_count/2U)return 0;
 const Clip *c=&b->internal.clips[candidate*2U+role];
 *sprite_id=c->sprite;*frame_count=c->count;return 1;
}
int swf505_asset_frame(const swf505_bank *b,uint32_t candidate,uint32_t role,uint32_t ordinal,unsigned char *rgba,uint32_t rgba_capacity){
 if(!b || !rgba || rgba_capacity<CANVAS_SIZE || role>1U || candidate>=b->internal.clip_count/2U)return 0;
 const Clip *c=&b->internal.clips[candidate*2U+role];
 if(ordinal>=c->count)return 0;
 return unpack_frame(&b->internal,b->internal.refs[c->first+ordinal],rgba);
}
void swf505_asset_close(swf505_bank *b){if(b){bank_free(&b->internal);free(b);}}
#ifndef SWF505_NO_MAIN
static int write_rgba(const char *out,const unsigned char *rgba){
 FILE *f=fopen(out,"wb");if(!f)return 0;
 const int ok=fwrite(rgba,1,CANVAS_SIZE,f)==CANVAS_SIZE;
 if(fclose(f)!=0)return 0;
 return ok;
}
static int uint_arg(const char *s,uint32_t *v){
 char *end=NULL;errno=0;unsigned long x=strtoul(s,&end,10);
 if(errno || !s[0] || !end || *end || x>UINT32_MAX)return 0;
 *v=(uint32_t)x;return 1;
}
int main(int argc,char **argv){
 if(argc!=3 && argc!=7){fprintf(stderr,"Usage: %s bank.swf505 --verify | bank.swf505 --extract CANDIDATE ROLE(0|1) ORDINAL output.rgba\n",argv[0]);return 2;}
 Bank b={0};if(!bank_load(argv[1],&b)){fprintf(stderr,"SWF505_INVALID_BANK\n");bank_free(&b);return 3;}
 unsigned char *rgba=malloc(CANVAS_SIZE);if(!rgba){bank_free(&b);return 4;}
 int ok=0;
 if(argc==3 && strcmp(argv[2],"--verify")==0){
  ok=1;
  for(uint32_t i=0;i<b.image_count;i++)if(!unpack_frame(&b,i,rgba)){ok=0;break;}
  if(ok)printf("SWF505_NATIVE_BANK_PASS clips=%u refs=%u unique_rgba=%u\n",b.clip_count,b.ref_count,b.image_count);
 }else if(argc==7 && strcmp(argv[2],"--extract")==0){
  uint32_t cand=0U,role=0U,ord=0U;
  if(uint_arg(argv[3],&cand) && uint_arg(argv[4],&role) && uint_arg(argv[5],&ord) && role<=1U && cand<b.clip_count/2U){
   Clip *c=&b.clips[cand*2U+role];
   if(ord<c->count && unpack_frame(&b,b.refs[c->first+ord],rgba)){
    ok=write_rgba(argv[6],rgba);
    if(ok)printf("SWF505_NATIVE_FRAME_PASS candidate=%u role=%u ordinal=%u sprite=%u\n",cand,role,ord,c->sprite);
   }
  }
 }
 if(!ok)fprintf(stderr,"SWF505_REQUEST_FAILED\n");free(rgba);bank_free(&b);return ok?0:5;
}

#endif /* SWF505_NO_MAIN */
