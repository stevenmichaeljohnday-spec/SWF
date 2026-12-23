#include "swf_factory_actor.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
    const unsigned w=320,h=240;
    uint32_t *pixels=calloc(w*h,sizeof(*pixels));
    eng_state *st=calloc(1,sizeof(*st));
    uint8_t red[4]={255,0,0,255},blue[4]={0,0,255,255};
    swf_factory_rgba s={1,1,red},b={1,1,blue};
    swf_factory_actor_result r;
    assert(pixels&&st);
    st->scene=0;
    st->obj[0].active=1;st->obj[0].sx=70;st->obj[0].sy=90;st->obj[0].y=0x1700000;
    st->obj[2].active=1;st->obj[2].sx=230;st->obj[2].sy=90;st->obj[2].y=0x1700000;
    eng_state *original=malloc(sizeof(*st));assert(original);memcpy(original,st,sizeof(*st));
    assert(!swf_factory_actor_compose(pixels,w,h,st,&s,&b,&r));
    assert(r.drawn==2 && r.slot_mask==5);
    assert(pixels[(h-1-90-1)*w+70]==0xffff0000u);
    assert(pixels[(h-1-90-1)*w+230]==0xff0000ffu);
    assert(!memcmp(original,st,sizeof(*st)));
    st->obj[2].sx=200; memset(pixels,0,w*h*4);
    assert(!swf_factory_actor_compose(pixels,w,h,st,&s,&b,&r));
    assert(pixels[(h-1-90-1)*w+200]==0xff0000ffu);
    assert(pixels[(h-1-90-1)*w+230]==0u);
    st->obj[2].apron=1;memset(pixels,0,w*h*4);
    assert(!swf_factory_actor_compose(pixels,w,h,st,&s,&b,&r));
    assert(r.drawn==1 && r.slot_mask==1);
    st->scene=2;memset(pixels,0,w*h*4);
    assert(!swf_factory_actor_compose(pixels,w,h,st,&s,&b,&r));
    assert(r.drawn==0);
    free(original);free(pixels);free(st);
    puts("PASS actor-position follow, identity separation, eligibility gating, no engine state mutation");
    return 0;
}
