#include "wg_engine_bridge.h"
#include <string.h>
static int valid(int s){return s>=0&&s<ENG_MAX_OBJS;}
void wg_bridge_init(wg_engine_bridge *b){
    if(!b)return;
    memset(b,0,sizeof *b);
    wg_init_arena(&b->arena);
}
int wg_bridge_bind(wg_engine_bridge *b, eng_state *st,int s,int ring,int x,int y,int team){
    if(!b||!st||!valid(s)||ring<0||ring>1||team<0||team>1)return 0;
    eng_obj *o=&st->obj[s];
    wg_place(&b->body[s],ring,x,y);
    b->bound[s]=1;b->team[s]=(unsigned char)team;
    o->active=1;
    o->x=b->body[s].x;o->y=b->body[s].y;
    o->z=320<<16;
    o->state=ST_STAND;o->mover=0;o->partner=-1;
    o->role|=RF_LEGAL;
    return 1;
}
void wg_bridge_walk(wg_engine_bridge*b,eng_state*st,int s,int joy,int speed){
    if(!b||!st||!valid(s)||!b->bound[s])return;
    wg_actor*a=&b->body[s];
    eng_obj*o=&st->obj[s];
    if(a->transit||o->partner>=0){a->vx=0;a->vy=0;return;}
    a->vx=((joy&1)?speed:0)-((joy&2)?speed:0);
    a->vy=((joy&8)?speed:0)-((joy&4)?speed:0);
    o->joy=(unsigned char)joy;
    o->state=(a->vx||a->vy)?ST_WALK:ST_STAND;
    if(a->vx)o->facing=a->vx>0?0x8000u:0;
}
int wg_bridge_climb(wg_engine_bridge*b,eng_state*st,int s,int to){
    if(!b||!st||!valid(s)||!b->bound[s]||b->crossing_cooldown[s]||st->obj[s].partner>=0)return 0;
    int ok=wg_try_climb(&b->body[s],&b->arena,to);
    if(ok){st->obj[s].mover=0;st->obj[s].state=ST_WALK;}
    return ok;
}
int wg_bridge_throw(wg_engine_bridge*b,eng_state*st,int s,int to,wg_impact kind){
    if(!b||!st||!valid(s)||!b->bound[s]||b->crossing_cooldown[s])return 0;
    int ok=wg_try_impact(&b->body[s],&b->arena,to,kind);
    if(ok){st->obj[s].mover=0;st->obj[s].state=ST_REACT;}
    return ok;
}
void wg_bridge_step(wg_engine_bridge*b,eng_state*st){
    if(!b||!st)return;
    for(int i=0;i<ENG_MAX_OBJS;i++){
        if(!b->bound[i])continue;
        wg_actor*a=&b->body[i];eng_obj*o=&st->obj[i];
        int active_before=a->transit;
        wg_tick(a,&b->arena);
        if(active_before&&!a->transit){
            b->crossing_cooldown[i]=8;
            o->state=ST_STAND;
        }else if(b->crossing_cooldown[i]) b->crossing_cooldown[i]--;
        o->x=a->x;o->y=a->y;
    }
}
int wg_bridge_is_foe(const wg_engine_bridge*b,int a,int c){
    return b&&valid(a)&&valid(c)&&a!=c&&b->bound[a]&&b->bound[c]&&b->team[a]!=b->team[c];
}
