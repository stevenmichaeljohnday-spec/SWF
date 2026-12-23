#include "cap0.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void basic(void) {
 cap0_wrestler storage[24],*savage=NULL,*king=NULL,*stock=NULL,*alternate=NULL;
 cap0_registry r;
 assert(cap0_registry_init(&r,storage,24)==CAP0_SUCCESS);
 assert(cap0_master.physique.mass_permille==1000);
 assert(memcmp(cap0_master.combat.input_to_move,cap_generic_move_map,64)==0);
 assert(cap0_spawn(&r,200,"Randy Savage",&savage)==CAP0_SUCCESS);
 assert(savage && savage->origin==CAP0_ORIGIN_NEW);
 assert(savage->parent_id==CAP0_ID_NONE);
 assert(memcmp(savage->combat.input_to_move,cap_generic_move_map,64)==0);
 assert(cap0_validate(savage,false)==CAP0_SUCCESS);
 assert(cap0_validate(savage,true)==CAP0_ERR_NOT_READY);
 assert(cap0_set_gimmick(savage,"Macho Man")==CAP0_SUCCESS);
 assert(cap0_set_sprite(savage,"donor/savage.sst",608)==CAP0_SUCCESS);
 savage->combat.input_to_move[4]=42;
 savage->physique.mass_permille=1300;
 savage->assets.animation_mapped=true;
 savage->assets.collision_verified=true;
 savage->assets.visually_certified=true;
 savage->combat.animation_flags=CAP_COMPLETE_FLAGS;
 assert(cap0_validate(savage,true)==CAP0_SUCCESS);
 assert(cap0_duplicate_as(&r,200,201,"Macho King",&king)==CAP0_SUCCESS);
 assert(king && king->id==201 && king->parent_id==200);
 assert(king->origin==CAP0_ORIGIN_DUPLICATED);
 assert(king->combat.input_to_move[4]==42);
 assert(king->assets.sprite_frames==608);
 assert(!king->assets.animation_mapped && !king->assets.collision_verified);
 assert(!king->assets.visually_certified);
 assert(cap0_validate(king,true)==CAP0_ERR_NOT_READY);
 assert(cap0_set_gimmick(king,"King")==CAP0_SUCCESS);
 king->physique.mass_permille=2000;
 king->combat.input_to_move[4]=77;
 assert(strcmp(savage->gimmick,"Macho Man")==0);
 assert(savage->combat.input_to_move[4]==42);
 assert(savage->physique.mass_permille==1300);
 assert(cap0_master.physique.mass_permille==1000);
 assert(cap0_spawn(&r,200,"Duplicate",NULL)==CAP0_ERR_DUPLICATE_ID);
 assert(cap0_duplicate_as(&r,200,201,"Duplicate",NULL)==CAP0_ERR_DUPLICATE_ID);
 assert(cap0_spawn(&r,0,"Illegal",NULL)==CAP0_ERR_BAD_STOCK_ID);
 assert(cap0_duplicate_as(&r,201,1,"Illegal",NULL)==CAP0_ERR_BAD_STOCK_ID);
 assert(cap0_duplicate_as(&r,999,202,"Unknown",NULL)==CAP0_ERR_NOT_FOUND);
 uint8_t moves[64];
 for(size_t i=0;i<64;i++)moves[i]=(uint8_t)i;
 assert(cap0_import_stock(&r,3,"Original Wrestler",moves,&stock)==CAP0_SUCCESS);
 assert(stock && stock->origin==CAP0_ORIGIN_STOCK && stock->original_slot==3);
 assert(memcmp(stock->combat.input_to_move,moves,64)==0);
 assert(cap0_validate(stock,false)==CAP0_SUCCESS);
 assert(cap0_duplicate_as(&r,3,203,"New Persona",&alternate)==CAP0_SUCCESS);
 assert(alternate->original_slot==UINT16_MAX);
 assert(memcmp(alternate->combat.input_to_move,moves,64)==0);
 alternate->combat.input_to_move[1]=99;
 assert(stock->combat.input_to_move[1]==1);
 assert(cap0_import_stock(&r,3,"Duplicate",moves,NULL)==CAP0_ERR_DUPLICATE_ID);
 assert(cap0_import_stock(&r,12,"Invalid",moves,NULL)==CAP0_ERR_BAD_STOCK_ID);
 assert(cap0_spawn(&r,205,"",NULL)==CAP0_ERR_TEXT_TOO_LONG);
 assert(cap0_spawn(&r,205,NULL,NULL)==CAP0_ERR_NULL);
 assert(cap0_set_sprite(stock,"test",0)==CAP0_ERR_INVALID);
 char long_name[CAP0_NAME_MAX+5];memset(long_name,'X',sizeof long_name);
 long_name[sizeof long_name-1]='\0';
 assert(cap0_spawn(&r,205,long_name,NULL)==CAP0_ERR_TEXT_TOO_LONG);
 cap0_stock_snapshot snap={
  .original_slot=8,.name="Golden Master Actor",.original_move_map=moves,
  .physique={980,880,1150,1200,1300,1400,1050,960},
  .combat=stock->combat,.assets=stock->assets
 };
 snap.combat.ai_aggression_permille=700;
 cap0_wrestler *full=NULL,*copied=NULL;
 assert(cap0_import_stock_snapshot(&r,&snap,&full)==CAP0_SUCCESS);
 assert(full->physique.height_permille==1400 && full->physique.mass_permille==1300);
 assert(full->combat.ai_aggression_permille==700);
 assert(memcmp(full->combat.input_to_move,moves,64)==0);
 assert(cap0_duplicate_as(&r,8,206,"Legacy Alternate",&copied)==CAP0_SUCCESS);
 assert(copied->physique.mass_permille==1300);
 copied->physique.mass_permille=1900;
 assert(full->physique.mass_permille==1300);
 assert(cap0_import_stock_snapshot(&r,&snap,NULL)==CAP0_ERR_DUPLICATE_ID);
 assert(cap0_validate(full,true)==CAP0_ERR_NOT_READY);
 assert(r.count==6);
}
static void scale(void) {
 const size_t count=1024;
 cap0_wrestler *space=(cap0_wrestler*)calloc(count,sizeof(*space));
 assert(space);
 cap0_registry r;assert(cap0_registry_init(&r,space,count)==CAP0_SUCCESS);
 assert(cap0_spawn(&r,12,"First",NULL)==CAP0_SUCCESS);
 for(uint32_t id=13;id<12+count;id++)
  assert(cap0_duplicate_as(&r,12,id,"Independent",NULL)==CAP0_SUCCESS);
 assert(r.count==count);
 assert(cap0_find(&r,12+count-1)!=NULL);
 assert(cap0_spawn(&r,12+count,"Over capacity",NULL)==CAP0_ERR_FULL);
 free(space);
}
int main(void) {
 basic();scale();
 puts("CP385 CAP0: independent white-label duplication, full stock snapshot and 1024 profiles PASS");
 return 0;
}
