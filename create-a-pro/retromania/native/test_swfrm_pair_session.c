#include "swfrm_pair_session.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"FAIL %u: %s\n",(unsigned)__LINE__,#x);return 1;}}while(0)
int main(void){
 swfrm_frame frames[8]={
 {.actor_id=0,.sprite_id=11,.ordinal=0},
 {.actor_id=0,.sprite_id=11,.ordinal=1},
 {.actor_id=0,.sprite_id=11,.ordinal=2},
 {.actor_id=1,.sprite_id=77,.ordinal=0},
 {.actor_id=1,.sprite_id=77,.ordinal=1},
 {.actor_id=1,.sprite_id=77,.ordinal=2},
 {.actor_id=1,.sprite_id=77,.ordinal=3},
 {.actor_id=1,.sprite_id=77,.ordinal=4}};
 swfrm_bank bank={.frames=frames,.count=8,.actors=2};
 uint16_t at[]={2,3,2},rt[]={1,1,1,2,4};
 swfrm_pair p={.source_name_correspondence=1,.animator_pair_reviewed=1,
 .source_timing_authenticated=1,.source_contact_authenticated=1,
 .move_library_binding_authenticated=1,.universal_move_id=241};
 p.attacker=(swfrm_clip){.actor_id=0,.sprite_id=11,.frame_count=3,.native_event_id=241,
 .durations_ticks=at,.timing_verified=1,.move_verified=1,.paired_art_verified=1};
 p.receiver=(swfrm_clip){.actor_id=1,.sprite_id=77,.frame_count=5,.native_event_id=241,
 .durations_ticks=rt,.timing_verified=1,.move_verified=1,.paired_art_verified=1};
 swfrm_pair_sync_proof proof={.contact={2,1,2},.release={6,2,4},
 .end_tick=9,.event_anchors_authenticated=1,.attacker_terminal_hold_authenticated=1};
 swfrm_pair_session s={0};swfrm_pair_sample sample={.tick=UINT32_MAX};
 /* These flags are SYNTHETIC fixtures, not verified RetroMania contact. */
 CHECK(swfrm_pair_gameplay_validate(&bank,&p)!=0);
 CHECK(swfrm_pair_session_start(&bank,&p,&proof,&s)==0);
 unsigned impacts=0,releases=0,finishes=0,holds=0;
 for(unsigned tick=0;tick<9;tick++){
  swfrm_pair_sample peek={0};
  CHECK(swfrm_pair_session_peek(&s,&peek)==0&&peek.tick==tick);
  CHECK(swfrm_pair_session_advance(&s,&sample)==0);
  CHECK(peek.tick==sample.tick&&peek.universal_move_id==sample.universal_move_id&&
   peek.attacker_ordinal==sample.attacker_ordinal&&peek.receiver_ordinal==sample.receiver_ordinal&&
   peek.impact_now==sample.impact_now&&peek.release_now==sample.release_now&&
   peek.recovery_complete==sample.recovery_complete&&
   peek.attacker_terminal_hold==sample.attacker_terminal_hold);
  impacts+=sample.impact_now;releases+=sample.release_now;
  finishes+=sample.recovery_complete;holds+=sample.attacker_terminal_hold;
  if(tick==2)CHECK(sample.impact_now&&sample.attacker_ordinal==1&&sample.receiver_ordinal==2);
  if(tick==6)CHECK(sample.release_now&&sample.attacker_ordinal==2&&sample.receiver_ordinal==4);
  if(tick==8)CHECK(sample.recovery_complete&&sample.attacker_terminal_hold);
 }
 CHECK(impacts==1&&releases==1&&finishes==1&&holds==2);
 sample.tick=999;
 CHECK(swfrm_pair_session_advance(&s,&sample)==SWFRM_SESSION_FINISHED&&sample.tick==999);
 swfrm_pair_sync_proof bad=proof;
 bad.attacker_terminal_hold_authenticated=0;
 CHECK(swfrm_pair_session_start(&bank,&p,&bad,&s)==SWFRM_SESSION_UNVERIFIED);
 bad=proof;bad.contact.receiver_ordinal=3;
 CHECK(swfrm_pair_session_start(&bank,&p,&bad,&s)==SWFRM_SESSION_UNVERIFIED);
 bad=proof;bad.release.tick=7;
 CHECK(swfrm_pair_session_start(&bank,&p,&bad,&s)==SWFRM_SESSION_UNVERIFIED);
 bad=proof;bad.end_tick=8;
 CHECK(swfrm_pair_session_start(&bank,&p,&bad,&s)==SWFRM_SESSION_UNVERIFIED);
 bad=proof;bad.release.tick=2;
 CHECK(swfrm_pair_session_start(&bank,&p,&bad,&s)==SWFRM_SESSION_UNVERIFIED);
 bad=proof;bad.event_anchors_authenticated=0;
 CHECK(swfrm_pair_session_start(&bank,&p,&bad,&s)==SWFRM_SESSION_UNVERIFIED);
 p.source_contact_authenticated=0;
 CHECK(swfrm_pair_session_start(&bank,&p,&proof,&s)==SWFRM_SESSION_UNVERIFIED);
 p.source_contact_authenticated=1;p.receiver.native_event_id=0;
 CHECK(swfrm_pair_session_start(&bank,&p,&proof,&s)==SWFRM_SESSION_UNVERIFIED);
 p.receiver.native_event_id=241;
 CHECK(swfrm_pair_session_start(&bank,&p,&proof,&s)==0);
 swfrm_stage_actor actors[2]={{.actor_id=0,.sprite_id=11},{.actor_id=1,.sprite_id=77}};
 unsigned char out[320u*240u*4u];memset(out,0xAB,sizeof out);
 swfrm_stage_diagnostics diag[2]={{0}};
 CHECK(swfrm_pair_session_render_next(&s,actors,NULL,0,out,sizeof out,diag,&sample)==SWFRM_SESSION_RENDER_FAILED);
 CHECK(s.next_tick==0&&out[0]==0xAB);
 actors[1].actor_id=0;
 CHECK(swfrm_pair_session_render_next(&s,actors,NULL,0,out,sizeof out,diag,&sample)==SWFRM_SESSION_INVALID);
 CHECK(s.next_tick==0&&out[0]==0xAB);
 at[0]=65535;at[1]=65535;at[2]=65535;
 CHECK(swfrm_pair_session_start(&bank,&p,&proof,&s)==SWFRM_SESSION_UNVERIFIED);
 puts("CP490 PASS independent paired clock, one-shot contact/release, hold, atomic stage and evidence gates (synthetic fixtures)");
 return 0;
}
