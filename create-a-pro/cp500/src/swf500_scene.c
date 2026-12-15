/* CP500: source-layer and dynamic-actor native scene adapter.
 * This file does not modify or execute protected Golden Master resources. */
#include "swf500_scene.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int32_t x,y,depth;
    uint32_t w,h;
    uint8_t *rgba;
    uint8_t visible;
} sprite_t;
struct swf500_scene {
    uint32_t w,h,n;
    sprite_t *sprites;
};
static int read32(FILE *fp,uint32_t *n) {
    uint8_t a[4];
    if(fread(a,1,4,fp)!=4U)return 0;
    *n=(uint32_t)a[0]|((uint32_t)a[1]<<8)|((uint32_t)a[2]<<16)|((uint32_t)a[3]<<24);
    return 1;
}
void swf500_scene_free(swf500_scene *scene) {
    if(!scene)return;
    for(uint32_t i=0;i<scene->n;i++)free(scene->sprites[i].rgba);
    free(scene->sprites);free(scene);
}
int swf500_scene_load(const char *path, swf500_scene **out) {
    if(!path||!out)return -1;
    *out=NULL;
    FILE *fp=fopen(path,"rb");if(!fp)return -1;
    uint8_t magic[8];uint32_t w=0,h=0,n=0;
    if(fread(magic,1,8,fp)!=8U||memcmp(magic,"SWF500P1",8)!=0||
        !read32(fp,&w)||!read32(fp,&h)||!read32(fp,&n)||
        w==0||h==0||w>4096||h>4096||n>4096){fclose(fp);return -1;}
    swf500_scene *sc=calloc(1,sizeof(*sc));if(!sc){fclose(fp);return -1;}
    sc->w=w;sc->h=h;
    sc->sprites=calloc(n?n:1U,sizeof(*sc->sprites));
    if(!sc->sprites){fclose(fp);free(sc);return -1;}
    size_t total=0;int ok=1;
    int32_t previous=INT32_MAX;
    for(uint32_t i=0;i<n;i++) {
        uint32_t d=0,x=0,y=0,sw=0,sh,len=0,flags=0;
        if(!read32(fp,&d)||!read32(fp,&x)||!read32(fp,&y)||
           !read32(fp,&sw)||!read32(fp,&sh)||!read32(fp,&len)||!read32(fp,&flags)||
           sw==0||sh==0||sw>8192||sh>8192||
           (uint64_t)sw*sh*4U!=(uint64_t)len||
           len>67108864U||total>268435456U-(size_t)len||
           (flags&~1U)!=0U||(int32_t)d>previous) {ok=0;break;}
        previous=(int32_t)d;
        sprite_t *s=&sc->sprites[i];
        s->depth=(int32_t)d;s->x=(int32_t)x;s->y=(int32_t)y;
        s->w=sw;s->h=sh;s->visible=(uint8_t)flags;
        s->rgba=malloc((size_t)len);
        if(!s->rgba||fread(s->rgba,1,len,fp)!=len){free(s->rgba);s->rgba=NULL;ok=0;break;}
        sc->n++;total+=(size_t)len;
    }
    if(fgetc(fp)!=EOF)ok=0;
    fclose(fp);
    if(!ok){swf500_scene_free(sc);return -1;}
    *out=sc;return 1;
}
uint32_t swf500_scene_width(const swf500_scene *s){return s?s->w:0U;}
uint32_t swf500_scene_height(const swf500_scene *s){return s?s->h:0U;}
uint32_t swf500_scene_layers(const swf500_scene *s){return s?s->n:0U;}
void swf500_runtime_init(swf500_runtime *r){if(r)memset(r,0,sizeof(*r));}
void swf500_runtime_clear(swf500_runtime *r) {
    if(!r)return;
    swf500_scene_free(r->active);swf500_scene_free(r->staged);
    memset(r,0,sizeof(*r));
}
void swf500_runtime_enable(swf500_runtime *r,int enabled){if(r)r->enabled=(enabled!=0);}
int swf500_runtime_stage(swf500_runtime *r,const char *path) {
    if(!r||!path)return -1;
    swf500_scene *candidate=NULL;
    if(swf500_scene_load(path,&candidate)<0)return -1;
    swf500_scene_free(r->staged);r->staged=candidate;return 1;
}
int swf500_runtime_commit(swf500_runtime *r) {
    if(!r||!r->staged)return -1;
    swf500_scene_free(r->active);r->active=r->staged;r->staged=NULL;
    r->generation++;return 1;
}
void swf500_runtime_abort(swf500_runtime *r) {
    if(!r)return;swf500_scene_free(r->staged);r->staged=NULL;
}
static void over(uint8_t *dst,const uint8_t *src) {
    uint32_t a=src[3],b=dst[3];
    if(a==0U)return;
    if(a==255U||b==0U){memcpy(dst,src,4);return;}
    uint32_t inv=255U-a,n=a*255U+b*inv;
    for(unsigned i=0;i<3;i++) {
        uint32_t val=(uint32_t)src[i]*a*255U+(uint32_t)dst[i]*b*inv;
        dst[i]=(uint8_t)((val+n/2U)/n);
    }
    dst[3]=(uint8_t)((n+127U)/255U);
}
static void blit(uint8_t *dst,uint32_t w,uint32_t h,int32_t x,int32_t y,
                 uint32_t sw,uint32_t sh,const uint8_t *sprite) {
    for(uint32_t row=0;row<sh;row++) {
        int64_t dy=(int64_t)y+row;if(dy<0||dy>=(int64_t)h)continue;
        for(uint32_t col=0;col<sw;col++) {
            int64_t dx=(int64_t)x+col;if(dx<0||dx>=(int64_t)w)continue;
            over(dst+((size_t)dy*w+(size_t)dx)*4U,sprite+((size_t)row*sw+col)*4U);
        }
    }
}
/* Highest depth first, stable order for ties: source sprites then actors.
 * Actor indices are bounded to 32 and ordered without mutating host data. */
