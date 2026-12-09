#include "wg_engine_bridge.h"
#include "wg_team_policy.h"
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

/* Compact native-object snapshot used by the general WarGames ally policy. */
static wg_combatant wg_snapshot(const wg_engine_bridge*b,const eng_state*st,int i){
    const eng_obj*o=&st->obj[i];const wg_actor*a=&b->body[i];
    wg_combatant v={0};
    v.x=o->x;v.y=o->y;v.active=(uint8_t)(b->bound[i]&&o->active);
    v.team=b->team[i];v.ring=a->ring;
    v.queued=(uint8_t)((o->st_flags&SF_QUEUED)!=0);
    v.eliminated=(uint8_t)((o->st_flags&SF_ELIMINATED)!=0);
    v.transferring=(uint8_t)(a->transit!=0);
    v.apron=(uint8_t)(o->apron!=0);
    return v;
}
int wg_bridge_can_contact(const wg_engine_bridge*b,const eng_state*st,int a,int c){
    if(!b||!st||!valid(a)||!valid(c)||a==c)return 0;
    wg_combatant first=wg_snapshot(b,st,a),other=wg_snapshot(b,st,c);
    return wg_can_fight(&first,&other);
}
int wg_bridge_find_target(const wg_engine_bridge*b,const eng_state*st,int slot){
    if(!b||!st||!valid(slot)||!b->bound[slot])return -1;
    wg_combatant actors[ENG_MAX_OBJS];
    for(int i=0;i<ENG_MAX_OBJS;i++)actors[i]=wg_snapshot(b,st,i);
    return wg_choose_opponent(actors,ENG_MAX_OBJS,slot);
}
void wg_bridge_retarget(wg_engine_bridge*b,eng_state*st){
    if(!b||!st)return;
    for(int i=0;i<ENG_MAX_OBJS;i++)if(b->bound[i]&&st->obj[i].active)
        st->obj[i].opp=wg_bridge_find_target(b,st,i);
}
int wg_bridge_camera_x(const wg_engine_bridge*b,const eng_state*st,int focus,int camera,int view_w,int step){
    if(!b||!st||!valid(focus)||!b->bound[focus]||view_w<=0)return camera;
    int target=(st->obj[focus].x>>16)-view_w/2;
    int max_x=b->arena.world_w-view_w;
    if(max_x<0)max_x=0;
    if(target<0)target=0;else if(target>max_x)target=max_x;
    if(step<0)step=0;
    if(target>camera+step)return camera+step;
    if(target<camera-step)return camera-step;
    return target;
}
