#include "wf1989_factory_import.h"
#include "wf1989_registry.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 swf_catalog catalog;
 assert(swf_catalog_init(&catalog,8,8)==SWF_OK);
 assert(wf1989_register_candidates(&catalog)==SWF_OK);
 assert(catalog.identity_count==8&&catalog.config_count==8);
 for(size_t i=0;i<8;i++){
  const wf1989_roster_entry *e=&wf1989_roster[i];
  const swf_identity *p=swf_find_identity(&catalog,e->performer_id);
  const swf_configuration *c=swf_find_config(&catalog,e->era_config_id);
  assert(p&&c&&c->performer_id==p->performer_id&&c->asset_pack_id==0);
  assert(c->wrestler.origin==CAP0_ORIGIN_NEW);
  assert(c->first_year==1989&&c->last_year==1989);
  assert(c->federation_mask==SWF_FED_WWF&&c->game_mask==SWF_GAME_1);
  assert(cap0_validate(&c->wrestler,false)==CAP0_SUCCESS);
  assert(cap0_validate(&c->wrestler,true)==CAP0_ERR_NOT_READY);
  for(size_t j=0;j<CAP0_MOVE_SLOTS;j++)assert(c->wrestler.combat.input_to_move[j]==0xFF);
 }
 assert(wf1989_register_candidates(&catalog)==SWF_ERR_DUPLICATE);
 swf_catalog_destroy(&catalog);
 assert(swf_catalog_init(&catalog,9,9)==SWF_OK);
 assert(wf1989_register_candidates(&catalog)==SWF_OK);
 assert(wf1989_register_candidates(&catalog)==SWF_ERR_DUPLICATE);
 swf_catalog_destroy(&catalog);
 assert(swf_catalog_init(&catalog,7,8)==SWF_OK);
 assert(wf1989_register_candidates(&catalog)==SWF_ERR_CAPACITY);
 assert(!catalog.identity_count&&!catalog.config_count);
 swf_catalog_destroy(&catalog);
 puts("CP451 REAL CAP0 factory eight independent registrations + reserved release gates PASS");
 return 0;
}
