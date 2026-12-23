#include "../src/swf508_geometry.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
int main(void) {
 uint8_t src[4*4*4]={0},dst[12*12*4];
 src[(1*4+1)*4]=89;src[(1*4+1)*4+3]=255;src[(1*4+2)*4]=42;src[(1*4+2)*4+3]=255;
 swf508_layout l={4,4,12,12,65536,65536,1,1,5,5};
 assert(swf508_transform_rgba(src,sizeof src,dst,sizeof dst,&l));
 assert(dst[(5*12+5)*4]==89&&dst[(5*12+5)*4+3]==255);
 l.scale_x_q16=131072;
 assert(swf508_transform_rgba(src,sizeof src,dst,sizeof dst,&l));
 assert(dst[(5*12+5)*4]==89&&dst[(5*12+7)*4]==42);
 l.scale_y_q16=32768;
 assert(swf508_transform_rgba(src,sizeof src,dst,sizeof dst,&l));
 l.scale_x_q16=0;assert(!swf508_transform_rgba(src,sizeof src,dst,sizeof dst,&l));
 l.scale_x_q16=65536;l.source_w=9999;assert(!swf508_transform_rgba(src,sizeof src,dst,sizeof dst,&l));
 l.source_w=4;l.canvas_pivot_x=99;assert(!swf508_transform_rgba(src,sizeof src,dst,sizeof dst,&l));
 l.canvas_pivot_x=5;assert(!swf508_transform_rgba(src,0,dst,sizeof dst,&l));
 assert(!swf508_transform_rgba(src,sizeof src,dst,0,&l));
 assert(!swf508_transform_rgba(src,sizeof src,src,sizeof src,&l));
 assert(!swf508_transform_rgba(NULL,sizeof src,dst,sizeof dst,&l));
 puts("SWF508_NATIVE_GEOMETRY_PASS");return 0;
}
