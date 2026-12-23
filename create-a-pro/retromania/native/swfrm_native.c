#include "swfrm_native.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <png.h>
#define R_SIZE 26
static uint16_t u16(const unsigned char *p){return (uint16_t)(p[0] | (unsigned)p[1]<<8);}
static uint32_t u32(const unsigned char *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static int cmp(const swfrm_frame *a,const swfrm_frame *b){
    if(a->actor_id!=b->actor_id) return a->actor_id<b->actor_id?-1:1;
    if(a->sprite_id!=b->sprite_id) return a->sprite_id<b->sprite_id?-1:1;
    if(a->ordinal!=b->ordinal) return a->ordinal<b->ordinal?-1:1;
    return 0;
}
int swfrm_open(swfrm_bank *bank,const char *path){
    unsigned char h[16],b[R_SIZE]; FILE *fp=NULL; swfrm_bank tmp={0};
    if(!bank||!path||bank->frames||bank->count)return -1;
    fp=fopen(path,"rb"); if(!fp)return -2;
    if(fread(h,1,sizeof h,fp)!=sizeof h||memcmp(h,"SWFRM01\0",8)!=0)goto error;
    tmp.count=u32(h+8); tmp.actors=u32(h+12);
    if(tmp.count==0||tmp.count>1000000||tmp.actors==0||tmp.actors>65535)goto error;
    tmp.frames=calloc(tmp.count,sizeof(*tmp.frames)); if(!tmp.frames)goto error;
    for(uint32_t i=0;i<tmp.count;i++){
        if(fread(b,1,R_SIZE,fp)!=R_SIZE)goto error;
        swfrm_frame *f=tmp.frames+i;
        f->actor_id=u16(b); f->sprite_id=u32(b+2); f->ordinal=u16(b+6); f->sheet_page=u16(b+8);
        f->sheet_x=u16(b+10); f->sheet_y=u16(b+12);f->crop_w=u16(b+14);f->crop_h=u16(b+16);
        f->offset_x=(int16_t)u16(b+18); f->offset_y=(int16_t)u16(b+20);
        f->canvas_w=u16(b+22); f->canvas_h=u16(b+24);
        if(f->actor_id>=tmp.actors||!f->crop_w||!f->crop_h||!f->canvas_w||!f->canvas_h||
           f->offset_x<0||f->offset_y<0||
           (uint32_t)f->offset_x+f->crop_w>f->canvas_w||
           (uint32_t)f->offset_y+f->crop_h>f->canvas_h||
           (i&&cmp(tmp.frames+i-1,f)>=0))goto error;
    }
    if(fgetc(fp)!=EOF)goto error;
    fclose(fp);*bank=tmp;return 0;
error:
    if(fp)fclose(fp);free(tmp.frames);return -3;
}
void swfrm_close(swfrm_bank *bank){if(bank){free(bank->frames);memset(bank,0,sizeof(*bank));}}
const swfrm_frame *swfrm_find(const swfrm_bank *bank,uint16_t actor,uint32_t sprite,uint16_t ordinal){
    if(!bank||!bank->frames)return NULL;
    swfrm_frame query={.actor_id=actor,.sprite_id=sprite,.ordinal=ordinal};
    size_t lo=0,hi=bank->count;
    while(lo<hi){size_t m=lo+(hi-lo)/2;int d=cmp(bank->frames+m,&query);
       if(d<0)lo=m+1;else hi=m;}
    if(lo<bank->count&&cmp(bank->frames+lo,&query)==0)return bank->frames+lo;
    return NULL;
}
int swfrm_compose_png(const char *sheet_png,const swfrm_frame *f,unsigned char **out,size_t *length){
    png_image img; unsigned char *sheet=NULL,*canvas=NULL;
    if(!sheet_png||!f||!out||!length)return -1;
    *out=NULL;*length=0;
    if(!f->canvas_w||!f->canvas_h||!f->crop_w||!f->crop_h||f->offset_x<0||f->offset_y<0||
       (uint32_t)f->offset_x+f->crop_w>f->canvas_w||
       (uint32_t)f->offset_y+f->crop_h>f->canvas_h)return -2;
    memset(&img,0,sizeof img); img.version=PNG_IMAGE_VERSION;
    if(!png_image_begin_read_from_file(&img,sheet_png))return -3;
    img.format=PNG_FORMAT_RGBA;
    if((uint32_t)f->sheet_x+f->crop_w>img.width||(uint32_t)f->sheet_y+f->crop_h>img.height){png_image_free(&img);return -4;}
    size_t sheet_n=PNG_IMAGE_SIZE(img);
    size_t dst_n=(size_t)f->canvas_w*f->canvas_h*4;
    if(!sheet_n||dst_n>32*1024*1024){png_image_free(&img);return -5;}
    sheet=malloc(sheet_n);canvas=calloc(1,dst_n);
    if(!sheet||!canvas){free(sheet);free(canvas);png_image_free(&img);return -6;}
    if(!png_image_finish_read(&img,NULL,sheet,0,NULL)){free(sheet);free(canvas);png_image_free(&img);return -7;}
    for(uint32_t y=0;y<f->crop_h;y++){
        const unsigned char *src=sheet+((size_t)(f->sheet_y+y)*img.width+f->sheet_x)*4;
        unsigned char *dst=canvas+((size_t)(f->offset_y+y)*f->canvas_w+f->offset_x)*4;
        memcpy(dst,src,(size_t)f->crop_w*4);
    }
    free(sheet);png_image_free(&img);*out=canvas;*length=dst_n;return 0;
}
