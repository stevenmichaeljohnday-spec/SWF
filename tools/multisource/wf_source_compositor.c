#include "wf_source_compositor.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define CACHE_SIZE 12u
#define MAX_PNG_SIDE 2048u
#define MAX_ROOT 768u
typedef struct {
 char pathname[1024];
 uint8_t *rgba;
 unsigned width,height;
} cache_slot;
static cache_slot cache[CACHE_SIZE];
static unsigned next_slot;

void wf_sc_cache_reset(void) {
 for(unsigned i=0;i<CACHE_SIZE;i++) {
  free(cache[i].rgba);
  memset(&cache[i],0,sizeof cache[i]);
 }
 next_slot=0;
}

static cache_slot *get_png(const char *root,const char *key) {
 if(!root||!key||strlen(root)>MAX_ROOT||strlen(key)!=16)return NULL;
 for(unsigned i=0;i<16;i++)
  if(!((key[i]>='0'&&key[i]<='9')||(key[i]>='a'&&key[i]<='f')))return NULL;
 char pathname[1024];
 const int length=snprintf(pathname,sizeof pathname,"%s/%s.png",root,key);
 if(length<0||(size_t)length>=sizeof pathname)return NULL;
 for(unsigned i=0;i<CACHE_SIZE;i++)
  if(cache[i].rgba&&!strcmp(pathname,cache[i].pathname))return &cache[i];
 png_image image;
 memset(&image,0,sizeof image);
 image.version=PNG_IMAGE_VERSION;
 if(!png_image_begin_read_from_file(&image,pathname))return NULL;
 if(image.width==0||image.height==0||
    image.width>MAX_PNG_SIDE||image.height>MAX_PNG_SIDE) {
  png_image_free(&image);return NULL;
 }
 image.format=PNG_FORMAT_RGBA;
 size_t bytes=(size_t)PNG_IMAGE_SIZE(image);
 if(bytes==0||bytes>16u*1024u*1024u) {png_image_free(&image);return NULL;}
 uint8_t *rgba=malloc(bytes);
 if(!rgba){png_image_free(&image);return NULL;}
 if(!png_image_finish_read(&image,NULL,rgba,0,NULL)) {
  free(rgba);png_image_free(&image);return NULL;
 }
 size_t occupied=0;
 for(size_t i=3;i<bytes;i+=4)if(rgba[i]) {occupied=1;break;}
 if(!occupied) {free(rgba);png_image_free(&image);return NULL;}
 cache_slot *dest=&cache[next_slot%CACHE_SIZE];
 next_slot++;
 free(dest->rgba);
 *dest=(cache_slot){.rgba=rgba,.width=image.width,.height=image.height};
 memcpy(dest->pathname,pathname,(size_t)length+1);
 png_image_free(&image);
 return dest;
}

/* Correct straight-alpha-over compositing onto an opaque RGB framebuffer. */
static uint32_t alpha_over(uint32_t bg,const uint8_t *source) {
 const unsigned a=source[3];
 if(a==255)return ((uint32_t)source[0]<<16)|((uint32_t)source[1]<<8)|source[2];
 if(a==0)return bg;
 const unsigned ia=255-a;
 const unsigned r=(source[0]*a+((bg>>16)&255u)*ia+127u)/255u;
 const unsigned g=(source[1]*a+((bg>>8)&255u)*ia+127u)/255u;
 const unsigned b=(source[2]*a+(bg&255u)*ia+127u)/255u;
 return (r<<16)|(g<<8)|b;
}

