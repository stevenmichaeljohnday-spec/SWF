#include "swfrm_live_engine_bridge.h"
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#define SWFRM_LIVE_RGBA_BYTES ((size_t)SWFRM_STAGE_W*SWFRM_STAGE_H*4u)

/* Built only against the actual user-supplied CP125 native/src/engine.h.
 * A lightweight CI projection may compile the algorithm, but MUST NOT claim
 * the production eng_state ABI unless these original offsets all match. */
#if defined(SWFRM_REQUIRE_GOLDEN_ABI)
_Static_assert(sizeof(eng_state)==4568u,"CP125 eng_state layout drift");
_Static_assert(sizeof(eng_obj)==296u,"CP125 eng_obj stride drift");
_Static_assert(offsetof(eng_state,obj)==36u,"CP125 eng_state obj offset drift");
_Static_assert(offsetof(eng_state,scene)==24u,"CP125 scene offset drift");
_Static_assert(offsetof(eng_state,rumble_phase)==4052u,"CP125 rumble offset drift");
_Static_assert(offsetof(eng_obj,wrestler)==4u,"CP125 wrestler offset drift");
_Static_assert(offsetof(eng_obj,hp)==90u,"CP125 HP offset drift");
_Static_assert(offsetof(eng_obj,state)==32u,"CP125 state offset drift");
_Static_assert(offsetof(eng_obj,frame)==36u,"CP125 animation frame offset drift");
#endif