int swf500_runtime_render(const swf500_runtime *r,const swf500_actor *actors,
                          size_t count,uint8_t *rgba,size_t bytes) {
    if(!r||!r->enabled)return 0;
    if(!r->active||!rgba||count>32U||(!actors&&count))return -1;
    const swf500_scene *s=r->active;
    size_t need=(size_t)s->w*s->h*4U;
    if(need!=bytes)return -1;
    for(size_t i=0;i<count;i++){
        const swf500_actor *a=&actors[i];
        if(!a->visible)continue;
        if(!a->rgba||a->width==0||a->height==0||a->width>8192||a->height>8192||
           (uint64_t)a->width*a->height*4U>67108864U)return -1;
    }
    size_t order[32];for(size_t i=0;i<count;i++)order[i]=i;
    for(size_t i=1;i<count;i++) {
        size_t key=order[i],j=i;
        while(j>0&&actors[order[j-1]].depth<actors[key].depth){order[j]=order[j-1];j--;}
        order[j]=key;
    }
    memset(rgba,0,need);
    size_t next=0;
    for(uint32_t i=0;i<s->n;i++){
        const sprite_t *sp=&s->sprites[i];
        while(next<count&&actors[order[next]].depth>sp->depth){
            const swf500_actor *a=&actors[order[next++]];
            if(a->visible)blit(rgba,s->w,s->h,a->x,a->y,a->width,a->height,a->rgba);
        }
        if(sp->visible)blit(rgba,s->w,s->h,sp->x,sp->y,sp->w,sp->h,sp->rgba);
    }
    while(next<count){const swf500_actor *a=&actors[order[next++]];
        if(a->visible)blit(rgba,s->w,s->h,a->x,a->y,a->width,a->height,a->rgba);
    }
    return 1;
}