static int verify_raw(const char *root,const wf_sc_raw_request *req,
                      cache_slot **out) {
 if(!root||!req||!req->asset_key||!out||req->flip_x>1||
    !req->expected_width||!req->expected_height)return WF_SC_BAD;
 cache_slot *img=get_png(root,req->asset_key);
 if(!img)return WF_SC_UNAVAILABLE;
 if(img->width!=req->expected_width||img->height!=req->expected_height)
  return WF_SC_PNG_MISMATCH;
 *out=img;
 return WF_SC_OK;
}
int wf_sc_raw_probe(const char *root,const wf_sc_raw_request *req,
                    unsigned w,unsigned h) {
 if(!w||!h||w>4096||h>4096)return WF_SC_BAD;
 cache_slot *img;
 int r=verify_raw(root,req,&img);
 if(r!=WF_SC_OK)return r;
 const int64_t x=req->left,y=req->top;
 if(x>=w||y>=h||x+(int64_t)img->width<=0||y+(int64_t)img->height<=0)
  return WF_SC_UNAVAILABLE;
 const int64_t left=x>0?x:0,right=(x+img->width)<w?(x+img->width):(int64_t)w;
 const int64_t top=y>0?y:0,bottom=(y+img->height)<h?(y+img->height):(int64_t)h;
 for(int64_t py=top;py<bottom;py++)for(int64_t px=left;px<right;px++) {
  const size_t idx=4u*((size_t)(py-y)*img->width+(size_t)(px-x));
  if(img->rgba[idx+3])return WF_SC_OK;
 }
 return WF_SC_UNAVAILABLE;
}
int wf_sc_raw_draw(const char *root,const wf_sc_raw_request *req,
                   uint32_t *pixels,unsigned width,unsigned height,
                   unsigned stride,wf_sc_draw_result *result) {
 if(!pixels||!result||!width||!height||width>4096||height>4096||
    stride<width||stride>4096)return WF_SC_BAD;
 cache_slot *img;
 int r=verify_raw(root,req,&img);
 if(r!=WF_SC_OK)return r;
 wf_sc_draw_result local={0};
 memcpy(local.asset_key,req->asset_key,16);
 local.asset_key[16]=0;
 local.x=req->left;local.y=req->top;
 local.width=(uint16_t)img->width;local.height=(uint16_t)img->height;
 const int64_t x=req->left,y=req->top;
 const int64_t left=x>0?x:0,right=(x+img->width)<width?(x+img->width):(int64_t)width;
 const int64_t top=y>0?y:0,bottom=(y+img->height)<height?(y+img->height):(int64_t)height;
 for(int64_t py=top;py<bottom;py++)for(int64_t px=left;px<right;px++) {
  const unsigned ry=(unsigned)(py-y);
  const unsigned rx=(unsigned)(px-x);
  const unsigned sx=req->flip_x?img->width-1u-rx:rx;
  const uint8_t *src=img->rgba+4u*((size_t)ry*img->width+sx);
  if(src[3]) {
   uint32_t *dest=pixels+(size_t)py*stride+(size_t)px;
   *dest=alpha_over(*dest,src);
   local.drawn_pixels++;
  }
 }
 *result=local;
 return WF_SC_OK;
}
int wf_sc_probe(const wf_sa_library *lib,const char *root,
                const wf_sc_draw_request *req,unsigned w,unsigned h) {
 if(!lib||!root||!req||req->flip_x>1)return WF_SC_BAD;
 wf_sa_sample sample;
 int st=wf_sa_sample_at(lib,req->actor,req->animation,req->ordinal,&sample);
 if(st==WF_SA_PLACEHOLDER)return WF_SC_PLACEHOLDER;
 if(st!=WF_SA_OK)return WF_SC_UNAVAILABLE;
 const int64_t x=(int64_t)req->screen_x-sample.scaled_x;
 const int64_t y=(int64_t)req->screen_y-sample.scaled_y;
 if(x<INT32_MIN||x>INT32_MAX||y<INT32_MIN||y>INT32_MAX)return WF_SC_BAD;
 const wf_sc_raw_request raw={sample.asset_key,sample.width41,sample.height41,
                              (int32_t)x,(int32_t)y,req->flip_x};
 return wf_sc_raw_probe(root,&raw,w,h);
}
int wf_sc_draw(const wf_sa_library *lib,const char *root,
               const wf_sc_draw_request *req,uint32_t *pixels,
               unsigned width,unsigned height,unsigned stride,
               wf_sc_draw_result *result) {
 if(!lib||!root||!req||!result)return WF_SC_BAD;
 wf_sa_sample sample;
 int st=wf_sa_sample_at(lib,req->actor,req->animation,req->ordinal,&sample);
 if(st==WF_SA_PLACEHOLDER)return WF_SC_PLACEHOLDER;
 if(st!=WF_SA_OK)return WF_SC_UNAVAILABLE;
 const int64_t x=(int64_t)req->screen_x-sample.scaled_x;
 const int64_t y=(int64_t)req->screen_y-sample.scaled_y;
 if(x<INT32_MIN||x>INT32_MAX||y<INT32_MIN||y>INT32_MAX)return WF_SC_BAD;
 const wf_sc_raw_request raw={sample.asset_key,sample.width41,sample.height41,
                              (int32_t)x,(int32_t)y,req->flip_x};
 wf_sc_draw_result local;
 int r=wf_sc_raw_draw(root,&raw,pixels,width,height,stride,&local);
 if(r!=WF_SC_OK)return r;
 local.actor=req->actor;local.animation=req->animation;local.ordinal=req->ordinal;
 *result=local;
 return WF_SC_OK;
}

/* Optional CP469 corrected-stature compositor, reusing CP444 libpng cache. */
#include "cp469_compositor_extension.inc"
