#include "swfrm_pair_session.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#define STAGE_BYTES ((size_t)SWFRM_STAGE_W*SWFRM_STAGE_H*4u)
static int total_ticks(const swfrm_clip *clip,uint32_t *total){
 if(!clip||!total||!clip->durations_ticks||!clip->frame_count)return -1;
 uint64_t n=0;
 for(uint32_t i=0;i<clip->frame_count;i++){
  if(!clip->durations_ticks[i])return -1;
  n+=clip->durations_ticks[i];
  if(n>UINT32_MAX)return -1;
 }
 *total=(uint32_t)n;return 0;
}
static int ordinal_at(const swfrm_clip *clip,uint32_t tick,uint32_t total,
 int authenticated_hold,uint16_t *out,uint8_t *held){
 if(tick>=total){
  if(!authenticated_hold)return -1;
  *out=(uint16_t)(clip->frame_count-1);*held=1;return 0;
 }
 uint32_t t=0;
 for(uint32_t i=0;i<clip->frame_count;i++){
  t+=(uint32_t)clip->durations_ticks[i];
  if(tick<t){*out=(uint16_t)i;*held=0;return 0;}
 }
 return -1;
}
static int pair_sample(const swfrm_pair *p,const swfrm_pair_sync_proof *proof,
 uint32_t tick,swfrm_pair_sample *out){
 uint32_t at=0,rt=0;uint16_t a=0,b=0;uint8_t ha=0,hb=0;
 if(total_ticks(&p->attacker,&at)||total_ticks(&p->receiver,&rt)||
  tick>=proof->end_tick||
  ordinal_at(&p->attacker,tick,at,proof->attacker_terminal_hold_authenticated,&a,&ha)||
  ordinal_at(&p->receiver,tick,rt,proof->receiver_terminal_hold_authenticated,&b,&hb))return -1;
 *out=(swfrm_pair_sample){.tick=tick,.universal_move_id=p->universal_move_id,
  .attacker_ordinal=a,.receiver_ordinal=b,
  .impact_now=(uint8_t)(tick==proof->contact.tick),
  .release_now=(uint8_t)(tick==proof->release.tick),
  .recovery_complete=(uint8_t)(tick+1==proof->end_tick),
  .attacker_terminal_hold=ha,.receiver_terminal_hold=hb};
 return 0;
}
static int valid(const swfrm_bank *bank,const swfrm_pair *p,
 const swfrm_pair_sync_proof *proof){
 uint32_t at=0,rt=0;swfrm_pair_sample contact={0},release={0};
 if(!bank||!p||!proof||!bank->frames||!p->source_name_correspondence||
  p->attacker.actor_id==p->receiver.actor_id||!p->animator_pair_reviewed||
  !p->source_timing_authenticated||!p->source_contact_authenticated||
  !p->move_library_binding_authenticated||!p->universal_move_id||
  p->attacker.native_event_id!=p->universal_move_id||
  p->receiver.native_event_id!=p->universal_move_id||
  !proof->event_anchors_authenticated||
  swfrm_clip_validate(bank,&p->attacker,1)||
  swfrm_clip_validate(bank,&p->receiver,1)||
  total_ticks(&p->attacker,&at)||total_ticks(&p->receiver,&rt))return -1;
 uint32_t end=at>rt?at:rt;
 /* No implicit truncation and no unverified post-clip animation hold. */
 if(!end||proof->end_tick!=end||
  (at<end&&!proof->attacker_terminal_hold_authenticated)||
  (rt<end&&!proof->receiver_terminal_hold_authenticated)||
  (at==end&&proof->attacker_terminal_hold_authenticated)||
  (rt==end&&proof->receiver_terminal_hold_authenticated)||
  proof->contact.tick>=proof->release.tick||
  proof->release.tick>=end||
  pair_sample(p,proof,proof->contact.tick,&contact)||
  pair_sample(p,proof,proof->release.tick,&release)||
  contact.attacker_ordinal!=proof->contact.attacker_ordinal||
  contact.receiver_ordinal!=proof->contact.receiver_ordinal||
  release.attacker_ordinal!=proof->release.attacker_ordinal||
  release.receiver_ordinal!=proof->release.receiver_ordinal)return -1;
 if(contact.attacker_terminal_hold||contact.receiver_terminal_hold||
    release.attacker_terminal_hold||release.receiver_terminal_hold)return -1;
 return 0;
}
int swfrm_pair_session_start(const swfrm_bank *bank,const swfrm_pair *pair,
 const swfrm_pair_sync_proof *proof,swfrm_pair_session *out){
 if(!out)return SWFRM_SESSION_INVALID;
 if(valid(bank,pair,proof))return SWFRM_SESSION_UNVERIFIED;
 swfrm_pair_session tmp={.bank=bank,.pair=*pair,.proof=*proof,.next_tick=0,.active=1};
 *out=tmp;return SWFRM_SESSION_OK;
}
int swfrm_pair_session_peek(const swfrm_pair_session *s,swfrm_pair_sample *out){
 if(!s||!out||!s->bank)return SWFRM_SESSION_INVALID;
 if(!s->active||s->next_tick>=s->proof.end_tick)return SWFRM_SESSION_FINISHED;
 swfrm_pair_sample tmp;
 if(pair_sample(&s->pair,&s->proof,s->next_tick,&tmp))return SWFRM_SESSION_UNVERIFIED;
 *out=tmp;return SWFRM_SESSION_OK;
}
int swfrm_pair_session_advance(swfrm_pair_session *s,swfrm_pair_sample *out){
 swfrm_pair_sample tmp;
 int rc=swfrm_pair_session_peek(s,&tmp);
 if(rc)return rc;
 s->next_tick++;
 if(s->next_tick==s->proof.end_tick)s->active=0;
 *out=tmp;return SWFRM_SESSION_OK;
}
int swfrm_pair_session_render_next(swfrm_pair_session *s,
 const swfrm_stage_actor actors[2],const uint8_t *bg,size_t bg_bytes,
 uint8_t *dest,size_t dest_bytes,swfrm_stage_diagnostics diagnostics[2],
 swfrm_pair_sample *sample){
 swfrm_pair_sample current,next;swfrm_stage_actor a[2];
 swfrm_stage_diagnostics dg[2]={{0}};
 if(!s||!actors||!dest||!diagnostics||!sample||dest_bytes!=STAGE_BYTES)
  return SWFRM_SESSION_INVALID;
 int rc=swfrm_pair_session_peek(s,&current);if(rc)return rc;
 if(actors[0].actor_id!=s->pair.attacker.actor_id||
    actors[1].actor_id!=s->pair.receiver.actor_id||
    actors[0].sprite_id!=s->pair.attacker.sprite_id||
    actors[1].sprite_id!=s->pair.receiver.sprite_id)return SWFRM_SESSION_INVALID;
 a[0]=actors[0];a[1]=actors[1];
 a[0].frame_ordinal=current.attacker_ordinal;
 a[1].frame_ordinal=current.receiver_ordinal;
 uint8_t *scratch=malloc(STAGE_BYTES);
 if(!scratch)return SWFRM_SESSION_RENDER_FAILED;
 if(swfrm_stage_render_diagnostic(s->bank,a,2,bg,bg_bytes,scratch,STAGE_BYTES,dg)){
  free(scratch);return SWFRM_SESSION_RENDER_FAILED;
 }
 rc=swfrm_pair_session_advance(s,&next);
 if(rc){free(scratch);return rc;}
 memcpy(dest,scratch,STAGE_BYTES);
 memcpy(diagnostics,dg,sizeof dg);
 *sample=next;
 free(scratch);return SWFRM_SESSION_OK;
}
