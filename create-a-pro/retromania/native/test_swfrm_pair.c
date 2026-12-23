#include "swfrm_pair.h"
#include <stdio.h>
#include <stdint.h>
#define MUST(x) do{if(!(x)){fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 swfrm_frame frames[8]={{.actor_id=0,.sprite_id=11,.ordinal=0},
  {.actor_id=0,.sprite_id=11,.ordinal=1},{.actor_id=0,.sprite_id=11,.ordinal=2},
  {.actor_id=1,.sprite_id=77,.ordinal=0},{.actor_id=1,.sprite_id=77,.ordinal=1},
  {.actor_id=1,.sprite_id=77,.ordinal=2},{.actor_id=1,.sprite_id=77,.ordinal=3},
  {.actor_id=1,.sprite_id=77,.ordinal=4}};
 swfrm_bank bank={.frames=frames,.count=8,.actors=2};
 uint16_t ta[]={2,3,4},tb[]={1,2,1,2,3};
 swfrm_pair p={0};
 p.attacker=(swfrm_clip){.actor_id=0,.sprite_id=11,.frame_count=3};
 p.receiver=(swfrm_clip){.actor_id=1,.sprite_id=77,.frame_count=5};
 p.source_name_correspondence=1;
 MUST(swfrm_pair_preview_validate(&bank,&p)!=0);
 MUST(swfrm_pair_gameplay_validate(&bank,&p)!=0);
 p.receiver.frame_count=3;MUST(swfrm_pair_preview_validate(&bank,&p)!=0);
 p.receiver.frame_count=5;
 uint16_t a=99,b=99;
 MUST(swfrm_pair_preview_at_ordinal(&bank,&p,0,&a,&b)!=0&&a==99&&b==99);
 /* Deliberately synthetic approval: proves gate logic, NOT donor authenticity. */
 p.animator_pair_reviewed=1;p.source_timing_authenticated=1;p.source_contact_authenticated=1;
 p.move_library_binding_authenticated=1;p.universal_move_id=231;
 p.attacker.native_event_id=p.receiver.native_event_id=231;
 p.attacker.timing_verified=p.receiver.timing_verified=1;
 p.attacker.move_verified=p.receiver.move_verified=1;
 p.attacker.paired_art_verified=p.receiver.paired_art_verified=1;
 p.attacker.durations_ticks=ta;p.receiver.durations_ticks=tb;
 MUST(swfrm_pair_gameplay_validate(&bank,&p)==0);
 MUST(swfrm_pair_gameplay_at_tick(&bank,&p,0,&a,&b)==0&&a==0&&b==0);
 MUST(swfrm_pair_gameplay_at_tick(&bank,&p,1,&a,&b)==0&&a==0&&b==1);
 MUST(swfrm_pair_gameplay_at_tick(&bank,&p,3,&a,&b)==0&&a==1&&b==2);
 MUST(swfrm_pair_gameplay_at_tick(&bank,&p,8,&a,&b)==0&&a==2&&b==4);
 MUST(swfrm_pair_gameplay_at_tick(&bank,&p,9,&a,&b)!=0);
 p.source_contact_authenticated=0;MUST(swfrm_pair_gameplay_validate(&bank,&p)!=0);
 p.source_contact_authenticated=1;p.move_library_binding_authenticated=0;
 MUST(swfrm_pair_gameplay_validate(&bank,&p)!=0);
 p.move_library_binding_authenticated=1;p.receiver.native_event_id=0;
 MUST(swfrm_pair_gameplay_validate(&bank,&p)!=0);
 p.receiver.native_event_id=231;tb[4]=2;MUST(swfrm_pair_gameplay_validate(&bank,&p)!=0);
 puts("CP486 PASS source candidate preview and source timing/contact gameplay refusal");
 return 0;
}
