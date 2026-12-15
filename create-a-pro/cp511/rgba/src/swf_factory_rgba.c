#include "swf_factory_rgba.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SWF_FACTORY_MAX_DIM 2048u
int swf_factory_rgba_load(const char *path, swf_factory_rgba *out) {
    png_image image;
    uint8_t *p = NULL;
    if (!path || !out) return 1;
    memset(out,0,sizeof *out);
    memset(&image,0,sizeof image);
    image.version=PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&image,path)) return 1;
    if (!image.width || !image.height || image.width>SWF_FACTORY_MAX_DIM || image.height>SWF_FACTORY_MAX_DIM) {
        png_image_free(&image);return 1;
    }
    image.format=PNG_FORMAT_RGBA;
    p=malloc(PNG_IMAGE_SIZE(image));
    if (!p) {png_image_free(&image);return 1;}
    if (!png_image_finish_read(&image,NULL,p,0,NULL)) {
        free(p);png_image_free(&image);return 1;
    }
    out->w=image.width;out->h=image.height;out->rgba=p;
    png_image_free(&image);
    return 0;
}
void swf_factory_rgba_free(swf_factory_rgba *src){if(src){free(src->rgba);memset(src,0,sizeof *src);}}
int swf_factory_rgba_blit(uint32_t *pixels,uint32_t w,uint32_t h,uint32_t stride,
                          const swf_factory_rgba *src,int left,int top) {
    if (!pixels || !src || !src->rgba || !src->w || !src->h || stride<w || w>8192u || h>8192u) return 1;
    for(uint32_t sy=0;sy<src->h;++sy){
        int dy=top+(int)sy;
        if(dy<0 || (uint32_t)dy>=h)continue;
        for(uint32_t sx=0;sx<src->w;++sx){
            int dx=left+(int)sx;
            if(dx<0 || (uint32_t)dx>=w)continue;
            const uint8_t *s=src->rgba+4*((size_t)sy*src->w+sx);
            unsigned a=s[3]; if(!a)continue;
            uint32_t *d=pixels+(size_t)dy*stride+(uint32_t)dx;
            if(a==255){*d=UINT32_C(0xff000000)|((uint32_t)s[0]<<16)|((uint32_t)s[1]<<8)|s[2];continue;}
            uint32_t old=*d;
            unsigned r=(s[0]*a+((old>>16)&255u)*(255u-a)+127u)/255u;
            unsigned g=(s[1]*a+((old>>8)&255u)*(255u-a)+127u)/255u;
            unsigned b=(s[2]*a+(old&255u)*(255u-a)+127u)/255u;
            *d=UINT32_C(0xff000000)|(r<<16)|(g<<8)|b;
        }
    }
    return 0;
}
static int read_art(const char *dir,const char *filename,unsigned w,unsigned h,swf_factory_rgba *image){
    char path[1024];
    int k=snprintf(path,sizeof path,"%s/assets/%s",dir,filename);
    if(k<0 || (size_t)k>=sizeof path) return 1;
    if(swf_factory_rgba_load(path,image))return 1;
    if(image->w==w && image->h==h)return 0;
    swf_factory_rgba_free(image);return 1;
}
int swf_factory_rgba_preview(const char *directory,const char *out_path,
                             const uint32_t *native_pixels,uint32_t w,uint32_t h){
    swf_factory_rgba savage={0},bulldog={0};
    png_image dest={0};
    uint8_t *rgba=NULL;uint32_t *frame=NULL;int status=1;
    if(!directory || !out_path || !native_pixels || w<250 || h<180 || w>512 || h>384)return 1;
    if(read_art(directory,"savage.png",54,99,&savage) ||
       read_art(directory,"bulldog.png",52,94,&bulldog))goto cleanup;
    frame=malloc((size_t)w*h*sizeof(uint32_t));
    rgba=malloc((size_t)w*h*4);
    if(!frame || !rgba)goto cleanup;
    memcpy(frame,native_pixels,(size_t)w*h*4);
    /* Same ground line, non-overlapping diagnostic images. This DOES NOT bind actor positions. */
    const int ground=(int)h-32;
    if(swf_factory_rgba_blit(frame,w,h,w,&savage,(int)w/2-93,ground-(int)savage.h) ||
       swf_factory_rgba_blit(frame,w,h,w,&bulldog,(int)w/2+44,ground-(int)bulldog.h))goto cleanup;
    for(size_t i=0;i<(size_t)w*h;++i){uint32_t v=frame[i];rgba[4*i]=(uint8_t)(v>>16);rgba[4*i+1]=(uint8_t)(v>>8);rgba[4*i+2]=(uint8_t)v;rgba[4*i+3]=255;}
    dest.version=PNG_IMAGE_VERSION;dest.width=w;dest.height=h;dest.format=PNG_FORMAT_RGBA;
    status=!png_image_write_to_file(&dest,out_path,0,rgba,0,NULL);
    if(!status)printf("FACTORY_RGBA_PREVIEW native_backdrop=YES savage_2012=YES bulldog_master=YES palette_limit=NONE game_actor_binding=NO width=%u height=%u\n",w,h);
cleanup:
    swf_factory_rgba_free(&savage);swf_factory_rgba_free(&bulldog);free(frame);free(rgba);
    return status;
}
