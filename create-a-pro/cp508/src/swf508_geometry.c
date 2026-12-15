#include "swf508_geometry.h"
#include <stdint.h>
#include <string.h>
#include <limits.h>
static int32_t nearest_div(int64_t n,int64_t d) {
 if(n>=0)return (int32_t)((n+d/2)/d);
 return (int32_t)(-((-n+d/2)/d));
}
int swf508_transform_rgba(const uint8_t *src,size_t sb,uint8_t *dst,size_t db,const swf508_layout *l) {
 if(!src||!dst||!l||src==dst)return 0;
 if(!l->source_w||!l->source_h||!l->canvas_w||!l->canvas_h||l->source_w>1024||l->source_h>1024||l->canvas_w>2048||l->canvas_h>2048)return 0;
 if(l->scale_x_q16<16384||l->scale_x_q16>262144||l->scale_y_q16<16384||l->scale_y_q16>262144)return 0;
 if(l->source_pivot_x<0||l->source_pivot_x>(int32_t)l->source_w||l->source_pivot_y<0||l->source_pivot_y>(int32_t)l->source_h)return 0;
 if(l->canvas_pivot_x<0||l->canvas_pivot_x>(int32_t)l->canvas_w||l->canvas_pivot_y<0||l->canvas_pivot_y>(int32_t)l->canvas_h)return 0;
 size_t n=(size_t)l->source_w*l->source_h*4,m=(size_t)l->canvas_w*l->canvas_h*4;
 if(sb<n||db<m)return 0;
 memset(dst,0,m);
 for(uint32_t y=0;y<l->canvas_h;y++) {
  int64_t dy=((int64_t)y-l->canvas_pivot_y)*65536;
  int32_t sy=l->source_pivot_y+nearest_div(dy,l->scale_y_q16);
  if(sy<0||(uint32_t)sy>=l->source_h)continue;
  for(uint32_t x=0;x<l->canvas_w;x++) {
   int64_t dx=((int64_t)x-l->canvas_pivot_x)*65536;
   int32_t sx=l->source_pivot_x+nearest_div(dx,l->scale_x_q16);
   if(sx<0||(uint32_t)sx>=l->source_w)continue;
   memcpy(dst+((size_t)y*l->canvas_w+x)*4,src+((size_t)sy*l->source_w+sx)*4,4);
  }
 }
 return 1;
}
