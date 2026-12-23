#include "franchise.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
int main(void) {
 cap0_registry r;
 cap0_wrestler storage[1],*source=NULL;
 assert(cap0_registry_init(&r,storage,1)==CAP0_SUCCESS);
 assert(cap0_spawn(&r,100,"CAP0 Prototype",&source)==CAP0_SUCCESS);
 assert(source && cap0_validate(source,false)==CAP0_SUCCESS);
 swf_catalog c;
 assert(swf_catalog_init(NULL,500,10000)==SWF_ERR_NULL);
 assert(swf_catalog_init(&c,500,10000)==SWF_OK);
 for(uint64_t i=0;i<500;i++){
  char name[32];(void)snprintf(name,sizeof(name),"Performer-%" PRIu64,i);
  assert(swf_register_identity(&c,UINT64_C(0x100000000)+i,name)==SWF_OK);
 }
 assert(swf_register_identity(&c,UINT64_C(0x100000000),"Repeat")==SWF_ERR_DUPLICATE);
 assert(swf_register_identity(&c,99999,"Full")==SWF_ERR_CAPACITY);
 for(uint32_t j=0;j<10000;j++){
  uint64_t performer=UINT64_C(0x100000000)+j/20u;
  uint32_t games=(j%3u==0u)?SWF_GAME_1:(j%3u==1u?SWF_GAME_2:SWF_GAME_ULTIMATE);
  uint32_t feds=1u<<(j%5u);
  assert(swf_add_configuration(&c,100+j,performer,source,1984+(uint16_t)(j%40),
                              1984+(uint16_t)(j%40),games,feds,900+j%100)==SWF_OK);
 }
 assert(c.identity_count==500 && c.config_count==10000);
 assert(swf_find_identity(&c,UINT64_C(0x100000000)+499)!=NULL);
 assert(swf_find_config(&c,10099)->performer_id==UINT64_C(0x100000000)+499);
 assert(swf_find_config(&c,20000)==NULL);
 assert(swf_count_for_game(&c,SWF_GAME_1)==3334);
 assert(swf_count_for_game(&c,SWF_GAME_2)==3333);
 assert(swf_count_for_game(&c,SWF_GAME_ULTIMATE)==3333);
 assert(swf_count_for_federation(&c,SWF_FED_WWF)==2000);
 assert(swf_count_for_federation(&c,SWF_FED_WCW)==2000);
 assert(swf_find_config(&c,100)->wrestler.origin==CAP0_ORIGIN_NEW);
 assert(swf_find_config(&c,101)->wrestler.origin==CAP0_ORIGIN_DUPLICATED);
 uint8_t original=source->combat.input_to_move[4];
 swf_configuration *changed=swf_find_config_mut(&c,150);
 assert(changed);
 changed->wrestler.combat.input_to_move[4]=55;
 assert(source->combat.input_to_move[4]==original);
 assert(swf_find_config(&c,151)->wrestler.combat.input_to_move[4]==original);
 assert(swf_add_configuration(&c,101,UINT64_C(0x100000000),source,1990,1990,
                              SWF_GAME_1,SWF_FED_WWF,0)==SWF_ERR_DUPLICATE);
 assert(swf_add_configuration(&c,11000,UINT64_C(0x100000000),source,1990,1990,
                              SWF_GAME_1,SWF_FED_WWF,0)==SWF_ERR_CAPACITY);
 assert(swf_add_configuration(&c,11000,11,source,1990,1990,
                              SWF_GAME_1,SWF_FED_WWF,0)==SWF_ERR_NOT_FOUND);
 assert(swf_set_membership(&c,100,SWF_GAME_ALL,SWF_FED_WWF|SWF_FED_WCW)==SWF_OK);
 assert(swf_find_config(&c,100)->game_mask==SWF_GAME_ALL);
 assert(swf_set_membership(&c,100,0,SWF_FED_WWF)==SWF_ERR_ARGUMENT);
 assert(swf_set_membership(&c,123456,SWF_GAME_1,SWF_FED_WWF)==SWF_ERR_NOT_FOUND);
 printf("CP387: 10000 profiles / 500 identities / %zu allocated bytes PASS\n",
        swf_catalog_memory_bytes(&c));
 swf_catalog_destroy(&c);
 assert(c.config_count==0 && c.config_hash==NULL);
 /* Test stable single-performer identity across independently cloned gimmicks. */
 assert(swf_catalog_init(&c,2,3)==SWF_OK);
 assert(swf_register_identity(&c,42,"Randy Savage")==SWF_OK);
 assert(swf_add_configuration(&c,0,42,source,1990,1990,
                              SWF_GAME_1,SWF_FED_WWF,0)==SWF_ERR_INVALID_SOURCE);
 assert(swf_add_configuration(&c,100,42,source,1985,1990,
                              SWF_GAME_ALL,SWF_FED_WWF,700)==SWF_OK);
 swf_find_config_mut(&c,100)->wrestler.assets.animation_mapped=true;
 swf_find_config_mut(&c,100)->wrestler.assets.collision_verified=true;
 swf_find_config_mut(&c,100)->wrestler.assets.visually_certified=true;
 assert(swf_duplicate_configuration(&c,100,101,1989,1991,
                                    SWF_GAME_ALL,SWF_FED_WWF)==SWF_OK);
 const swf_configuration *king=swf_find_config(&c,101);
 assert(king && king->performer_id==42 && king->parent_config_id==100);
 assert(king->asset_pack_id==700 && king->wrestler.origin==CAP0_ORIGIN_DUPLICATED);
 assert(!king->wrestler.assets.visually_certified);
 assert(swf_find_config(&c,100)->wrestler.assets.visually_certified);
 assert(swf_duplicate_configuration(&c,100,101,1990,1991,
                                    SWF_GAME_ALL,SWF_FED_WWF)==SWF_ERR_DUPLICATE);
 assert(swf_duplicate_configuration(&c,100,102,1990,1991,
                                    SWF_GAME_ALL,SWF_FED_WWF)==SWF_OK);
 assert(swf_duplicate_configuration(&c,100,103,1990,1991,
                                    SWF_GAME_ALL,SWF_FED_WWF)==SWF_ERR_CAPACITY);
 swf_catalog_destroy(&c);
 puts("CP387: lineage, shared asset IDs, independent moves, certification reset PASS");
 return 0;
}
