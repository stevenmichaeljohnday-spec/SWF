/* CP477. Independent BZip2 + GameMaker FIOQ decoder.
 * Protect CP125 / CP380 / Royal Rumble. Never alter original pixels. */
#include "swf477_yytex.h"
#include <bzlib.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define MAX_PIXELS (4096u*4096u)
#define MAX_QOIF (128u*1024u*1024u)
static uint16_t u16le(const uint8_t*p){return (uint16_t)((unsigned)p[0]|((unsigned)p[1]<<8));}
static uint32_t u32le(const uint8_t*p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static int signbits(unsigned x,unsigned n){unsigned m=1u<<(n-1);return (int)((x^m)-m);}
uint64_t swf477_fnv64(const uint8_t *b,size_t n){
 uint64_t h=UINT64_C(14695981039346656037);
 if(!b&&n)return 0;
 for(size_t i=0;i<n;i++){h^=b[i];h*=UINT64_C(1099511628211);}return h;
}
void swf477_image_free(swf477_image *img){if(!img)return;free(img->rgba);*img=(swf477_image){0};}
static int decode_fioq(const uint8_t *data,size_t len,swf477_image *out){
 if(len<12||memcmp(data,"fioq",4))return -1;
 const uint32_t w=u16le(data+4),h=u16le(data+6),payload=u32le(data+8);
 if(!w||!h||(uint64_t)w*h>MAX_PIXELS||payload!=len-12)return -1;
 const size_t total=(size_t)w*h,size=total*4;
 uint8_t *dst=malloc(size);if(!dst)return -1;
 uint8_t idx[64][4]={{0}};uint8_t col[4]={0,0,0,255};size_t pos=12,pixels=0;
 while(pixels<total){
  if(pos>=len)goto failed;
  unsigned op=data[pos++];size_t count=1;int update=0;
  if(op<0x40){memcpy(col,idx[op],4);}
  else if(op<0x60){count=(op&0x3fu)+1u;}
  else if(op<0x80){if(pos>=len)goto failed;count=((op&0x1fu)<<8)+data[pos++]+33u;}
  else if(op<0xc0){
   col[0]=(uint8_t)((int)col[0]+signbits((op>>4)&3u,2));
   col[1]=(uint8_t)((int)col[1]+signbits((op>>2)&3u,2));
   col[2]=(uint8_t)((int)col[2]+signbits(op&3u,2));update=1;
  }
  else if(op<0xe0){
   if(pos>=len)goto failed;unsigned more=data[pos++];
   col[0]=(uint8_t)((int)col[0]+((int)(op&15u)-(op>=0xd0?16:0)));
   col[1]=(uint8_t)((int)col[1]+signbits(more>>4,4));
   col[2]=(uint8_t)((int)col[2]+signbits(more&15u,4));update=1;
  }
  else if(op<0xf0){
   if(len-pos<2)goto failed;unsigned bits=((op&15u)<<16)|((unsigned)data[pos]<<8)|data[pos+1];pos+=2;
   for(unsigned c=0;c<4;c++)col[c]=(uint8_t)((int)col[c]+signbits((bits>>(15-5*c))&31u,5));
   update=1;
  }
  else{
   unsigned flags=op&15u;
   for(unsigned c=0;c<4;c++)if(flags&(8u>>c)){if(pos>=len)goto failed;col[c]=data[pos++];}
   update=1;
  }
  if(update)memcpy(idx[(col[0]^col[1]^col[2]^col[3])&63u],col,4);
  if(count>total-pixels)goto failed;
  for(size_t j=0;j<count;j++)memcpy(dst+(pixels+j)*4,col,4);
  pixels+=count;
 }
 if(pos!=len)goto failed;
 *out=(swf477_image){w,h,size,dst};return 0;
failed:free(dst);return -1;
}
int swf477_decode_yytex(const uint8_t *input,size_t length,swf477_image *out){
 if(!input||!out||length<16||length>UINT_MAX||memcmp(input,"2zoq",4))return -1;
 uint32_t w=u16le(input+4),h=u16le(input+6),raw_len=u32le(input+8);
 if(!w||!h||(uint64_t)w*h>MAX_PIXELS||raw_len<12||raw_len>MAX_QOIF)return -1;
 uint8_t *unpacked=malloc(raw_len);if(!unpacked)return -1;
 unsigned int dest=(unsigned int)raw_len;
 int result=BZ2_bzBuffToBuffDecompress((char*)unpacked,&dest,(char*)(input+12),(unsigned int)(length-12),0,0);
 if(result!=BZ_OK||dest!=raw_len){free(unpacked);return -1;}
 swf477_image tmp={0};result=decode_fioq(unpacked,dest,&tmp);free(unpacked);
 if(result||tmp.width!=w||tmp.height!=h){swf477_image_free(&tmp);return -1;}
 *out=tmp;return 0;
}
int swf477_extract_rect(const swf477_image *src,uint32_t x,uint32_t y,uint32_t w,uint32_t h,swf477_image *out){
 if(!src||!src->rgba||!out||!w||!h||!src->width||!src->height||
 w>src->width||h>src->height||x>src->width-w||y>src->height-h||
 (uint64_t)src->width*src->height>SIZE_MAX/4||src->length<(size_t)src->width*src->height*4||
 (uint64_t)w*h>MAX_PIXELS)return -1;
 uint8_t *dst=malloc((size_t)w*h*4);if(!dst)return -1;
 for(uint32_t row=0;row<h;row++)memcpy(dst+(size_t)row*w*4,
 src->rgba+(((size_t)y+row)*src->width+x)*4,(size_t)w*4);
 *out=(swf477_image){w,h,(size_t)w*h*4,dst};return 0;
}
