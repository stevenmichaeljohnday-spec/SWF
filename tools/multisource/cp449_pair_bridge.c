#include "cp449_pair_bridge.h"
#include <limits.h>
#include <string.h>
static uint32_t resample(uint32_t f,uint32_t duration,uint32_t n) {
 if(duration<2||n<2)return 0;
 return (uint32_t)(((uint64_t)f*(n-1u)+(duration-1u)/2u)/(duration-1u));
}
int swf_pair_build(const wf_sa_library *lib,uint32_t attacker_actor,
 uint32_t animation,uint32_t victim_actor,int require_reciprocal,
 swf_pair_plan *out){
 int32_t victim_animation;
 if(!lib||!lib->clip||!lib->actor||!lib->sprite||!out||
    attacker_actor>=lib->actors||victim_actor>=lib->actors||
    attacker_actor==victim_actor||animation>=lib->clips)return SWF_PAIR_INVALID;
 victim_animation=lib->clip[animation].source_opponent_id;
 if(victim_animation<0||(uint32_t)victim_animation>=lib->clips)
  return SWF_PAIR_UNAVAILABLE;
 const wf_sa_clip *att=&lib->clip[animation],*vic=&lib->clip[victim_animation];
 if(!att->frame_count||!vic->frame_count||
    att->frame_count>WF_SA_MAX_FRAME||vic->frame_count>WF_SA_MAX_FRAME)
  return SWF_PAIR_INVALID;
 swf_pair_plan plan={0};
 plan.attacker_actor=attacker_actor;plan.victim_actor=victim_actor;
 plan.attacker_animation=animation;
 plan.victim_animation=(uint32_t)victim_animation;
 plan.attacker_frames=att->frame_count;plan.victim_frames=vic->frame_count;
 plan.timeline_frames=plan.attacker_frames>plan.victim_frames?
                       plan.attacker_frames:plan.victim_frames;
 plan.reciprocal=(uint8_t)(vic->source_opponent_id==(int32_t)animation);
 plan.unequal_length=(uint8_t)(att->frame_count!=vic->frame_count);
 if(require_reciprocal&&!plan.reciprocal)return SWF_PAIR_UNAVAILABLE;
 *out=plan;return SWF_PAIR_OK;
}
int swf_pair_sample(const wf_sa_library *lib,const swf_pair_plan *plan,
 uint32_t frame,swf_pair_frame *out){
 wf_sa_sample att,vic;
 if(!lib||!lib->clip||!lib->actor||!lib->sprite||!plan||!out||
    plan->attacker_actor>=lib->actors||plan->victim_actor>=lib->actors||
    plan->attacker_actor==plan->victim_actor||
    plan->attacker_animation>=lib->clips||plan->victim_animation>=lib->clips||
    lib->clip[plan->attacker_animation].source_opponent_id!=(int32_t)plan->victim_animation||
    lib->clip[plan->attacker_animation].frame_count!=plan->attacker_frames||
    lib->clip[plan->victim_animation].frame_count!=plan->victim_frames||
    !plan->timeline_frames||frame>=plan->timeline_frames||
    plan->timeline_frames>WF_SA_MAX_FRAME||
    plan->attacker_frames<1||plan->victim_frames<1||
    plan->attacker_frames>plan->timeline_frames||
    plan->victim_frames>plan->timeline_frames||
    plan->timeline_frames!=(plan->attacker_frames>plan->victim_frames?
      plan->attacker_frames:plan->victim_frames))return SWF_PAIR_INVALID;
 uint32_t ao=resample(frame,plan->timeline_frames,plan->attacker_frames);
 uint32_t vo=resample(frame,plan->timeline_frames,plan->victim_frames);
 int ar=wf_sa_sample_at(lib,plan->attacker_actor,plan->attacker_animation,ao,&att);
 int vr=wf_sa_sample_at(lib,plan->victim_actor,plan->victim_animation,vo,&vic);
 if(ar==WF_SA_PLACEHOLDER||vr==WF_SA_PLACEHOLDER)return SWF_PAIR_PLACEHOLDER;
 if(ar!=WF_SA_OK||vr!=WF_SA_OK)return SWF_PAIR_UNAVAILABLE;
 swf_pair_frame sample={0};
 sample.timeline_frame=frame;sample.attacker_ordinal=ao;sample.victim_ordinal=vo;
 sample.attacker=att;sample.victim=vic;sample.source_only=1;
 *out=sample;return SWF_PAIR_OK;
}
static int geometry_for_sample(const swf_geometry_profile *p,
 const wf_sa_sample *s,swf_point base,swf_transformed_pose *out){
 swf_pose pose;
 swf_point mapped;
 if(!swf_geometry_valid(p)||p->source_year!=2012||p->source_percent!=41 ||
    !s->width41||!s->height41)return -1;
 /* CP443 source scaled offsets are the explicit sprite anchors.
  * The CP444 compositor locates images at screen_x - scaled_x. */
 pose=(swf_pose){0,0,s->width41,s->height41,{s->scaled_x,s->scaled_y}};
 if(swf_geometry_point(p,&pose,(swf_point){0,0},base,&mapped))return -1;
 if(swf_geometry_pose(p,&pose,base,out))return -1;
 return 0;
}
int swf_pair_preview_poses(const swf_pair_frame *frame,
 const swf_geometry_profile *ap,const swf_geometry_profile *vp,
 swf_point a_origin,swf_point v_origin,swf_pair_poses *out){
 swf_pair_poses pair={0};
 if(!frame||!out||!frame->source_only ||
    geometry_for_sample(ap,&frame->attacker,a_origin,&pair.attacker)||
    geometry_for_sample(vp,&frame->victim,v_origin,&pair.victim))
   return SWF_PAIR_INVALID;
 pair.source_only=1;*out=pair;return SWF_PAIR_OK;
}
int swf_pair_native_gate(const swf_pair_plan *plan,
 const swf_move_event *event){
 if(!plan||!plan->reciprocal||!event)return SWF_PAIR_NOT_CERTIFIED;
 if(event->source_actor_id!=(plan->attacker_actor+1u)||
    event->source_animation_id!=plan->attacker_animation||
    event->active_frame_count!=plan->timeline_frames||
    swf_move_event_validate(event,1)!=0)return SWF_PAIR_NOT_CERTIFIED;
 return SWF_PAIR_OK;
}
