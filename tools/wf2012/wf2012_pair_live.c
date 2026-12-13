#include "wf2012_pair_live.h"
#include "wf2012_pair_preview.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int on, attacker, victim, att_id, vic_id;
    int64_t begin;
} pair_live;
static pair_live session;
static const unsigned back_att[14]={640,640,641,641,642,642,643,643,644,644,645,645,646,646};
static const unsigned back_vic[12]={647,647,648,648,649,649,650,650,651,651,652,652};

static int enabled(void){
    const char *e=getenv("WF2012_PAIR_LIVE"), *lab=getenv("WF2012_LAB_ENABLE");
    return e && !strcmp(e,"backbreaker") && lab && !strcmp(lab,"1");
}
void wf2012_pair_live_reset(void){memset(&session,0,sizeof session);}
static int valid(const eng_state *st){
    if(!session.on)return 0;
    if(session.attacker<0||session.attacker>=ENG_MAX_OBJS||
       session.victim<0||session.victim>=ENG_MAX_OBJS)return 0;
    const eng_obj *a=&st->obj[session.attacker], *v=&st->obj[session.victim];
    if(!a->active||!v->active||a->wrestler!=session.att_id||
       v->wrestler!=session.vic_id||a->result||v->result)return 0;
    if((a->state & 0xffu)!=ST_MOVE || (a->move_id & 0xffu)!=0x2cu)return 0;
    if(st->frame<session.begin)return 0;
    return 1;
}
void wf2012_pair_live_observe(const eng_state *st){
    if(!st||!enabled()||eng_rumble_armed()){session.on=0;return;}
    if(session.on && !valid(st))session.on=0;
    if(session.on)return;
    for(int i=0;i<ENG_MAX_OBJS;i++){
        const eng_obj *a=&st->obj[i];
        if(!a->active || (a->state&0xffu)!=ST_MOVE ||
           (a->move_id&0xffu)!=0x2cu || a->result)continue;
        int j=a->partner;
        if(j<0||j>=ENG_MAX_OBJS||j==i)continue;
        const eng_obj *v=&st->obj[j];
        if(!v->active||v->result||a->wrestler<12||a->wrestler>=76||
           v->wrestler<12||v->wrestler>=76||
           !(wf2012_pair_native_role_mask[a->wrestler]&1u)||
           !(wf2012_pair_native_role_mask[v->wrestler]&2u))continue;
        session=(pair_live){1,i,j,a->wrestler,v->wrestler,st->frame};
        if(getenv("WF2012_PAIR_PROBE"))
            fprintf(stderr,"WF2012_LIVE_PAIR begin=%lld attacker=%d victim=%d move=0x2c mechanics=native\n",
                (long long)st->frame,a->wrestler,v->wrestler);
        break;
    }
}
int wf2012_pair_live_pose(const eng_state *st,int idx,unsigned *pose,
                          int *anchor_obj,int *offset_x){
    if(!st||!pose||!anchor_obj||!offset_x||!enabled()||!valid(st)||
       (idx!=session.attacker&&idx!=session.victim))return 0;
    /* Use the original native handler's cell and countdown, rather than a
     * global preview clock. This phase map is still a provisional timing
     * adapter; the 2012 engine's true timing has not been recovered. */
    const eng_obj *a=&st->obj[session.attacker];
    unsigned phase=a->frame&0xffu;
    static const unsigned duration[6]={9,9,13,21,13,20}; /* observed 1991 0x2C cell durations */
    if(phase>=6u)return 0;
    unsigned elapsed=0;
    for(unsigned q=0;q<phase;q++)elapsed+=duration[q];
    unsigned left=a->count;
    if(left>duration[phase])left=duration[phase];
    elapsed+=duration[phase]-left;
    unsigned ordinal=elapsed*14u/85u;
    if(ordinal>13u)ordinal=13u;
    if(idx==session.attacker){*pose=back_att[ordinal];*anchor_obj=idx;*offset_x=0;}
    else{
         /* At the stock 1991 impact, let the genuine native victim reaction
          * draw rather than obscure it with a source pose. */
         if((st->obj[session.victim].state&0xffu)!=ST_HELD)return 0;
         *pose=back_vic[wf2012_pair_victim_index((int)ordinal)];
         *anchor_obj=session.attacker;*offset_x=25; /* source 60 at 41%; provisional */}
    return 1;
}
