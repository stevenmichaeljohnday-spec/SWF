#include "swf477_yytex.h"
#include <bzlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
static void u16(uint8_t *x,unsigned v){x[0]=(uint8_t)v;x[1]=(uint8_t)(v>>8);}
static void u32(uint8_t *x,unsigned v){x[0]=(uint8_t)v;x[1]=(uint8_t)(v>>8);x[2]=(uint8_t)(v>>16);x[3]=(uint8_t)(v>>24);}
static uint8_t *wrap(unsigned w,unsigned h,const uint8_t *ops,unsigned osize,unsigned *sz){
 unsigned innerlen=12+osize,compressed=innerlen+600u;
 uint8_t *inner=malloc(innerlen),*outer=malloc(compressed+12u);assert(inner&&outer);
 memcpy(inner,"fioq",4);u16(inner+4,w);u16(inner+6,h);u32(inner+8,osize);memcpy(inner+12,ops,osize);
 assert(BZ2_bzBuffToBuffCompress((char*)outer+12,&compressed,(char*)inner,innerlen,9,0,30)==BZ_OK);
 memcpy(outer,"2zoq",4);u16(outer+4,w);u16(outer+6,h);u32(outer+8,innerlen);
 free(inner);*sz=compressed+12;return outer;
}
int main(void){
 const uint8_t opaque[]={0xff,10,20,30,255,0x5e,0x5f};unsigned n;
 uint8_t *b=wrap(1,64,opaque,sizeof opaque,&n);swf477_image img={0};
 assert(!swf477_decode_yytex(b,n,&img));assert(img.width==1&&img.height==64);
 for(unsigned i=0;i<64;i++){assert(img.rgba[i*4]==10&&img.rgba[i*4+1]==20&&img.rgba[i*4+2]==30&&img.rgba[i*4+3]==255);}
 swf477_image crop={0};assert(!swf477_extract_rect(&img,0,8,1,30,&crop));assert(crop.length==120);
 assert(!memcmp(crop.rgba,img.rgba+8*4,120));swf477_image_free(&crop);
 assert(swf477_extract_rect(&img,0,64,1,1,&crop)<0);
 assert(swf477_extract_rect(&img,0,0,2,1,&crop)<0);
 assert(swf477_extract_rect(&img,UINT32_MAX,0,1,1,&crop)<0);
 swf477_image_free(&img);
 uint8_t old=b[0];b[0]=0;img.width=777;
 assert(swf477_decode_yytex(b,n,&img)<0&&img.width==777);b[0]=old;
 assert(swf477_decode_yytex(b,n-1,&img)<0&&img.width==777);
 b[8]=0xff;b[9]=0xff;b[10]=0xff;b[11]=0xff;
 assert(swf477_decode_yytex(b,n,&img)<0);free(b);
 const uint8_t longrun[]={0xf8,42,0x60,66};b=wrap(1,100,longrun,sizeof longrun,&n);
 assert(!swf477_decode_yytex(b,n,&img));assert(img.length==400);swf477_image_free(&img);free(b);
 const uint8_t overflow[]={0xf8,42,0x5f};b=wrap(1,2,overflow,sizeof overflow,&n);
 assert(swf477_decode_yytex(b,n,&img)<0);free(b);
 const uint8_t trailing[]={0xf8,42,0};b=wrap(1,1,trailing,sizeof trailing,&n);
 assert(swf477_decode_yytex(b,n,&img)<0);free(b);
 puts("CP477 native synthetic YYTEX and bounded atlas tests PASS");return 0;
}
