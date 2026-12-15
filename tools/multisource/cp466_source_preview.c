#include "cp466_source_preview.h"
#include <string.h>

static int valid_actor_registration(const swf463_catalog *catalog,
 const swf464_source_actor *r, const swf465_plan *registered,
 uint32_t index){
 if(!r->reviewed_existing_identity || !r->source_data_sml_verified ||
    !r->source_nested_archive_crc_verified ||
    (registered->status[index]!=1 && registered->status[index]!=2) ||
    registered->staged_config_ids[index]!=SWF465_CONFIG_BASE+index)return 0;
 const uint32_t config=registered->staged_config_ids[index];
 const char *master=NULL;
 if(swf463_lookup_config(catalog,SWF465_LOCAL_LIBRARY,config,&master)!=0||
    strcmp(master,r->canonical_candidate_key)!=0)return 0;
 for(size_t i=0;i<catalog->asset_count;i++){
  const swf463_asset *a=&catalog->assets[i];
  if(a->kind==SWF463_ART && a->library_id==SWF465_LOCAL_LIBRARY &&
     a->source_asset_id==index+1 && a->source_config_id==config &&
     a->source_provenance_reviewed && a->semantic_role_reviewed &&
     strcmp(a->semantic_role,"source_sst_archive")==0 &&
     strcmp(a->canonical_key,master)==0 &&
     memcmp(a->sha256,r->source_package_sha256,32)==0)return 1;
 }
 return 0;
}
swf466_result swf466_preview_pair(
 const swf463_catalog *catalog, const swf464_source_actor *reviewed,
 size_t reviewed_count, const swf465_plan *registered,
 const wf_sa_library *source_bank, uint32_t attacker_index,
 uint32_t victim_index, uint32_t animation, uint32_t ordinal,
 swf466_pair_preview *out){
 if(!catalog||!reviewed||!registered||!source_bank||!out||
    reviewed_count!=SWF464_SOURCE_ACTORS||
    attacker_index>=reviewed_count||victim_index>=reviewed_count||
    attacker_index==victim_index ||
    source_bank->actors!=SWF464_SOURCE_ACTORS||
    source_bank->clips!=SWF464_SOURCE_ANIMATIONS||
    source_bank->sprites_per_actor!=1093u ||
    !source_bank->actor||!source_bank->clip||!source_bank->sprite ||
    animation>=source_bank->clips)return SWF466_INVALID;
 if(!valid_actor_registration(catalog,&reviewed[attacker_index],registered,attacker_index)||
    !valid_actor_registration(catalog,&reviewed[victim_index],registered,victim_index))
    return SWF466_UNREVIEWED;
 const int a=wf_sa_actor_index(source_bank,reviewed[attacker_index].source_actor_label);
 const int b=wf_sa_actor_index(source_bank,reviewed[victim_index].source_actor_label);
 if(a<0||b<0||a==b)return SWF466_MISSING;
 wf_sa_sample left={0},right={0};
 const int rc=wf_sa_pair_at(source_bank,(uint32_t)a,animation,(uint32_t)b,
                            ordinal,&left,&right);
 if(rc==WF_SA_PLACEHOLDER)return SWF466_PLACEHOLDER;
 if(rc==WF_SA_EXTERNAL_OPPONENT)return SWF466_EXTERNAL;
 if(rc!=WF_SA_OK)return SWF466_MISSING;
 if(strcmp(left.actor_name,reviewed[attacker_index].source_actor_label)||
    strcmp(right.actor_name,reviewed[victim_index].source_actor_label)||
    (left.source_flags&1u)||(right.source_flags&1u))return SWF466_UNREVIEWED;
 swf466_pair_preview result={0};
 memcpy(result.attacker.canonical_key,reviewed[attacker_index].canonical_candidate_key,
        strlen(reviewed[attacker_index].canonical_candidate_key)+1);
 memcpy(result.victim.canonical_key,reviewed[victim_index].canonical_candidate_key,
        strlen(reviewed[victim_index].canonical_candidate_key)+1);
 result.attacker.source_config_id=registered->staged_config_ids[attacker_index];
 result.victim.source_config_id=registered->staged_config_ids[victim_index];
 result.attacker.source_actor_index=(uint32_t)a;
 result.victim.source_actor_index=(uint32_t)b;
 result.attacker.source_frame=left;result.victim.source_frame=right;
 result.original_source_animation=animation;result.sample_ordinal=ordinal;
 /* Fail-closed by construction: preview cannot carry combat authority. */
 result.independent_native_gameplay_enabled=0;
 result.contact_damage_enabled=0;
 result.source_timing_certified=0;
 *out=result;
 return SWF466_OK;
}
