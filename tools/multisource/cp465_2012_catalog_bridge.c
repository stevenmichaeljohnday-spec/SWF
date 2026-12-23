#include "cp465_2012_catalog_bridge.h"
#include <stdlib.h>
#include <string.h>
/* Same reviewed original 1991 identities used by CP464. */
static const char *const original_1991_names[]={
 "jake_the_snake","sgt_slaughter","animal","hawk","mr_perfect"
};
static int known_1991(const char *key){
 for(size_t i=0;i<sizeof(original_1991_names)/sizeof(original_1991_names[0]);i++)
  if(!strcmp(key,original_1991_names[i]))return 1;
 return 0;
}
int swf465_reconcile_2012(swf463_catalog *catalog,
 const swf464_source_actor *actors,size_t count,swf465_plan *plan){
 if(!catalog||!actors||!plan||count!=SWF464_SOURCE_ACTORS)return -1;
 swf464_intake_plan validated={0};
 if(swf464_validate_original_intake(catalog,actors,count,&validated))return -1;
 /* Isolated working copy guarantees all-or-nothing mutation, even if a source
  * config already exists with a conflicting identity or digest. */
 swf463_catalog *scratch=malloc(sizeof(*scratch));
 if(!scratch)return -1;
 memcpy(scratch,catalog,sizeof(*scratch));
 swf465_plan staged={0};
 for(size_t i=0;i<count;i++){
  const swf464_source_actor *source=&actors[i];
  staged.staged_config_ids[i]=SWF465_CONFIG_BASE+(uint32_t)i;
  if(validated.status[i]==SWF464_ACTOR_NEW_CANDIDATE){
   staged.status[i]=0;
   ++staged.pending_new_masters;
   continue;
  }
  if(validated.status[i]==SWF464_ACTOR_EXISTING_1991_UNLOADED){
   if(!known_1991(source->canonical_candidate_key)){free(scratch);return -1;}
   swf463_master m={0};
   memcpy(m.canonical_key,source->canonical_candidate_key,
          strlen(source->canonical_candidate_key)+1);
   m.historical_identity_reviewed=1;
   m.original_1991_roster_member=1;
   if(swf463_add_master(scratch,&m)!=SWF463_CREATED){free(scratch);return -1;}
   ++staged.original_1991_masters_linked;
   staged.status[i]=2;
  }else{
   staged.status[i]=1;
  }
  /* 2012 source packages were independently authenticated in CP464. These
   * registrations encode archive order; original 2012 IDs are UNKNOWN. */
  swf463_config c={0};
  memcpy(c.canonical_key,source->canonical_candidate_key,
         strlen(source->canonical_candidate_key)+1);
  c.library_id=SWF465_LOCAL_LIBRARY;
  c.source_config_id=staged.staged_config_ids[i];
  c.source_performer_id=SWF465_PERFORMER_BASE+(uint64_t)(i+1);
  c.identity_link_reviewed=1;
  if(swf463_link_config(scratch,&c)!=SWF463_CREATED){free(scratch);return -1;}
  swf463_asset a={0};
  memcpy(a.canonical_key,c.canonical_key,strlen(c.canonical_key)+1);
  memcpy(a.semantic_role,"source_sst_archive",sizeof("source_sst_archive"));
  a.library_id=SWF465_LOCAL_LIBRARY;
  a.source_config_id=c.source_config_id;
  a.source_asset_id=(uint32_t)(i+1);
  a.kind=SWF463_ART;
  memcpy(a.sha256,source->source_package_sha256,32);
  a.source_provenance_reviewed=1;
  a.semantic_role_reviewed=1;
  if(swf463_ingest_asset(scratch,&a)!=SWF463_CREATED){free(scratch);return -1;}
  ++staged.existing_source_variants;
  ++staged.source_art_refs_registered;
 }
 if(staged.original_1991_masters_linked!=5||
    staged.existing_source_variants!=8||staged.pending_new_masters!=30||
    staged.source_art_refs_registered!=8){free(scratch);return -1;}
 staged.gameplay_enabled=0;
 staged.native_move_inheritance_enabled=0;
 memcpy(catalog,scratch,sizeof(*scratch));
 free(scratch);
 *plan=staged;
 return 0;
}