static int is_safe_ring(const eng_state *st){
 /* Scene zero is the original in-ring gameplay scene. Do not allow
  * intros, campaign scene switches, or active rumble state. */
 return st && st->scene==0 && st->intro==0 && st->rumble_phase==0 &&
        st->rumble_pending==0;
}
static int binding_ok(const eng_state *st,const swfrm_live_binding *b){
 if(!st||!b||b->native_slot>=ENG_MAX_OBJS)return 0;
 const eng_obj *o=&st->obj[b->native_slot];
 return o->active && o->wrestler==b->native_wrestler_id &&
        !(o->st_flags & SF_ELIMINATED);
}
static int find_binding(const swfrm_live_bridge *bridge,uint16_t source,
 uint8_t *native_slot){
 for(size_t i=0;i<bridge->count;i++){
  if(bridge->bind[i].source_actor_id==source){
   *native_slot=bridge->bind[i].native_slot;return 0;
  }
 }
 return -1;
}
int swfrm_live_bridge_init(swfrm_live_bridge *out,
 const eng_state *actual,const swfrm_effect_runtime *shadow,
 const swfrm_live_binding *bindings,size_t count,int opt_in){
 if(!out||!actual||!shadow||!bindings||!opt_in||
    count==0||count>SWFRM_COORD_MAX_ACTORS||
    count!=shadow->coordinator.actor_count||
    actual->frame<0||!is_safe_ring(actual))return SWFRM_LIVE_BAD;
 swfrm_live_bridge tmp={0};
 if(swfrm_engine_clock_init(&tmp.clock,shadow))return SWFRM_LIVE_UNVERIFIED;
 for(size_t i=0;i<count;i++){
  const swfrm_live_binding *b=&bindings[i];
  if(!binding_ok(actual,b)||
     b->source_actor_id!=shadow->coordinator.actors[i].actor_id)
    return SWFRM_LIVE_UNVERIFIED;
  for(size_t j=0;j<i;j++)
   if(b->native_slot==bindings[j].native_slot||
      b->source_actor_id==bindings[j].source_actor_id)return SWFRM_LIVE_BAD;
 }
 tmp.shadow=*shadow;
 memcpy(tmp.bind,bindings,count*sizeof(bindings[0]));
 tmp.count=count;tmp.last_native_frame=actual->frame;tmp.enabled=1;
 *out=tmp;return SWFRM_LIVE_OK;
}
int swfrm_live_bridge_observe(swfrm_live_bridge *bridge,
 const eng_state *before,const eng_state *after,
 const uint8_t *bg,size_t bg_bytes,
 uint8_t *dst,size_t dst_bytes,
 swfrm_stage_diagnostics *diag,size_t diag_cap,
 swfrm_live_observation *observation){
 if(!bridge||!bridge->enabled||!before||!after||!dst||!diag||!observation||
    bridge->count==0||bridge->count>SWFRM_COORD_MAX_ACTORS||
    !is_safe_ring(before)||!is_safe_ring(after))return SWFRM_LIVE_UNSAFE_SCENE;
 if(before->frame==INT64_MAX||before->frame!=bridge->last_native_frame||
    after->frame!=before->frame+1 || diag_cap<bridge->count||
    dst_bytes!=SWFRM_LIVE_RGBA_BYTES)return SWFRM_LIVE_BAD;
 swfrm_live_observation output={.native_frame=after->frame};
 for(size_t i=0;i<bridge->count;i++){
  const swfrm_live_binding *b=&bridge->bind[i];
  if(!binding_ok(before,b)||!binding_ok(after,b))return SWFRM_LIVE_UNVERIFIED;
  const eng_obj *old=&before->obj[b->native_slot],*now=&after->obj[b->native_slot];
  output.actors[i]=(swfrm_live_actor_snapshot){
   .native_slot=b->native_slot,.source_actor_id=b->source_actor_id,
   .native_health_before=old->hp,.native_health_after=now->hp,
   .native_state=now->state,.native_anim_frame=now->frame,
   .native_x=now->x,.native_y=now->y,.native_z=now->z,
   .source_health_before=bridge->shadow.actors[i].health};
 }
 swfrm_engine_clock next_clock=bridge->clock;
 swfrm_effect_runtime next_shadow=bridge->shadow;
 swfrm_engine_tick tick={0};
 uint8_t *preview=malloc(SWFRM_LIVE_RGBA_BYTES);
 if(!preview)return SWFRM_LIVE_RENDER_FAILED;
 swfrm_stage_diagnostics dg[SWFRM_COORD_MAX_ACTORS]={{0}};
 int rc=swfrm_engine_clock_step(&next_clock,&next_shadow,
   bg,bg_bytes,preview,SWFRM_LIVE_RGBA_BYTES,dg,SWFRM_COORD_MAX_ACTORS,&tick);
 if(rc){free(preview);return rc==SWFRM_CLOCK_RENDER_FAILED?SWFRM_LIVE_RENDER_FAILED:
    SWFRM_LIVE_UNVERIFIED;}
 if(tick.event_count>SWFRM_LIVE_MAX_EVENTS){free(preview);return SWFRM_LIVE_UNVERIFIED;}
 for(size_t j=0;j<tick.event_count;j++){
  const swfrm_coord_event *e=&tick.events[j];uint8_t a=0,b=0;
  if(find_binding(bridge,e->attacker_actor,&a)||
     find_binding(bridge,e->receiver_actor,&b)){free(preview);return SWFRM_LIVE_UNVERIFIED;}
  output.events[j]=(swfrm_live_event){.source_step=e->game_step,
   .universal_move_id=e->universal_move_id,
   .native_attacker_slot=a,.native_receiver_slot=b,.kind=e->kind};
 }
 output.source_steps=tick.source_steps_advanced;output.event_count=tick.event_count;
 for(size_t i=0;i<bridge->count;i++){
  uint16_t prior=output.actors[i].source_health_before;
  uint16_t current=next_shadow.actors[i].health;
  if(current>prior){free(preview);return SWFRM_LIVE_UNVERIFIED;}
  output.actors[i].source_health_after=current;
  output.actors[i].proposed_shadow_damage=(uint16_t)(prior-current);
 }
 memcpy(dst,preview,SWFRM_LIVE_RGBA_BYTES);
 memcpy(diag,dg,bridge->count*sizeof dg[0]);
 free(preview);
 bridge->clock=next_clock;bridge->shadow=next_shadow;
 bridge->last_native_frame=after->frame;
 *observation=output;
 return SWFRM_LIVE_OK;
}
