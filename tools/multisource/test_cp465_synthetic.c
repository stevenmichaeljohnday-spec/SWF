#include "cp465_2012_catalog_bridge.h"
#include "cp463_superstars_bridge.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static const char *const known[] = {
 "randy_savage","big_boss_man","ted_dibiase","jake_the_snake",
 "sgt_slaughter","animal","hawk","mr_perfect"
};
static void fixture(swf464_source_actor a[38]){
 for(unsigned i=0;i<38;i++){
  snprintf(a[i].source_actor_label,sizeof(a[i].source_actor_label),"original_%02u",i);
  snprintf(a[i].canonical_candidate_key,sizeof(a[i].canonical_candidate_key),
           "%s",i<8?known[i]:"unreviewed_candidate");
  if(i>=8)snprintf(a[i].canonical_candidate_key,sizeof(a[i].canonical_candidate_key),"candidate_%02u",i);
  a[i].source_package_sha256[0]=(uint8_t)(i+1);
  a[i].source_nested_archive_crc_verified=1;
  a[i].source_data_sml_verified=1;
  a[i].reviewed_existing_identity=i<8;
  a[i].animation_definitions=269;
  a[i].complete_animations=(uint16_t)(i==37?206:173);
  a[i].partial_animations=(uint16_t)(i<18);
  a[i].empty_animations=(uint16_t)(269-a[i].complete_animations-a[i].partial_animations);
  a[i].nonplaceholder_positions=(i==37?1467u:1600u);
  a[i].placeholder_positions=2669u-a[i].nonplaceholder_positions;
 }
}
int main(void){
 swf463_catalog *catalog=calloc(1,sizeof(*catalog));assert(catalog);
 assert(swf463_load_superstars_registry(catalog)==0);
 swf464_source_actor a[38]={0};fixture(a);
 swf465_plan plan={0};
 assert(swf465_reconcile_2012(catalog,a,38,&plan)==0);
 assert(catalog->master_count==13&&catalog->config_count==16&&catalog->asset_count==8);
 assert(plan.original_1991_masters_linked==5&&plan.existing_source_variants==8&&
  plan.pending_new_masters==30&&plan.source_art_refs_registered==8);
 assert(!plan.gameplay_enabled&&!plan.native_move_inheritance_enabled);
 for(unsigned i=0;i<38;i++){
  assert(plan.staged_config_ids[i]==20120001u+i);
  const char *identity=NULL;
  int rc=swf463_lookup_config(catalog,2012u,20120001u+i,&identity);
  if(i<8){assert(rc==0&&identity&&strcmp(identity,known[i])==0);}
  else assert(rc!=0);
 }
 /* Existing 1989 original aliases are still present and unchanged. */
 for(unsigned i=0;i<8;i++){
  const char *identity=NULL;
  assert(swf463_lookup_config(catalog,1989u,19890020u+i,&identity)==0);
 }
 swf465_plan oldplan=plan;
 assert(swf465_reconcile_2012(catalog,a,38,&plan)!=0);
 assert(!memcmp(&plan,&oldplan,sizeof(plan)));
 free(catalog);
 catalog=calloc(1,sizeof(*catalog));assert(catalog);
 assert(swf463_load_superstars_registry(catalog)==0);
 a[20].source_data_sml_verified=0;
 assert(swf465_reconcile_2012(catalog,a,38,&plan)!=0);
 assert(catalog->master_count==8&&catalog->config_count==8&&!catalog->asset_count);
 a[20].source_data_sml_verified=1;
 /* Duplicate source archive hash must fail before mutating original. */
 a[20].source_package_sha256[0]=a[19].source_package_sha256[0];
 assert(swf465_reconcile_2012(catalog,a,38,&plan)!=0);
 assert(catalog->master_count==8&&catalog->config_count==8);
 a[20].source_package_sha256[0]=21;
 /* Reject inconsistent unreviewed identity. */
 a[30].reviewed_existing_identity=1;
 assert(swf465_reconcile_2012(catalog,a,38,&plan)!=0);
 assert(catalog->master_count==8);
 a[30].reviewed_existing_identity=0;
 /* Conflicting existing project-local source config after several import steps of intake:
  * must roll back five 1991 masters and early 2012 variants atomically. */
 swf463_config incompatible={0};
 memcpy(incompatible.canonical_key,"hulk_hogan",sizeof("hulk_hogan"));
 incompatible.library_id=2012;
 incompatible.source_config_id=20120008;
 incompatible.source_performer_id=UINT64_C(0x2012000000001234);
 incompatible.identity_link_reviewed=1;
 assert(swf463_link_config(catalog,&incompatible)==SWF463_CREATED);
 swf463_catalog *snapshot=malloc(sizeof(*snapshot));assert(snapshot);
 memcpy(snapshot,catalog,sizeof(*snapshot));
 assert(swf465_reconcile_2012(catalog,a,38,&plan)!=0);
 assert(!memcmp(snapshot,catalog,sizeof(*snapshot)));
 free(snapshot);
 puts("CP465 synthetic PASS: 5 existing 1991 masters added, 8 original 2012 variants linked, 30 candidate identities quarantined; transactional failures");
 free(catalog);
 return 0;
}
