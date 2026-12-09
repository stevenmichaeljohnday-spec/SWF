#include "swf_native_animation.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SWF_NATIVE_ANIM_SLOTS 64
#define SWF_NATIVE_ANIM_ROUTES 32
struct route { unsigned move,airborne,impact; };
static struct character_routes { int loaded,error; unsigned n;
    struct route routes[SWF_NATIVE_ANIM_ROUTES]; } chars[SWF_NATIVE_ANIM_SLOTS];
static void load(unsigned id) {
    struct character_routes *c=&chars[id]; char path[96],line[160]; FILE *f;
    c->loaded=1;
    snprintf(path,sizeof path,"data/native_animations/%02u.txt",id);
    f=fopen(path,"r"); if(!f) return;
    while(fgets(line,sizeof line,f)) {
        unsigned move,airborne,impact; int consumed=0; char *p=line;
        while(isspace((unsigned char)*p))p++;
        if(*p=='#'||!*p)continue;
        if(sscanf(p,"move %x %u %u %n",&move,&airborne,&impact,&consumed)!=3 ||
           !consumed||(p[consumed]&&p[consumed]!='#')||
           move>=0x8f||airborne>=0x400||impact>=0x400||
           c->n>=SWF_NATIVE_ANIM_ROUTES){c->error=1;break;}
        for(unsigned i=0;i<c->n;i++)if(c->routes[i].move==move)c->error=1;
        if(c->error)break;
        c->routes[c->n++]=(struct route){move,airborne,impact};
    }
    if(ferror(f))c->error=1;
    fclose(f);
}
int swf_native_animation_pose(unsigned wrestler,unsigned move,int impact,unsigned *pose) {
    struct character_routes *c;
    if(!pose||wrestler>=SWF_NATIVE_ANIM_SLOTS)return -1;
    c=&chars[wrestler]; if(!c->loaded)load(wrestler);
    if(c->error)return -1;
    for(unsigned i=0;i<c->n;i++){
        if(c->routes[i].move!=move)continue;
        *pose=impact?c->routes[i].impact:c->routes[i].airborne;return 1;
    }
    return 0;
}
