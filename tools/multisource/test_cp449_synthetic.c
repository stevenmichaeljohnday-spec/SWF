#include "cp449_pair_bridge.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void build(wf_sa_library *l){
 l->actors=2;l->clips=3;l->sprites_per_actor=7;
 l->actor=calloc(2,sizeof *l->actor);
 l->clip=calloc(3,sizeof *l->clip);
 l->sprite=calloc(14,sizeof *l->sprite);
 assert(l->actor&&l->clip&&l->sprite);
 strcpy(l->actor[0].name,"test_attacker");
 strcpy(l->actor[1].name,"test_victim");
 for(unsigned a=0;a<3;a++){
  l->clip[a].id=a;l->clip[a].source_opponent_id=-1;
  l->clip[a].frame_count=a==0?5:(a==1?3:2);
  for(unsigned f=0;f<l->clip[a].frame_count;f++)
   l->clip[a].sprite_ids[f]=(int16_t)f;
 }
 l->clip[0].source_opponent_id=1;
 l->clip[1].source_opponent_id=0;
 l->clip[2].source_opponent_id=0;
 for(unsigned i=0;i<14;i++){
  wf_sa_sprite *s=&l->sprite[i];
  memcpy(s->key,"0123456789abcdef",17);
  s->width41=32;s->height41=48;
 }
}
int main(void){
 wf_sa_library lib={0};build(&lib);
 swf_pair_plan p={0};swf_pair_frame f={0};
 assert(swf_pair_build(&lib,0,0,1,1,&p)==SWF_PAIR_OK);
 assert(p.timeline_frames==5&&p.unequal_length&&p.reciprocal);
 const unsigned expect[]={0,1,1,2,2};
 for(unsigned i=0;i<5;i++){
  assert(swf_pair_sample(&lib,&p,i,&f)==SWF_PAIR_OK);
  assert(f.attacker_ordinal==i);
  assert(f.victim_ordinal==expect[i]);
 }
 assert(swf_pair_sample(&lib,&p,5,&f)==SWF_PAIR_INVALID);
 p.attacker_frames=6;assert(swf_pair_sample(&lib,&p,0,&f)==SWF_PAIR_INVALID);
 assert(swf_pair_build(&lib,0,2,1,1,&p)==SWF_PAIR_UNAVAILABLE);
 assert(swf_pair_build(&lib,0,2,1,0,&p)==SWF_PAIR_OK);
 assert(!p.reciprocal);
 assert(swf_pair_native_gate(&p,NULL)==SWF_PAIR_NOT_CERTIFIED);
 assert(swf_pair_build(&lib,0,0,1,1,&p)==SWF_PAIR_OK);
 lib.sprite[7+1].flags=1;
 assert(swf_pair_sample(&lib,&p,1,&f)==SWF_PAIR_PLACEHOLDER);
 lib.sprite[7+1].flags=0;
 assert(swf_pair_sample(&lib,&p,1,&f)==SWF_PAIR_OK);
 assert(swf_pair_build(&lib,0,1,1,1,&p)==SWF_PAIR_OK);
 swf_move_event e={0};e.source_actor_id=1;e.source_animation_id=1;
 e.native_event_id=44;e.active_frame_count=5;
 e.phase_frames[0]=0;e.phase_frames[1]=1;e.phase_frames[2]=2;
 e.phase_frames[3]=3;e.phase_frames[4]=4;
 assert(swf_pair_native_gate(&p,&e)==SWF_PAIR_NOT_CERTIFIED);
 e.verified_mapping=e.verified_attack_art=e.verified_victim_art=1;
 assert(swf_pair_native_gate(&p,&e)==SWF_PAIR_OK);
 e.source_animation_id=2;assert(swf_pair_native_gate(&p,&e)==SWF_PAIR_NOT_CERTIFIED);
 wf_sa_destroy(&lib);
 puts("CP449 synthetic CI PASS: unequal source timeline, placeholder rejection, reciprocal gate, native mapping isolation");
 return 0;
}
