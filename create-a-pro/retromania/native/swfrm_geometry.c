#include "swfrm_geometry.h"
#include <string.h>
#include <stdint.h>
#include <limits.h>
static int32_t div_floor(int32_t n,int32_t d){
    int32_t q=n/d,r=n%d;return r<0?q-1:q;
}
int swfrm_geometry_transform(const uint8_t *source,size_t bytes,
    const swfrm_geometry_profile *p,uint8_t *dest,size_t dest_bytes){
    if(!source||!p||!dest||source==dest||!p->calibration_present||
       !p->source_w||!p->source_h||!p->source_body_w||!p->source_body_h||
       !p->target_body_w||!p->target_body_h||
       p->source_w>2048||p->source_h>2048||p->source_body_w>2048||
       p->source_body_h>2048||p->target_body_w>2048||p->target_body_h>2048||
       (uint32_t)p->source_body_left+p->source_body_w>p->source_w||
       (uint32_t)p->source_body_top+p->source_body_h>p->source_h||
       bytes!=(size_t)p->source_w*p->source_h*4||dest_bytes!=bytes)return -1;
    if(p->source_body_w==p->target_body_w&&p->source_body_h==p->target_body_h){
        memcpy(dest,source,bytes);return 0;
    }
    memset(dest,0,bytes);
    const int32_t ax=p->source_body_left+(int32_t)p->source_body_w/2;
    const int32_t ay=p->source_body_top+(int32_t)p->source_body_h-1;
    for(uint32_t y=0;y<p->source_h;y++){
        int32_t sy=ay+div_floor(((int32_t)y-ay)*(int32_t)p->source_body_h,
                                  p->target_body_h);
        if(sy<0||sy>=p->source_h)continue;
        for(uint32_t x=0;x<p->source_w;x++){
            int32_t sx=ax+div_floor(((int32_t)x-ax)*(int32_t)p->source_body_w,
                                     p->target_body_w);
            if(sx<0||sx>=p->source_w)continue;
            size_t di=((size_t)y*p->source_w+x)*4;
            size_t si=((size_t)sy*p->source_w+(uint32_t)sx)*4;
            if(source[si+3])memcpy(dest+di,source+si,4);
        }
    }
    return 0;
}
