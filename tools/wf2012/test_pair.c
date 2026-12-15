#include "wf2012_pair.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 wf2012_anim rows[2]={0};
 rows[0].id=78;rows[0].frame_count=6;rows[0].opposing_anim=79;
 for(unsigned i=0;i<6;i++)rows[0].frames[i]=(int16_t)(330+i/2);
 rows[1].id=79;rows[1].frame_count=2;rows[1].opposing_anim=78;
 rows[1].frames[0]=rows[1].frames[1]=0;rows[1].bottom_priority=1;
 wf2012_pair_sample s;
 for(unsigned i=0;i<6;i++){
   assert(wf2012_pair_at(rows,2,78,i,&s)==WF2012_PAIR_OK);
   assert(s.attacker_sprite==(int16_t)(330+i/2));
   assert(s.victim_ordinal==(i>=3?1:0));
   assert(s.victim_sprite==0 && s.victim_bottom_priority==1);
 }
 assert(wf2012_pair_at(rows,2,78,6,&s)==WF2012_PAIR_BAD_INPUT);
 assert(wf2012_pair_at(rows,2,79,1,&s)==WF2012_PAIR_OK);
 assert(s.victim_ordinal==3);
 rows[1].opposing_anim=-1;
 assert(wf2012_pair_at(rows,2,78,0,&s)==WF2012_PAIR_NOT_RECIPROCAL);
 rows[0].opposing_anim=1000;
 assert(wf2012_pair_at(rows,2,78,0,&s)==WF2012_PAIR_EXTERNAL);
 rows[0].opposing_anim=-1;
 assert(wf2012_pair_at(rows,2,78,0,&s)==WF2012_PAIR_NONE);
 puts("PASS: paired ordinals, asymmetry, layering, source exception gates");
 return 0;
}
