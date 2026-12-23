#include "swfrm_effect_dispatch.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#define RGBA_BYTES ((size_t)SWFRM_STAGE_W*SWFRM_STAGE_H*4u)
static int valid_authority(const swfrm_effect_authority *a,const swfrm_pair *p){
 return a&&p&&a->universal_move_id&&a->universal_move_id==p->universal_move_id&&
 a->attacker_actor==p->attacker.actor_id&&a->receiver_actor==p->receiver.actor_id&&
 a->attacker_actor!=a->receiver_actor&&a->impact_damage<=SWFRM_EFFECT_MAX_DAMAGE&&
 a->stun_steps<=SWFRM_EFFECT_MAX_STUN&&a->event_identity_reviewed==1&&
 a->impact_model_reviewed==1&&a->lifecycle_reviewed==1;
}
int swfrm_effect_init(swfrm_effect_runtime *out,const swfrm_bank *bank,
 const swfrm_stage_actor *actors,size_t count){
 if(!out)return SWFRM_EFFECT_BAD;
 swfrm_effect_runtime tmp={0};
 if(swfrm_coord_init(&tmp.coordinator,bank,actors,count))return SWFRM_EFFECT_UNVERIFIED;
 for(size_t i=0;i<count;i++){
  tmp.actors[i].actor_id=actors[i].actor_id;
  tmp.actors[i].health=SWFRM_EFFECT_MAX_HEALTH;
 }
 *out=tmp;return SWFRM_EFFECT_OK;
}
int swfrm_effect_start(swfrm_effect_runtime *runtime,
 const swfrm_pair *pair,const swfrm_pair_sync_proof *proof,
 uint8_t attacker_slot,uint8_t receiver_slot,
 const swfrm_effect_authority *authority){
 if(!runtime||!pair||!proof||!runtime->coordinator.bank||
 attacker_slot>=runtime->coordinator.actor_count||
 receiver_slot>=runtime->coordinator.actor_count||
 attacker_slot==receiver_slot)return SWFRM_EFFECT_BAD;
 if(!valid_authority(authority,pair))return SWFRM_EFFECT_UNVERIFIED;
 swfrm_effect_runtime tmp=*runtime;
 int rc=swfrm_coord_start(&tmp.coordinator,pair,proof,attacker_slot,receiver_slot);
 if(rc)return SWFRM_EFFECT_UNVERIFIED;
 size_t slot=SWFRM_COORD_MAX_ACTIONS;
 for(size_t i=0;i<SWFRM_COORD_MAX_ACTIONS;i++)
  if(!runtime->coordinator.actions[i].active&&tmp.coordinator.actions[i].active){
   if(slot!=SWFRM_COORD_MAX_ACTIONS)return SWFRM_EFFECT_BAD;
   slot=i;
  }
 if(slot==SWFRM_COORD_MAX_ACTIONS)return SWFRM_EFFECT_BAD;
 tmp.active_authorities[slot]=*authority;
 tmp.authority_present[slot]=1;
 *runtime=tmp;return SWFRM_EFFECT_OK;
}
static int locate(const swfrm_effect_runtime *runtime,uint16_t actor){
 int found=-1;
 for(size_t i=0;i<runtime->coordinator.actor_count;i++)
  if(runtime->actors[i].actor_id==actor){
   if(found!=-1)return -1;
   found=(int)i;
  }
 return found;
}
int swfrm_effect_step(swfrm_effect_runtime *runtime,
 const uint8_t *background,size_t background_bytes,
 uint8_t *destination,size_t destination_bytes,
 swfrm_stage_diagnostics *diagnostics,size_t diagnostics_capacity,
 swfrm_effect_sample *sample){
 if(!runtime||!runtime->coordinator.bank||!destination||
 destination_bytes!=RGBA_BYTES||!diagnostics||!sample||
 diagnostics_capacity<runtime->coordinator.actor_count)return SWFRM_EFFECT_BAD;
 /* A live action must retain the same approved move/actors/effect contract
  * on every game step, not only on the eventual impact frame. */
 for(size_t i=0;i<SWFRM_COORD_MAX_ACTIONS;i++){
  const swfrm_coord_action *action=&runtime->coordinator.actions[i];
  if(action->active){
   if(!runtime->authority_present[i]||
      !valid_authority(&runtime->active_authorities[i],&action->session.pair))
     return SWFRM_EFFECT_UNVERIFIED;
  }else if(runtime->authority_present[i])return SWFRM_EFFECT_UNVERIFIED;
 }
 swfrm_effect_runtime next=*runtime;
 swfrm_effect_sample generated={0};
 swfrm_stage_diagnostics dg[SWFRM_COORD_MAX_ACTORS]={{0}};
 uint8_t *scratch=malloc(RGBA_BYTES);
 if(!scratch)return SWFRM_EFFECT_RENDER_FAILED;
 int rc=swfrm_coord_step(&next.coordinator,background,background_bytes,
   scratch,RGBA_BYTES,dg,SWFRM_COORD_MAX_ACTORS,&generated.stage);
 if(rc){free(scratch);return SWFRM_EFFECT_RENDER_FAILED;}
 for(size_t i=0;i<next.coordinator.actor_count;i++){
  if(next.actors[i].stun_remaining)next.actors[i].stun_remaining--;
 }
 for(size_t i=0;i<generated.stage.event_count;i++){
  const swfrm_coord_event *e=&generated.stage.events[i];
  if(e->action_slot>=SWFRM_COORD_MAX_ACTIONS||
   !next.authority_present[e->action_slot]){free(scratch);return SWFRM_EFFECT_UNVERIFIED;}
  const swfrm_effect_authority *auth=&next.active_authorities[e->action_slot];
  if(e->universal_move_id!=auth->universal_move_id||
    e->attacker_actor!=auth->attacker_actor||
    e->receiver_actor!=auth->receiver_actor){free(scratch);return SWFRM_EFFECT_UNVERIFIED;}
  int attacker=locate(&next,e->attacker_actor),receiver=locate(&next,e->receiver_actor);
  if(attacker<0||receiver<0||attacker==receiver){free(scratch);return SWFRM_EFFECT_UNVERIFIED;}
  swfrm_effect_actor *victim=&next.actors[receiver];
  if(e->kind==SWFRM_EVENT_CONTACT){
   unsigned damage=auth->impact_damage;
   victim->health=(uint16_t)(damage>=victim->health?0u:victim->health-damage);
   if(victim->stun_remaining<auth->stun_steps)victim->stun_remaining=auth->stun_steps;
   if(victim->impacts_received==UINT32_MAX){free(scratch);return SWFRM_EFFECT_UNVERIFIED;}
   victim->impacts_received++;
   generated.health_changed[receiver]=(uint8_t)(damage!=0);
  }else if(e->kind==SWFRM_EVENT_RELEASE){
   if(victim->releases_received==UINT32_MAX){free(scratch);return SWFRM_EFFECT_UNVERIFIED;}
   victim->releases_received++;
  }else if(e->kind==SWFRM_EVENT_RECOVERY){
   if(victim->recoveries_received==UINT32_MAX){free(scratch);return SWFRM_EFFECT_UNVERIFIED;}
   victim->recoveries_received++;
  }else{free(scratch);return SWFRM_EFFECT_UNVERIFIED;}
 }
 for(size_t i=0;i<SWFRM_COORD_MAX_ACTIONS;i++)
  if(!next.coordinator.actions[i].active){
   next.authority_present[i]=0;
   memset(&next.active_authorities[i],0,sizeof next.active_authorities[i]);
  }
 for(size_t i=0;i<next.coordinator.actor_count;i++){
  generated.health_after[i]=next.actors[i].health;
  generated.stun_after[i]=next.actors[i].stun_remaining;
 }
 memcpy(destination,scratch,RGBA_BYTES);
 memcpy(diagnostics,dg,next.coordinator.actor_count*sizeof dg[0]);
 *sample=generated;
 *runtime=next;
 free(scratch);
 return SWFRM_EFFECT_OK;
}
