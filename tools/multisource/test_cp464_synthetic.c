#include "cp464_2012_intake.h"
#include "cp463_superstars_bridge.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
 static const char *known[]={"randy_savage","big_boss_man","ted_dibiase",
  "jake_the_snake","sgt_slaughter","animal","hawk","mr_perfect"};
 swf463_catalog *catalog=calloc(1,sizeof(*catalog));assert(catalog);
 assert(swf463_load_superstars_registry(catalog)==0);
 swf464_source_actor a[38]={0};swf464_intake_plan plan={0};
 for(unsigned i=0;i<38;i++){
  snprintf(a[i].source_actor_label,sizeof(a[i].source_actor_label),"OriginalActor_%02u",i);
  if(i<8)snprintf(a[i].canonical_candidate_key,sizeof(a[i].canonical_candidate_key),"%s",known[i]);
  else snprintf(a[i].canonical_candidate_key,sizeof(a[i].canonical_candidate_key),"new_candidate_%02u",i);
  a[i].source_package_sha256[0]=(uint8_t)(i+1);
  a[i].source_nested_archive_crc_verified=1;a[i].source_data_sml_verified=1;
  a[i].reviewed_existing_identity=(uint8_t)(i<8);
  a[i].animation_definitions=269;
  a[i].complete_animations=(uint16_t)(i==37?206:173);
  a[i].partial_animations=(uint16_t)(i<18);
  a[i].empty_animations=(uint16_t)(269-a[i].complete_animations-a[i].partial_animations);
  a[i].nonplaceholder_positions=(i==37?1467u:1600u);
  a[i].placeholder_positions=2669u-a[i].nonplaceholder_positions;
 }
 assert(swf464_validate_original_intake(catalog,a,38,&plan)==0);
 assert(plan.existing_in_cp463==3&&plan.existing_1991_unloaded==5&&plan.new_candidates==30);
 assert(plan.complete_animation_pairs==6607u&&plan.nonplaceholder_positions==60667u&&
        plan.placeholder_positions==40755u&&!plan.gameplay_enabled);
 swf464_intake_plan save=plan;
 a[30].reviewed_existing_identity=1;
 assert(swf464_validate_original_intake(catalog,a,38,&plan)!=0);
 assert(!memcmp(&save,&plan,sizeof(plan)));
 a[30].reviewed_existing_identity=0;
 a[12].source_nested_archive_crc_verified=0;
 assert(swf464_validate_original_intake(catalog,a,38,&plan)!=0);
 a[12].source_nested_archive_crc_verified=1;
 a[16].source_package_sha256[0]=a[15].source_package_sha256[0];
 assert(swf464_validate_original_intake(catalog,a,38,&plan)!=0);
 a[16].source_package_sha256[0]=17;
 a[0].complete_animations=269;
 assert(swf464_validate_original_intake(catalog,a,38,&plan)!=0);
 free(catalog);
 puts("CP464 synthetic PASS: three existing 1989 entries, five unloaded 1991 masters, thirty new candidates; corruption fail closed");
}
