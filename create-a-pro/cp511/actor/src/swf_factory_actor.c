#include "swf_factory_actor.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Native engine coordinates use top-left screen X but bottom-up Y. The
 * original sprite row renderer handles sprite-specific hotspots; this
 * non-destructive inspection uses the artwork's centre-bottom anchor. */
static int eligible(const eng_state *st, int slot) {
    const eng_obj *o = &st->obj[slot];
    return st->scene == 0 && o->active && !o->apron && o->list == 0
        && !(o->st_flags & SF_QUEUED) && (o->spr & 0x7FFFu) != 0x7FFFu;
}
int swf_factory_actor_compose(uint32_t *frame,uint32_t w,uint32_t h,
    const eng_state *st,const swf_factory_rgba *savage,
    const swf_factory_rgba *bulldog,swf_factory_actor_result *result){
    const int slots[2]={0,2};
    const swf_factory_rgba *arts[2]={savage,bulldog};
    if (!frame || !st || !savage || !bulldog || !result ||
        !savage->rgba || !bulldog->rgba || !w || !h || w>512 || h>384)
        return 1;
    memset(result,0,sizeof(*result));
    /* Order by the engine's world depth, then slot as a stable tie-breaker. */
    int indices[2]={0,1};
    if (st->obj[slots[indices[0]]].y < st->obj[slots[indices[1]]].y) {
        indices[0]=1;indices[1]=0;
    }
    for (int n=0;n<2;++n){
        int id=indices[n], slot=slots[id];
        if(!eligible(st,slot))continue;
        const eng_obj *o=&st->obj[slot];
        const swf_factory_rgba *img=arts[id];
        int fx=o->sx,fy=(int)h-1-o->sy;
        /* The original ROM's pose offsets are intentionally not translated
         * to new art; pixel-centre is an inspection anchor, not final posing. */
        if(swf_factory_rgba_blit(frame,w,h,w,img,fx-(int)img->w/2,fy-(int)img->h))return 1;
        result->feet_x[id]=fx;
        result->feet_y[id]=fy;
        result->slot_mask|=(1u<<slot);
        result->drawn++;
    }
    return 0;
}
static int load_art(const char *dir,const char *filename,uint32_t w,uint32_t h,swf_factory_rgba *out){
    char path[1024];
    int n=snprintf(path,sizeof(path),"%s/assets/%s",dir,filename);
    if(n<0||(size_t)n>=sizeof path || swf_factory_rgba_load(path,out))return 1;
    if(out->w==w&&out->h==h)return 0;
    swf_factory_rgba_free(out);return 1;
}
int swf_factory_actor_capture(const char *assets_dir,const char *out_path,
    uint32_t *frame,uint32_t w,uint32_t h,const eng_state *state){
    swf_factory_rgba savage={0},bulldog={0};
    swf_factory_actor_result result;
    png_image dest={0};
    uint8_t *bytes=NULL;int status=1;
    if(!assets_dir||!out_path||!frame||!state||w<200||h<150||w>512||h>384)return 1;
    if(load_art(assets_dir,"savage.png",54,99,&savage) ||
       load_art(assets_dir,"bulldog.png",52,94,&bulldog))goto end;
    if(swf_factory_actor_compose(frame,w,h,state,&savage,&bulldog,&result))goto end;
    bytes=malloc((size_t)w*h*4u);if(!bytes)goto end;
    for(size_t i=0;i<(size_t)w*h;++i){
        uint32_t c=frame[i];bytes[4*i]=(uint8_t)(c>>16);
        bytes[4*i+1]=(uint8_t)(c>>8);bytes[4*i+2]=(uint8_t)c;bytes[4*i+3]=255;
    }
    dest.version=PNG_IMAGE_VERSION;dest.width=w;dest.height=h;dest.format=PNG_FORMAT_RGBA;
    if(png_image_write_to_file(&dest,out_path,0,bytes,0,NULL))status=0;
    if(!status) printf("ACTOR_OBSERVER frame=%lld drawn=%u mask=%02X savage_xy=%d,%d bulldog_xy=%d,%d scene=%d output=%s\n",
        (long long)state->frame,result.drawn,result.slot_mask,
        result.feet_x[0],result.feet_y[0],result.feet_x[1],result.feet_y[1],state->scene,out_path);
end:
    free(bytes);swf_factory_rgba_free(&savage);swf_factory_rgba_free(&bulldog);
    return status;
}
