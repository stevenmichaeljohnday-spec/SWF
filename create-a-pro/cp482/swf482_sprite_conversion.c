#include "swf482_sprite_conversion.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define SWF482_MAX_PIXELS (4096u*4096u)
static int image_valid(const swf477_image *im) {
 return im && im->rgba && im->width && im->height &&
        (uint64_t)im->width*im->height<=SWF482_MAX_PIXELS &&
        im->length>=(size_t)im->width*im->height*4u;
}
int swf482_reconstruct_source(const swf481_page *p,const swf477_image *im,swf477_image *out){
 if(!p || !out || !image_valid(im) ||
    !p->w || !p->h || !p->canvas_w || !p->canvas_h ||
    p->w!=p->trim_w || p->h!=p->trim_h ||
    (uint64_t)p->canvas_w*p->canvas_h>SWF482_MAX_PIXELS ||
    p->w>im->width || p->h>im->height ||
    (uint32_t)p->x+p->w>im->width || (uint32_t)p->y+p->h>im->height ||
    (uint32_t)p->offset_x+p->w>p->canvas_w ||
    (uint32_t)p->offset_y+p->h>p->canvas_h) return -1;
 size_t length=(size_t)p->canvas_w*p->canvas_h*4;
 uint8_t *rgba=calloc(length,1);if(!rgba)return -1;
 for(uint32_t y=0;y<p->h;y++){
  size_t si=((size_t)(p->y+y)*im->width+p->x)*4;
  size_t di=((size_t)(p->offset_y+y)*p->canvas_w+p->offset_x)*4;
  memcpy(rgba+di,im->rgba+si,(size_t)p->w*4);
 }
 *out=(swf477_image){p->canvas_w,p->canvas_h,length,rgba};return 0;
}
int swf482_measure_pose(const swf477_image *im,swf482_pose_box *out){
 if(!image_valid(im)||!out)return -1;
 uint32_t minx=im->width,miny=im->height,maxx=0,maxy=0,count=0;
 for(uint32_t y=0;y<im->height;y++)for(uint32_t x=0;x<im->width;x++){
  if(!im->rgba[((size_t)y*im->width+x)*4+3])continue;
  if(x<minx)minx=x;if(y<miny)miny=y;
  if(x>maxx)maxx=x;if(y>maxy)maxy=y;
  count++;
 }
 *out=(swf482_pose_box){0};
 if(count)*out=(swf482_pose_box){minx,miny,maxx-minx+1,maxy-miny+1,count};
 return 0;
}
int swf482_preview_nearest(const swf477_image *im,uint32_t w,uint32_t h,swf477_image *out){
 if(!image_valid(im)||!out||!w||!h||(uint64_t)w*h>SWF482_MAX_PIXELS)return -1;
 size_t len=(size_t)w*h*4;uint8_t*dst=malloc(len);if(!dst)return -1;
 for(uint32_t y=0;y<h;y++){
  uint32_t sy=(uint32_t)((uint64_t)y*im->height/h);
  for(uint32_t x=0;x<w;x++){
   uint32_t sx=(uint32_t)((uint64_t)x*im->width/w);
   memcpy(dst+((size_t)y*w+x)*4,im->rgba+((size_t)sy*im->width+sx)*4,4);
  }
 }
 *out=(swf477_image){w,h,len,dst};return 0;
}
