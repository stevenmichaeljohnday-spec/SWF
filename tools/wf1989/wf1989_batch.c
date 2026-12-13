#include "wf1989_batch.h"
#include <limits.h>
#include <string.h>
#define WF89_EVIDENCE_ALL (WF89_SPRITES|WF89_ANIMATION|WF89_PALETTE|WF89_AVATAR|WF89_HUD|WF89_GEOMETRY)
static int valid(const wf89_actor *a){
    if(!a||a->body_class>WF89_BODY_SPECIAL||a->scale_percent==0||
       a->scale_percent>1000||a->native_slot<12||
       (a->evidence & ~WF89_EVIDENCE_ALL)||
       a->source_width==0||a->source_height==0||
       a->body_width==0||a->body_height==0||
       a->body_width>a->source_width||a->body_height>a->source_height||
       a->contact_x>a->source_width||a->contact_y>a->source_height)
        return 0;
    return 1;
}
int wf89_validate_batch(const wf89_actor *a,size_t n){
    if(!a||!n||n>256)return WF89_BAD;
    for(size_t i=0;i<n;i++){
        if(!valid(&a[i]))return WF89_BAD;
        for(size_t j=0;j<i;j++)
            if(a[i].native_slot==a[j].native_slot||
               a[i].source_actor_id==a[j].source_actor_id)return WF89_BAD;
    }
    return WF89_OK;
}
int wf89_actor_size(const wf89_actor *a,wf89_size *out){
    if(!out)return WF89_BAD;
    memset(out,0,sizeof(*out));
    if(!valid(a))return WF89_BAD;
    const uint64_t v[4]={a->source_width,a->source_height,a->body_width,a->body_height};
    unsigned r[4];
    for(unsigned i=0;i<4;i++){
        uint64_t p=(v[i]*a->scale_percent+50u)/100u;
        if(p==0||p>UINT_MAX)return WF89_BAD;
        r[i]=(unsigned)p;
    }
    out->width=r[0];out->height=r[1];
    out->body_width=r[2];out->body_height=r[3];
    return WF89_OK;
}
int wf89_native_ready(const wf89_actor *a){
    if(!valid(a))return WF89_BAD;
    return a->evidence==WF89_EVIDENCE_ALL?WF89_OK:WF89_PENDING;
}
