/* CP350 native engine glue. Requires the full private CP349 engine and its
 * wg_engine_bridge module. Portable GitHub CI intentionally does not build it. */
#include <stdlib.h>
#include <stdio.h>
#include "wg_live.h"
#include "wg_engine_bridge.h"
static eng_state *owner;
static wg_engine_bridge live;
static int enabled;
int wg_live_active(const eng_state *st){return enabled && owner==st;}
void wg_live_begin(eng_state *st){
    owner=NULL;enabled=0;
    if(!st||!getenv("WF_WARGAMES")||getenv("WF_WARGAMES")[0]!='1')return;
    wg_bridge_init(&live);
    for(int i=0;i<ENG_MAX_OBJS;i++)if(i!=0&&i!=2)st->obj[i].active=0;
    if(!wg_bridge_bind(&live,st,0,WG_LEFT,452,348,0)||
       !wg_bridge_bind(&live,st,2,WG_LEFT,502,348,1))return;
    eng_obj *a=&st->obj[0],*b=&st->obj[2];
    a->role=(a->role|RF_LEGAL)&(uint16_t)~RF_OUTSIDE;
    b->role=(b->role|RF_LEGAL|RF_SIDE)&(uint16_t)~RF_OUTSIDE;
    a->apron=b->apron=0;a->teammate=b->teammate=-1;
    a->opp=2;b->opp=0;
    a->facing=0x8000;b->facing=0;
    a->cam_mode=b->cam_mode=0;
    if(getenv("WF_WARGAMES_CPU")&&getenv("WF_WARGAMES_CPU")[0]=='1'){
        a->cpu=1;a->driver=DRV_CPU;a->input=-1;a->role&=(uint16_t)~RF_PAD;
        b->cpu=1;b->driver=DRV_CPU;b->input=-1;b->role&=(uint16_t)~RF_PAD;
    }
    st->scene=1;st->ref.active=0;st->cam_x=310;
    owner=st;enabled=1;
    if(getenv("WF_WG_TRACE"))fprintf(stderr,"WG_BEGIN ringA slots 0/2 hp=%u/%u\n",a->hp,b->hp);
}
int wg_live_contact(const eng_state *st,int first,int second){
    if(!wg_live_active(st))return 1;
    return wg_bridge_can_contact(&live,st,first,second);
}
void wg_live_retarget(eng_state *st){if(wg_live_active(st))wg_bridge_retarget(&live,st);}
void wg_live_before_motion(eng_state *st,int slot){
    if(!wg_live_active(st)||slot<0||slot>=ENG_MAX_OBJS||!live.bound[slot])return;
    wg_actor *a=&live.body[slot];eng_obj *o=&st->obj[slot];
    if(a->transit){o->mover=0;return;}
    if((o->state&255u)>ST_WALK||o->partner>=0||live.crossing_cooldown[slot])return;
    int x=(int)(o->x>>16);
    if(a->ring==WG_LEFT&&(o->joy&1u)&&x>=live.arena.inner_left-30)
        (void)wg_bridge_climb(&live,st,slot,WG_RIGHT);
    else if(a->ring==WG_RIGHT&&(o->joy&2u)&&x<=live.arena.inner_right+30)
        (void)wg_bridge_climb(&live,st,slot,WG_LEFT);
}
void wg_live_after_motion(eng_state *st,int slot){
    if(!wg_live_active(st)||slot<0||slot>=ENG_MAX_OBJS||!live.bound[slot])return;
    wg_actor *a=&live.body[slot];eng_obj *o=&st->obj[slot];
    if(!a->transit){
        int minx=a->ring==WG_LEFT?live.arena.outer_left+18:live.arena.inner_right+13;
        int maxx=a->ring==WG_LEFT?live.arena.inner_left-13:live.arena.outer_right-18;
        int32_t x=o->x,y=o->y;
        if(x<((int32_t)minx<<16))x=(int32_t)minx<<16;
        if(x>((int32_t)maxx<<16))x=(int32_t)maxx<<16;
        if(y<((int32_t)(live.arena.mat_top+14)<<16))y=(int32_t)(live.arena.mat_top+14)<<16;
        if(y>((int32_t)(live.arena.mat_bottom-14)<<16))y=(int32_t)(live.arena.mat_bottom-14)<<16;
        a->x=x;a->y=y;o->x=a->x;o->y=a->y;
    }
}
void wg_live_finish_frame(eng_state *st){
    if(!wg_live_active(st))return;
    for(int i=0;i<ENG_MAX_OBJS;i++)if(live.bound[i]){
        wg_actor *a=&live.body[i];eng_obj *o=&st->obj[i];
        int was=a->transit;
        if(was)wg_tick(a,&live.arena);
        if(was){
            o->x=a->x;o->y=a->y;o->mover=0;
            if(!a->transit){live.crossing_cooldown[i]=8;
                o->state=ST_STAND;o->anim_sel=0;o->frame=0;}
        }else if(live.crossing_cooldown[i])live.crossing_cooldown[i]--;
        o->role&=(uint16_t)~RF_OUTSIDE;
    }
    if(getenv("WF_WG_TRACE")&&(st->frame%120)==0)
        fprintf(stderr,"WG_FRAME %lld a=(%d,%d) hp=%u st=%u b=(%d,%d) hp=%u st=%u\n",
               (long long)st->frame,st->obj[0].x>>16,st->obj[0].y>>16,
               st->obj[0].hp,st->obj[0].state&255u,st->obj[2].x>>16,
               st->obj[2].y>>16,st->obj[2].hp,st->obj[2].state&255u);
}
int wg_live_ring(const eng_state *st,int slot){
    return wg_live_active(st)&&slot>=0&&slot<ENG_MAX_OBJS&&live.bound[slot]?(int)live.body[slot].ring:-1;
}
