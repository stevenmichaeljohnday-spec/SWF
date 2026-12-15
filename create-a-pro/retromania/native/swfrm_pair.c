#include "swfrm_pair.h"
#include <stdint.h>
#include <limits.h>
static int source_ok(const swfrm_bank *bank,const swfrm_clip *c){
 if(!bank||!c||!c->frame_count||!bank->frames||c->actor_id>=bank->actors)return 0;
 for(uint32_t i=0;i<c->frame_count;i++)
  if(!swfrm_find(bank,c->actor_id,c->sprite_id,(uint16_t)i))return 0;
 if(c->frame_count<UINT16_MAX&&swfrm_find(bank,c->actor_id,c->sprite_id,c->frame_count))return 0;
 return 1;
}
int swfrm_pair_preview_validate(const swfrm_bank *bank,const swfrm_pair *p){
 if(!p||!bank||p->attacker.actor_id==p->receiver.actor_id||
    !p->source_name_correspondence||
    !p->attacker.frame_count||p->attacker.frame_count!=p->receiver.frame_count||
    !source_ok(bank,&p->attacker)||!source_ok(bank,&p->receiver))return -1;
 return 0;
}
int swfrm_pair_preview_at_ordinal(const swfrm_bank *bank,const swfrm_pair *p,
 uint16_t ordinal,uint16_t *a,uint16_t *b){
 if(!a||!b||swfrm_pair_preview_validate(bank,p)||ordinal>=p->attacker.frame_count)return -1;
 *a=ordinal;*b=ordinal;return 0;
}
static int tick_proof(const swfrm_clip *c,uint64_t *total){
 if(!c->durations_ticks||!c->frame_count)return 0;
 uint64_t n=0;
 for(uint32_t i=0;i<c->frame_count;i++){
  if(!c->durations_ticks[i])return 0;
  n+=c->durations_ticks[i];
  if(n>UINT32_MAX)return 0;
 }
 *total=n;return 1;
}
int swfrm_pair_gameplay_validate(const swfrm_bank *bank,const swfrm_pair *p){
 uint64_t a_total=0,b_total=0;
 if(!p||!bank||p->attacker.actor_id==p->receiver.actor_id||
   !p->source_name_correspondence||!p->animator_pair_reviewed||
   !p->source_timing_authenticated||!p->source_contact_authenticated||
   !p->move_library_binding_authenticated||!p->universal_move_id||
   p->attacker.native_event_id!=p->universal_move_id||
   p->receiver.native_event_id!=p->universal_move_id||
   !p->attacker.timing_verified||!p->receiver.timing_verified||
   !p->attacker.move_verified||!p->receiver.move_verified||
   !p->attacker.paired_art_verified||!p->receiver.paired_art_verified||
   !source_ok(bank,&p->attacker)||!source_ok(bank,&p->receiver)||
   !tick_proof(&p->attacker,&a_total)||!tick_proof(&p->receiver,&b_total)||
   a_total!=b_total)return -1;
 return 0;
}
static uint16_t tick_find(const swfrm_clip *c,uint32_t tick){
 uint32_t acc=0;
 for(uint32_t i=0;i<c->frame_count;i++){
  acc+=(uint32_t)c->durations_ticks[i];
  if(tick<acc)return (uint16_t)i;
 }
 return UINT16_MAX;
}
int swfrm_pair_gameplay_at_tick(const swfrm_bank *bank,const swfrm_pair *p,
 uint32_t tick,uint16_t *a,uint16_t *b){
 if(!a||!b||swfrm_pair_gameplay_validate(bank,p))return -1;
 uint16_t na=tick_find(&p->attacker,tick),nb=tick_find(&p->receiver,tick);
 if(na==UINT16_MAX||nb==UINT16_MAX)return -1;
 *a=na;*b=nb;return 0;
}
