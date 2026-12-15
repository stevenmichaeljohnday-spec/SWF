#include "../src/swf507_geometry.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
int main(void){
 uint8_t a[140*140*4]={0},b[192*192*4];
 swf507_layout p={140,140,192,192,65536,60,124,96,160};
 const size_t i=(124*140+60)*4;
 a[i]=43;a[i+1]=99;a[i+2]=198;a[i+3]=255;
 assert(swf507_transform_rgba(a,sizeof a,b,sizeof b,&p));
 size_t j=(160*192+96)*4;assert(memcmp(a+i,b+j,4)==0);
 assert(b[(159*192+96)*4+3]==0);
 assert(!swf507_transform_rgba(a,7,b,sizeof b,&p));
 assert(!swf507_transform_rgba(a,sizeof a,b,7,&p));
 p.scale_q16=0;assert(!swf507_transform_rgba(a,sizeof a,b,sizeof b,&p));
 p.scale_q16=65536;p.canvas_w=99999;assert(!swf507_transform_rgba(a,sizeof a,b,sizeof b,&p));
 p.canvas_w=192;
 p.scale_q16=70000;assert(swf507_transform_rgba(a,sizeof a,b,sizeof b,&p));
 assert(b[j+3]==255);puts("SWF507_CLANG_NATIVE_GEOMETRY_PASS");return 0;
}
