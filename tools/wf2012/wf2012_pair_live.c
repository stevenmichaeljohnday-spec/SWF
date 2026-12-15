#include "wf2012_pair_live.h"
#include "wf2012_pair_preview.h"
#include "wf_pair_timeline.h"
#include "wf_source_unity.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int on, attacker, victim, att_id, vic_id;
    int64_t begin;
} pair_live;
static pair_live sessions[ENG_MAX_OBJS];
static const unsigned back_att[14]={640,640,641,641,642,642,643,643,644,644,645,645,646,646};
static const unsigned back_vic[12]={647,647,648,648,649,649,650,650,651,651,652,652};
static const uint16_t back_phase[6]={9,9,13,21,13,20}; /* observed native 1991 0x2c */
static const wf_pair_timeline back_clock={back_phase,6};

static int enabled(void){
    const char *e=getenv("WF2012_PAIR_LIVE"), *lab=getenv("WF2012_LAB_ENABLE");
    return e && !strcmp(e,"backbreaker") && lab && !strcmp(lab,"1");
}
void wf2012_pair_live_reset(void){memset(sessions,0,sizeof sessions);}
static int valid(const eng_state *st,const pair_live *session){
    if(!session->on)return 0;
    if(session->attacker<0||session->attacker>=ENG_MAX_OBJS||
       session->victim<0||session->victim>=ENG_MAX_OBJS)return 0;
    const eng_obj *a=&st->obj[session->attacker], *v=&st->obj[session->victim];
    if(!a->active||!v->active||a->partner!=session->victim||
       a->wrestler!=session->att_id||
       v->wrestler!=session->vic_id||a->result||v->result)return 0;
    if((a->state & 0xffu)!=ST_MOVE || (a->move_id & 0xffu)!=0x2cu)return 0;
    if(st->frame<session->begin)return 0;
    return 1;
}
/* Keep independent presentation sessions per native attacker. A source overlay
 * may not claim an actor already participating in another active pair. */
static int occupied(int index){
    for(int k=0;k<ENG_MAX_OBJS;k++)
        if(sessions[k].on && (sessions[k].attacker==index||sessions[k].victim==index))
            return 1;
    return 0;
}
void wf2012_pair_live_observe(const eng_state *st){
    if(!st||!enabled()||eng_rumble_armed()){
        wf2012_pair_live_reset();
        return;
    }
    for(int k=0;k<ENG_MAX_OBJS;k++)
        if(sessions[k].on&&!valid(st,&sessions[k]))
            memset(&sessions[k],0,sizeof sessions[k]);
    for(int i=0;i<ENG_MAX_OBJS;i++){
        if(occupied(i))continue;
        const eng_obj *a=&st->obj[i];
        if(!a->active||(a->state&0xffu)!=ST_MOVE||
           (a->move_id&0xffu)!=0x2cu||a->result)continue;
        int j=a->partner;
        if(j<0||j>=ENG_MAX_OBJS||j==i||occupied(j))continue;
        const eng_obj *victim=&st->obj[j];
        if(!victim->active||victim->result||
           a->wrestler<12||a->wrestler>=76||
           victim->wrestler<12||victim->wrestler>=76||
           !(wf2012_pair_native_role_mask[a->wrestler]&1u)||
           !(wf2012_pair_native_role_mask[victim->wrestler]&2u))continue;
        sessions[i]=(pair_live){1,i,j,a->wrestler,victim->wrestler,st->frame};
        if(getenv("WF2012_PAIR_PROBE"))
            fprintf(stderr,"WF2012_LIVE_PAIR begin=%lld attacker=%d victim=%d move=0x2c mechanics=native\n",
                (long long)st->frame,a->wrestler,victim->wrestler);
    }
}
int wf2012_pair_live_pose(const eng_state *st,int idx,unsigned *pose,
                          int *anchor_obj,int *offset_x){
    if(!st||!pose||!anchor_obj||!offset_x||!enabled()||
       idx<0||idx>=ENG_MAX_OBJS)return 0;
    const pair_live *session=NULL;
    for(int k=0;k<ENG_MAX_OBJS;k++)
        if(sessions[k].on && valid(st,&sessions[k]) &&
           (idx==sessions[k].attacker||idx==sessions[k].victim)){
            session=&sessions[k];
            break;
        }
    if(!session)return 0;
    const eng_obj *a=&st->obj[session->attacker];
    /* Retain the recovered 2012 role-availability gate, native move state,
     * native impact/recovery handoff and observed 1991 countdown. Per-actor
     * poses are independently addressable; timings remain provisional. */
    if(idx==session->victim &&
       (st->obj[session->victim].state&0xffu)!=ST_HELD)return 0;
    /* Donor art is presentation only. Exact wrestler + native move + role;
     * no role or identity substitutions; original combat state stays native. */
    const wf_unity_binding bindings[2]={
        {(uint16_t)session->att_id,0x2c,1,WF_SOURCE_WF2012,41,0,640,646,WF_UNITY_POSES_VERIFIED},
        {(uint16_t)session->vic_id,0x2c,2,WF_SOURCE_WF2012,41,60,647,652,WF_UNITY_POSES_VERIFIED}
    };
    const wf_pair_actor_clip raw[2]={
        {(uint16_t)session->att_id,1,back_att,14,0,0,0,14},
        {(uint16_t)session->vic_id,2,back_vic,12,0,0,0,14}
    };
    unsigned role=idx==session->attacker?1u:2u;
    unsigned wrestler=(unsigned)(idx==session->attacker?session->att_id:session->vic_id);
    const wf_unity_binding *binding=0;
    const wf_pair_actor_clip *clip=0;
    wf_pair_actor_clip prepared;
    wf_pair_sample sample;
    if(wf_unity_lookup(bindings,2,wrestler,0x2c,role,&binding)!=WF_UNITY_OK||
       wf_pair_find_clip(raw,2,wrestler,role,&clip)!=WF_PAIR_OK||
       wf_unity_prepare_clip(binding,clip,&prepared)!=WF_UNITY_OK||
       wf_pair_sample_native(&back_clock,&prepared,a->frame&0xffu,a->count,&sample)!=WF_PAIR_OK)
        return 0;
    *pose=sample.pose;
    *anchor_obj=idx==session->attacker?idx:session->attacker;
    *offset_x=sample.offset_x;
    return 1;
}
