#include "savage_pixels.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
static int line_is(FILE *f, const char *expect) {
    char line[128];
    return fgets(line, sizeof line, f) && strcmp(line, expect)==0;
}
static int read_decimal(FILE *f, const char *prefix, unsigned *out) {
    char line[128]; unsigned n=0; char tail=0;
    if (!fgets(line,sizeof line,f)) return 0;
    char fmt[64];
    if (snprintf(fmt,sizeof fmt,"%s%%u%%c",prefix)<=0) return 0;
    if (sscanf(line,fmt,&n,&tail)!=2 || tail!='\n') return 0;
    *out=n; return 1;
}
void swf_savage_pixels_free(swf_savage_pixels *p) {
    if (!p) return;
    free(p->rgba);
    memset(p,0,sizeof *p);
}
swf_savage_pix_status swf_savage_pixels_load(FILE *f,
    const savage_draw_command *c, swf_savage_pixels *out) {
    unsigned w=0,h=0,depth=0,maxval=0;
    if (!f || !c || !out) return SWF_SAVAGE_PIX_NULL;
    if (!c->source_width || !c->source_height || !c->draw_width ||
        !c->draw_height || !c->asset_filename) return SWF_SAVAGE_PIX_INVALID;
    if (!line_is(f,"P7\n") || !read_decimal(f,"WIDTH ",&w) ||
        !read_decimal(f,"HEIGHT ",&h) ||
        !read_decimal(f,"DEPTH ",&depth) ||
        !read_decimal(f,"MAXVAL ",&maxval) ||
        !line_is(f,"TUPLTYPE RGB_ALPHA\n") || !line_is(f,"ENDHDR\n"))
        return SWF_SAVAGE_PIX_INVALID;
    if (w!=c->source_width || h!=c->source_height || depth!=4 || maxval!=255)
        return SWF_SAVAGE_PIX_GEOMETRY;
    if (w>UINT16_MAX || h>UINT16_MAX || (size_t)w>SIZE_MAX/(size_t)h/4u)
        return SWF_SAVAGE_PIX_GEOMETRY;
    size_t len=(size_t)w*h*4u;
    uint8_t *data=(uint8_t *)malloc(len);
    if (!data) return SWF_SAVAGE_PIX_MEMORY;
    if (fread(data,1,len,f)!=len || fgetc(f)!=EOF) {
        free(data); return SWF_SAVAGE_PIX_TRUNCATED;
    }
    swf_savage_pixels loaded={data,(uint16_t)w,(uint16_t)h,len};
    *out=loaded;
    return SWF_SAVAGE_PIX_OK;
}
swf_savage_pix_status swf_savage_pixels_blit(const swf_savage_pixels *p,
    const savage_draw_command *c, uint32_t *target,
    uint32_t width, uint32_t height, size_t target_length) {
    if (!p || !c || !target) return SWF_SAVAGE_PIX_NULL;
    if (!p->rgba || !p->width || !p->height || !c->draw_width ||
        !c->draw_height || p->width!=c->source_width || p->height!=c->source_height ||
        p->byte_count!=(size_t)p->width*p->height*4u || !width || !height ||
        (size_t)height>SIZE_MAX/(size_t)width || target_length<(size_t)width*height)
        return SWF_SAVAGE_PIX_INVALID;
    if (c->draw_width!=((uint32_t)p->width*41u+50u)/100u ||
        c->draw_height!=((uint32_t)p->height*41u+50u)/100u)
        return SWF_SAVAGE_PIX_GEOMETRY;
    for (unsigned dy=0;dy<c->draw_height;dy++) {
        int64_t y=(int64_t)c->top_px+dy;
        if (y<0 || y>=height) continue;
        uint32_t sy=(uint32_t)(((uint64_t)(2u*dy+1u)*p->height)/(2u*c->draw_height));
        if (sy>=p->height) sy=p->height-1u;
        for (unsigned dx=0;dx<c->draw_width;dx++) {
            int64_t x=(int64_t)c->left_px+dx;
            if (x<0 || x>=width) continue;
            uint32_t sx=(uint32_t)(((uint64_t)(2u*dx+1u)*p->width)/(2u*c->draw_width));
            if (sx>=p->width) sx=p->width-1u;
            const uint8_t *src=p->rgba+4u*((size_t)sy*p->width+sx);
            unsigned a=src[3];
            if (!a) continue;
            size_t at=(size_t)y*width+(size_t)x;
            uint32_t dst=target[at];
            unsigned dr=(dst>>16)&255u,dg=(dst>>8)&255u,db=dst&255u;
            unsigned r=(src[0]*a+dr*(255u-a)+127u)/255u;
            unsigned g=(src[1]*a+dg*(255u-a)+127u)/255u;
            unsigned b=(src[2]*a+db*(255u-a)+127u)/255u;
            target[at]=0xFF000000u|(r<<16)|(g<<8)|b;
        }
    }
    return SWF_SAVAGE_PIX_OK;
}
