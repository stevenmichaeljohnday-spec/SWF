#include "cp463_roster_reconcile.h"
#include <string.h>

/* Only checked lowercase ASCII keys are accepted. This is not a fuzzy-name
 * matcher; names, title belts, costumes and gimmicks cannot create aliases. */
static int valid_key(const char *text,size_t max){
 if(!text)return 0;
 for(size_t i=0;i<max;i++){
  unsigned char c=(unsigned char)text[i];
  if(!c)return i>0;
  if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'||c=='-'))return 0;
 }
 return 0;
}
static int found_master(const swf463_catalog *cat,const char *key){
 for(size_t i=0;i<cat->master_count;i++)
  if(!strcmp(cat->masters[i].canonical_key,key))return (int)i;
 return -1;
}
static int has_config(const swf463_catalog *cat,const swf463_asset *asset){
 for(size_t i=0;i<cat->config_count;i++){
  const swf463_config *c=&cat->configs[i];
  if(c->library_id==asset->library_id&&c->source_config_id==asset->source_config_id&&
     !strcmp(c->canonical_key,asset->canonical_key)&&c->identity_link_reviewed)return 1;
 }
 return 0;
}
static int valid_digest(const uint8_t digest[32]){
 unsigned acc=0;for(size_t i=0;i<32;i++)acc|=digest[i];return acc!=0;
}
swf463_result swf463_add_master(swf463_catalog *cat,const swf463_master *m){
 if(!cat||!m||cat->master_count>SWF463_MASTER_CAP||
    !valid_key(m->canonical_key,SWF463_KEY_LEN))return SWF463_INVALID;
 if(!m->historical_identity_reviewed)return SWF463_UNREVIEWED;
 int old_index=found_master(cat,m->canonical_key);
 if(old_index>=0)return cat->masters[old_index].original_1991_roster_member==
  m->original_1991_roster_member?SWF463_SOURCE_REPEAT:SWF463_CONFLICT;
 if(cat->master_count==SWF463_MASTER_CAP)return SWF463_FULL;
 cat->masters[cat->master_count++]=*m;
 return SWF463_CREATED;
}
swf463_result swf463_link_config(swf463_catalog *cat,const swf463_config *c){
 if(!cat||!c||cat->config_count>SWF463_CONFIG_CAP||
    !valid_key(c->canonical_key,SWF463_KEY_LEN)||!c->library_id||
    !c->source_config_id||!c->source_performer_id)return SWF463_INVALID;
 if(!c->identity_link_reviewed)return SWF463_UNREVIEWED;
 if(found_master(cat,c->canonical_key)<0)return SWF463_NOT_FOUND;
 for(size_t i=0;i<cat->config_count;i++){
  const swf463_config *old=&cat->configs[i];
  /* A single source config must never impersonate another master, or silently
   * shift its source performer ID. Same performer across gimmicks is allowed. */
  if(old->library_id==c->library_id&&old->source_config_id==c->source_config_id){
   if(!strcmp(old->canonical_key,c->canonical_key)&&
      old->source_performer_id==c->source_performer_id)return SWF463_SOURCE_REPEAT;
   return SWF463_CONFLICT;
  }
  if(old->library_id==c->library_id&&old->source_performer_id==c->source_performer_id&&
     strcmp(old->canonical_key,c->canonical_key))return SWF463_CONFLICT;
 }
 if(cat->config_count==SWF463_CONFIG_CAP)return SWF463_FULL;
 cat->configs[cat->config_count++]=*c;
 return SWF463_CREATED;
}
swf463_result swf463_ingest_asset(swf463_catalog *cat,const swf463_asset *a){
 if(!cat||!a||cat->asset_count>SWF463_ASSET_CAP||
    !valid_key(a->canonical_key,SWF463_KEY_LEN)||
    !valid_key(a->semantic_role,SWF463_ROLE_LEN)||
    !a->library_id||!a->source_asset_id||!a->source_config_id||
    (a->kind<SWF463_ART||a->kind>SWF463_PRESENTATION)||
    !valid_digest(a->sha256))return SWF463_INVALID;
 if(!a->source_provenance_reviewed||!a->semantic_role_reviewed)return SWF463_UNREVIEWED;
 if(!has_config(cat,a))return SWF463_NOT_FOUND;
 swf463_result classification=SWF463_CREATED;
 for(size_t i=0;i<cat->asset_count;i++){
  const swf463_asset *old=&cat->assets[i];
  if(old->library_id==a->library_id&&old->source_asset_id==a->source_asset_id){
   if(old->kind==a->kind&&!strcmp(old->canonical_key,a->canonical_key)&&
      !strcmp(old->semantic_role,a->semantic_role)&&
      !memcmp(old->sha256,a->sha256,32))return SWF463_SOURCE_REPEAT;
   return SWF463_CONFLICT;
  }
  if(strcmp(old->canonical_key,a->canonical_key)||old->kind!=a->kind)continue;
  const int same_role=!strcmp(old->semantic_role,a->semantic_role);
  /* Different mechanic roles never inherit merely because their raw bytes
   * coincide. Equal bitmaps are not evidence of equal gameplay semantics. */
  if(a->kind==SWF463_MECHANIC&&!same_role)continue;
  if(!memcmp(old->sha256,a->sha256,32))classification=SWF463_PIXEL_DUPLICATE;
  else if(same_role&&classification!=SWF463_PIXEL_DUPLICATE)
   classification=SWF463_VARIANT;
 }
 if(a->kind==SWF463_MECHANIC&&classification==SWF463_CREATED)
   classification=SWF463_NEW_MECHANIC_REVIEW;
 if(cat->asset_count==SWF463_ASSET_CAP)return SWF463_FULL;
 /* Archive source evidence even when byte-identical; the consumer can de-dup
  * payload storage, preserving auditable source references and variants. */
 cat->assets[cat->asset_count++]=*a;
 return classification;
}
int swf463_lookup_config(const swf463_catalog *cat,uint32_t library_id,
 uint32_t source_config_id,const char **canonical_key){
 if(!cat||!canonical_key||!library_id||!source_config_id)return -1;
 for(size_t i=0;i<cat->config_count;i++){
  const swf463_config *c=&cat->configs[i];
  if(c->library_id==library_id&&c->source_config_id==source_config_id&&
     c->identity_link_reviewed){*canonical_key=c->canonical_key;return 0;}
 }
 return -1;
}
