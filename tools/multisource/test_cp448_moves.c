#include "cp448_move_events.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 swf_move_event e={7,19,123,29,{0,8,10,18,27},4,1,-5,3,0,0,0};
 swf_move_sample s;unsigned frame,contacts=0;
 assert(swf_move_event_validate(&e,0)==0);
 assert(swf_move_event_validate(&e,1)==-2);
 for(frame=0;frame<e.active_frame_count;frame++){
  assert(!swf_move_event_sample(&e,frame,&s,0));
  if(s.contact_now){contacts++;assert(frame==8 && s.phase==SWF_ACT_CONTACT);}
 }
 assert(contacts==1);
 e.verified_mapping=e.verified_attack_art=e.verified_victim_art=1;
 assert(swf_move_event_validate(&e,1)==0);
 e.phase_frames[2]=8;assert(swf_move_event_validate(&e,1)==-1);
 e.phase_frames[2]=10;e.source_animation_id=0;
 assert(swf_move_event_validate(&e,0)==-1);
 puts("CP448 move events: native/source IDs separate, deterministic phases, coverage gate PASS");
}
