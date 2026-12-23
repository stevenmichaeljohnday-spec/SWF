#include "cp464_2012_intake.h"
#include <string.h>
/* Verified 1991 baseline identities that are not in CP463's 1989 eight.
 * These are non-executable master identity names; no native slot implied. */
static const char *const unloaded_1991[] = {
 "jake_the_snake","sgt_slaughter","animal","hawk","mr_perfect"
};
static int checked_key(const char *s,size_t cap){
 if(!s)return 0;
 for(size_t i=0;i<cap;i++){
  const unsigned char c=(unsigned char)s[i];
  if(!c)return i>0;
  if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return 0;
 }
 return 0;
}
static int checked_label(const char *s,size_t cap){
 if(!s)return 0;
 for(size_t i=0;i<cap;i++){
  unsigned char c=(unsigned char)s[i];
  if(!c)return i>0;
  if(c<32||c>126)return 0;
 }
 return 0;
}
static int digest_present(const uint8_t d[32]){
 unsigned v=0;for(size_t i=0;i<32;i++)v|=d[i];return v!=0;
}
int swf464_validate_original_intake(const swf463_catalog *catalog,
 const swf464_source_actor *actors,size_t count,swf464_intake_plan *plan){
 if(!catalog||!actors||!plan||count!=SWF464_SOURCE_ACTORS||
    catalog->master_count>SWF463_MASTER_CAP)return -1;
 swf464_intake_plan result={0};
 for(size_t i=0;i<count;i++){
  const swf464_source_actor *a=&actors[i];
  if(!checked_key(a->canonical_candidate_key,SWF463_KEY_LEN)||
     !checked_label(a->source_actor_label,SWF464_LABEL_CAP)||
     !digest_present(a->source_package_sha256)||
     !a->source_nested_archive_crc_verified||!a->source_data_sml_verified||
     a->animation_definitions!=SWF464_SOURCE_ANIMATIONS||
     (unsigned)a->complete_animations+a->partial_animations+a->empty_animations!=SWF464_SOURCE_ANIMATIONS||
     a->nonplaceholder_positions>2669u||a->placeholder_positions>2669u||
     a->nonplaceholder_positions+a->placeholder_positions!=2669u)
     return -1;
  for(size_t j=0;j<i;j++){
   if(!strcmp(a->source_actor_label,actors[j].source_actor_label)||
      !strcmp(a->canonical_candidate_key,actors[j].canonical_candidate_key)||
      !memcmp(a->source_package_sha256,actors[j].source_package_sha256,32))return -1;
  }
  int found=0;
  for(size_t m=0;m<catalog->master_count;m++){
   if(!strcmp(a->canonical_candidate_key,catalog->masters[m].canonical_key)){
    if(!catalog->masters[m].historical_identity_reviewed||!a->reviewed_existing_identity)return -1;
    result.status[i]=SWF464_ACTOR_EXISTING_IN_CP463;
    result.existing_in_cp463++;
    found=1;break;
   }
  }
  if(!found){
   for(size_t m=0;m<sizeof(unloaded_1991)/sizeof(unloaded_1991[0]);m++){
    if(!strcmp(a->canonical_candidate_key,unloaded_1991[m])){
     if(!a->reviewed_existing_identity)return -1;
     result.status[i]=SWF464_ACTOR_EXISTING_1991_UNLOADED;
     result.existing_1991_unloaded++;
     found=1;break;
    }
   }
  }
  if(!found){
   if(a->reviewed_existing_identity)return -1;
   result.status[i]=SWF464_ACTOR_NEW_CANDIDATE;
   result.new_candidates++;
  }
  result.complete_animation_pairs+=a->complete_animations;
  result.nonplaceholder_positions+=a->nonplaceholder_positions;
  result.placeholder_positions+=a->placeholder_positions;
 }
 if(result.existing_in_cp463+result.existing_1991_unloaded!=8||
    result.new_candidates!=30||result.complete_animation_pairs!=6607u||
    result.nonplaceholder_positions!=60667u||result.placeholder_positions!=40755u)
     return -1;
 /* We never enable gameplay from source reconciliation. */
 result.gameplay_enabled=0;
 *plan=result;
 return 0;
}
