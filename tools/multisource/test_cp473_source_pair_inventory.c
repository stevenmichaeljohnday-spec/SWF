#include "cp473_source_pair_inventory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
static void key(char *dest,char c){for(unsigned i=0;i<16;i++)dest[i]=c;dest[16]=0;}
int main(void){
 wf_sa_library bank={0};bank.actors=2;bank.clips=2;bank.sprites_per_actor=3;
 bank.clip=calloc(2,sizeof *bank.clip);bank.actor=calloc(2,sizeof *bank.actor);
 bank.sprite=calloc(6,sizeof *bank.sprite);
 assert(bank.clip&&bank.actor&&bank.sprite);
 strcpy(bank.actor[0].name,"synthetic_attacker");strcpy(bank.actor[1].name,"synthetic_victim");
 for(unsigned c=0;c<2;c++){
   bank.clip[c].id=c;bank.clip[c].frame_count=3;
   bank.clip[c].source_opponent_id=(int32_t)(1u-c);
   for(unsigned f=0;f<3;f++)bank.clip[c].sprite_ids[f]=(int16_t)f;
 }
 for(unsigned i=0;i<6;i++){
   key(bank.sprite[i].key,(char)((i%2)?'b':'a'));
   bank.sprite[i].width41=54;bank.sprite[i].height41=99;
 }
 swf473_source_pair_inventory r={0};
 assert(swf473_inventory_source_pair(&bank,0,1,0,&r)==SWF473_SA_OK);
 assert(r.total_ordinals==3&&r.drawable_paired_ordinals==3&&r.bank_structurally_valid);
 assert(!r.source_cadence_measured&&!r.original_sprite_bytes_verified&&!r.gameplay_certified);
 bank.sprite[4].flags=1;
 assert(swf473_inventory_source_pair(&bank,0,1,0,&r)==SWF473_SA_OK);
 assert(r.drawable_paired_ordinals==2&&r.placeholder_ordinals==1&&!r.bank_structurally_valid);
 bank.sprite[4].flags=0;
 bank.clip[1].frame_count=2;
 assert(swf473_inventory_source_pair(&bank,0,1,0,&r)==SWF473_SA_NO_PAIR);
 bank.clip[1].frame_count=3;bank.clip[0].source_opponent_id=1000;
 assert(swf473_inventory_source_pair(&bank,0,1,0,&r)==SWF473_SA_NO_PAIR);
 assert(swf473_inventory_source_pair(&bank,0,0,0,&r)==SWF473_SA_BAD);
 wf_sa_destroy(&bank);
 puts("CP473 source-pair inventory PASS: 3 drawable ordinals, placeholders rejected, no false timing/gameplay certification");
}
