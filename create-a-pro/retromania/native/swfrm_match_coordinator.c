#include "swfrm_match_coordinator.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#define STAGE_BYTES ((size_t)SWFRM_STAGE_W*SWFRM_STAGE_H*4u)

int swfrm_coord_init(swfrm_match_coordinator *out,const swfrm_bank *bank,
 const swfrm_stage_actor *actors,size_t count){
 if(!out||!bank||!bank->frames||!actors||count==0||count>SWFRM_COORD_MAX_ACTORS||
    count>SWFRM_STAGE_MAX_ACTORS)return SWFRM_COORD_BAD;
 for(size_t i=0;i<count;i++){
  if(!actors[i].geometry_approved||!actors[i].geometry.calibration_present||
     !actors[i].original_sheet_png||actors[i].actor_id>=bank->actors||
     !swfrm_find(bank,actors[i].actor_id,actors[i].sprite_id,actors[i].frame_ordinal))
    return SWFRM_COORD_UNVERIFIED;
  for(size_t k=0;k<i;k++)if(actors[k].actor_id==actors[i].actor_id)return SWFRM_COORD_BAD;
 }
 swfrm_match_coordinator tmp={0};
 tmp.bank=bank;tmp.actor_count=count;
 memcpy(tmp.actors,actors,count*sizeof actors[0]);
 *out=tmp;return SWFRM_COORD_OK;
}
int swfrm_coord_start(swfrm_match_coordinator *match,
 const swfrm_pair *pair,const swfrm_pair_sync_proof *proof,
 uint8_t attacker_slot,uint8_t receiver_slot){
 if(!match||!match->bank||!pair||!proof||
    attacker_slot>=match->actor_count||receiver_slot>=match->actor_count||
    attacker_slot==receiver_slot)return SWFRM_COORD_BAD;
 if(match->actors[attacker_slot].actor_id!=pair->attacker.actor_id||
    match->actors[attacker_slot].sprite_id!=pair->attacker.sprite_id||
    match->actors[receiver_slot].actor_id!=pair->receiver.actor_id||
    match->actors[receiver_slot].sprite_id!=pair->receiver.sprite_id)return SWFRM_COORD_UNVERIFIED;
 size_t free_idx=SWFRM_COORD_MAX_ACTIONS;
 for(size_t i=0;i<SWFRM_COORD_MAX_ACTIONS;i++){
  const swfrm_coord_action *a=&match->actions[i];
  if(!a->active){if(free_idx==SWFRM_COORD_MAX_ACTIONS)free_idx=i;continue;}
  if(a->attacker_slot==attacker_slot||a->receiver_slot==attacker_slot||
     a->attacker_slot==receiver_slot||a->receiver_slot==receiver_slot)return SWFRM_COORD_BUSY;
 }
 if(free_idx==SWFRM_COORD_MAX_ACTIONS)return SWFRM_COORD_BUSY;
 swfrm_pair_session session={0};
 if(swfrm_pair_session_start(match->bank,pair,proof,&session))return SWFRM_COORD_UNVERIFIED;
 swfrm_coord_action action={.session=session,.active=1,
 .attacker_slot=attacker_slot,.receiver_slot=receiver_slot};
 match->actions[free_idx]=action;
 return SWFRM_COORD_OK;
}
static int append_event(swfrm_coord_sample *out,const swfrm_coord_action *action,
 uint8_t slot,uint8_t kind,uint32_t step,uint32_t move_id,
 uint16_t attacker,uint16_t receiver){
 if(out->event_count>=SWFRM_COORD_MAX_EVENTS)return -1;
 swfrm_coord_event *e=&out->events[out->event_count++];
 *e=(swfrm_coord_event){.game_step=step,.universal_move_id=move_id,
 .attacker_actor=attacker,.receiver_actor=receiver,.action_slot=slot,.kind=kind};
 (void)action;return 0;
}
int swfrm_coord_step(swfrm_match_coordinator *match,
 const uint8_t *background,size_t background_bytes,
 uint8_t *destination,size_t destination_bytes,
 swfrm_stage_diagnostics *diagnostics,size_t diagnostics_capacity,
 swfrm_coord_sample *sample){
 if(!match||!match->bank||!match->actor_count||
    match->actor_count>SWFRM_COORD_MAX_ACTORS||!destination||
    destination_bytes!=STAGE_BYTES||!diagnostics||
    diagnostics_capacity<match->actor_count||!sample||match->game_step==UINT32_MAX)
  return SWFRM_COORD_BAD;
 swfrm_match_coordinator next=*match;
 swfrm_coord_sample result={.game_step=match->game_step};
 swfrm_stage_actor stage[SWFRM_COORD_MAX_ACTORS]={0};
 swfrm_stage_diagnostics dg[SWFRM_COORD_MAX_ACTORS]={{0}};
 memcpy(stage,next.actors,next.actor_count*sizeof stage[0]);
 for(size_t i=0;i<SWFRM_COORD_MAX_ACTIONS;i++){
  swfrm_coord_action *action=&next.actions[i];
  if(!action->active)continue;
  uint8_t a=action->attacker_slot,b=action->receiver_slot;
  if(a>=next.actor_count||b>=next.actor_count||a==b)return SWFRM_COORD_BAD;
  if(stage[a].actor_id!=action->session.pair.attacker.actor_id||
     stage[b].actor_id!=action->session.pair.receiver.actor_id||
     stage[a].sprite_id!=action->session.pair.attacker.sprite_id||
     stage[b].sprite_id!=action->session.pair.receiver.sprite_id)return SWFRM_COORD_UNVERIFIED;
  swfrm_pair_sample frame={0};
  if(swfrm_pair_session_peek(&action->session,&frame))return SWFRM_COORD_UNVERIFIED;
  stage[a].frame_ordinal=frame.attacker_ordinal;
  stage[b].frame_ordinal=frame.receiver_ordinal;
  result.terminal_holds[a]=frame.attacker_terminal_hold;
  result.terminal_holds[b]=frame.receiver_terminal_hold;
  if(frame.impact_now&&append_event(&result,action,(uint8_t)i,SWFRM_EVENT_CONTACT,
      result.game_step,frame.universal_move_id,stage[a].actor_id,stage[b].actor_id))return SWFRM_COORD_OVERFLOW;
  if(frame.release_now&&append_event(&result,action,(uint8_t)i,SWFRM_EVENT_RELEASE,
      result.game_step,frame.universal_move_id,stage[a].actor_id,stage[b].actor_id))return SWFRM_COORD_OVERFLOW;
  if(frame.recovery_complete&&append_event(&result,action,(uint8_t)i,SWFRM_EVENT_RECOVERY,
      result.game_step,frame.universal_move_id,stage[a].actor_id,stage[b].actor_id))return SWFRM_COORD_OVERFLOW;
 }
 for(size_t i=0;i<next.actor_count;i++)result.ordinals[i]=stage[i].frame_ordinal;
 uint8_t *scratch=malloc(STAGE_BYTES);
 if(!scratch)return SWFRM_COORD_RENDER_ERROR;
 int draw=swfrm_stage_render_diagnostic(next.bank,stage,next.actor_count,
      background,background_bytes,scratch,STAGE_BYTES,dg);
 if(draw){free(scratch);return SWFRM_COORD_RENDER_ERROR;}
 /* Render succeeded: advance all currently active source sessions together. */
 for(size_t i=0;i<SWFRM_COORD_MAX_ACTIONS;i++){
  swfrm_coord_action *action=&next.actions[i];
  if(!action->active)continue;
  swfrm_pair_sample consumed={0};
  if(swfrm_pair_session_advance(&action->session,&consumed)){
    free(scratch);return SWFRM_COORD_UNVERIFIED;
  }
  if(!action->session.active)action->active=0;
 }
 memcpy(next.actors,stage,next.actor_count*sizeof stage[0]);
 next.game_step++;
 for(size_t i=0;i<SWFRM_COORD_MAX_ACTIONS;i++)result.active_action_count+=next.actions[i].active;
 memcpy(destination,scratch,STAGE_BYTES);
 memcpy(diagnostics,dg,next.actor_count*sizeof dg[0]);
 *sample=result;*match=next;
 free(scratch);
 return SWFRM_COORD_OK;
}
