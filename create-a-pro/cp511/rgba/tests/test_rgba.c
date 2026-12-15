#include "swf_factory_rgba.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    uint32_t dst[2]={0xff203040u,0xff203040u};
    uint8_t pix[8]={200,100,50,255,240,60,220,128};
    swf_factory_rgba src={2,1,pix};
    assert(!swf_factory_rgba_blit(dst,2,1,2,&src,0,0));
    assert(dst[0]==0xffc86432u);
    assert(dst[1]==0xff88368eu); /* 128 blend channels incl integer rounding */
    uint32_t off=0xff112233u;
    uint8_t a[4]={255,0,0,0};
    swf_factory_rgba transparent={1,1,a};
    assert(!swf_factory_rgba_blit(&off,1,1,1,&transparent,0,0) && off==0xff112233u);
    assert(!swf_factory_rgba_blit(&off,1,1,1,&src,200,200) && off==0xff112233u);
    puts("PASS RGBA 32-bit exact colour, alpha blending, transparency, cropping");
    return 0;
}
