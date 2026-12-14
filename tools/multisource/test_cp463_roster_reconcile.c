#include "cp463_roster_reconcile.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *keys[8]={"andre_the_giant","hulk_hogan","randy_savage",
 "ultimate_warrior","big_boss_man","hacksaw_jim_duggan","honky_tonk_man","ted_dibiase"};
static swf463_config configured(unsigned i,uint32_t library,uint32_t config){
 swf463_config c={0};
 snprintf(c.canonical_key,sizeof(c.canonical_key),"%s",keys[i]);
 c.library_id=library;c.source_config_id=config;
 c.source_performer_id=(uint64_t)100000+library*100+i;
 c.identity_link_reviewed=1;return c;
}
static swf463_asset sample(unsigned i,uint32_t lib,uint32_t cfg,uint32_t asset,
   swf463_kind kind,const char *role,unsigned byte){
 swf463_asset a={0};
 snprintf(a.canonical_key,sizeof(a.canonical_key),"%s",keys[i]);
 snprintf(a.semantic_role,sizeof(a.semantic_role),"%s",role);
 a.library_id=lib;a.source_config_id=cfg;a.source_asset_id=asset;
 a.kind=kind;a.sha256[0]=(uint8_t)byte;
 a.sha256[31]=(uint8_t)(byte^0x55);
 a.source_provenance_reviewed=1;a.semantic_role_reviewed=1;return a;
}
int main(void){
 swf463_catalog *cat=calloc(1,sizeof(*cat));assert(cat);
 /* Existing 1991 identities are explicit reviewed facts; neither source actor
  * ID nor native actor-table index is guessed from a human-readable name. */
 for(unsigned i=0;i<8;i++){
  swf463_master m={0};snprintf(m.canonical_key,sizeof(m.canonical_key),"%s",keys[i]);
  m.historical_identity_reviewed=1;
  m.original_1991_roster_member=(i==1||i==3||i==4||i==7);
  assert(swf463_add_master(cat,&m)==SWF463_CREATED);
  assert(swf463_add_master(cat,&m)==SWF463_SOURCE_REPEAT);
  swf463_config c=configured(i,1989u,19890020u+i);
  assert(swf463_link_config(cat,&c)==SWF463_CREATED);
  assert(swf463_link_config(cat,&c)==SWF463_SOURCE_REPEAT);
  const char *key="unchanged";
  assert(swf463_lookup_config(cat,1989u,c.source_config_id,&key)==0&&
     strcmp(key,keys[i])==0);
 }
 assert(cat->master_count==8&&cat->config_count==8);
 /* A new gimmick/source game aliases an existing master, not a new wrestler. */
 swf463_config hollywood=configured(1,2012,20120017); 
 assert(swf463_link_config(cat,&hollywood)==SWF463_CREATED);
 assert(cat->master_count==8&&cat->config_count==9);
 swf463_config forged=configured(0,1989,19890021);
 assert(swf463_link_config(cat,&forged)==SWF463_CONFLICT);
 swf463_config swapped=configured(0,1989,19890055);
 swapped.source_performer_id=100000u+1989u*100u+1u;
 assert(swf463_link_config(cat,&swapped)==SWF463_CONFLICT);
 swf463_config unreviewed=configured(0,2012,20120070);unreviewed.identity_link_reviewed=0;
 assert(swf463_link_config(cat,&unreviewed)==SWF463_UNREVIEWED);
 swf463_config outsider=configured(0,2012,20120071);
 snprintf(outsider.canonical_key,sizeof(outsider.canonical_key),"invented_wrestler");
 assert(swf463_link_config(cat,&outsider)==SWF463_NOT_FOUND);
 swf463_asset art=sample(1,1989,19890021,1,SWF463_ART,"standing",1);
 assert(swf463_ingest_asset(cat,&art)==SWF463_CREATED);
 assert(swf463_ingest_asset(cat,&art)==SWF463_SOURCE_REPEAT);
 swf463_asset art_other=sample(1,2012,20120017,2,SWF463_ART,"standing",1);
 assert(swf463_ingest_asset(cat,&art_other)==SWF463_PIXEL_DUPLICATE);
 art_other.source_asset_id=3;art_other.sha256[0]=5;
 assert(swf463_ingest_asset(cat,&art_other)==SWF463_VARIANT);
 assert(cat->master_count==8);
 swf463_asset original=sample(1,1989,19890021,4,SWF463_MECHANIC,"body_slam",9);
 assert(swf463_ingest_asset(cat,&original)==SWF463_NEW_MECHANIC_REVIEW);
 swf463_asset reanimation=sample(1,2012,20120017,5,SWF463_MECHANIC,"body_slam",10);
 assert(swf463_ingest_asset(cat,&reanimation)==SWF463_VARIANT);
 swf463_asset signature=sample(1,2012,20120017,6,SWF463_MECHANIC,"new_signature",11);
 assert(swf463_ingest_asset(cat,&signature)==SWF463_NEW_MECHANIC_REVIEW);
 swf463_asset semantic_collision=sample(1,2012,20120017,10,SWF463_MECHANIC,
   "unrelated_new_move",9);
 assert(swf463_ingest_asset(cat,&semantic_collision)==SWF463_NEW_MECHANIC_REVIEW);
 assert(cat->asset_count==7);
 /* Unseen source config cannot import a wrestler, even with plausible name. */
 swf463_asset duggan=sample(5,1989,19890025,7,SWF463_ART,"standing",12);
 assert(swf463_ingest_asset(cat,&duggan)==SWF463_CREATED);
 swf463_asset unknown=sample(5,2012,20000000,8,SWF463_ART,"standing",13);
 assert(swf463_ingest_asset(cat,&unknown)==SWF463_NOT_FOUND);
 swf463_asset not_evidence=sample(5,1989,19890025,9,SWF463_ART,"standing",14);
 not_evidence.source_provenance_reviewed=0;
 assert(swf463_ingest_asset(cat,&not_evidence)==SWF463_UNREVIEWED);
 swf463_asset mutated=art;mutated.sha256[0]=199;
 assert(swf463_ingest_asset(cat,&mutated)==SWF463_CONFLICT);
 swf463_asset reused_different_master=sample(5,1989,19890025,1,SWF463_ART,"standing",15);
 assert(swf463_ingest_asset(cat,&reused_different_master)==SWF463_CONFLICT);
 /* Synthetic large character-independent pass: 38 incoming assets across the
  * eight reviewed aliases produce zero accidental duplicate masters. This is
  * NOT a claim about completeness or identities of real 2012 content. */
 for(unsigned n=0;n<38;n++){
  const unsigned i=n%8;const uint32_t cfg=20121000u+i;
  swf463_config c=configured(i,2012,cfg);
  swf463_result cr=swf463_link_config(cat,&c);
  assert(cr==SWF463_CREATED||cr==SWF463_SOURCE_REPEAT);
  swf463_asset candidate=sample(i,2012,cfg,3000+n,SWF463_ANIMATION,
    "recovery",n+30);
  assert(swf463_ingest_asset(cat,&candidate)==
    (n<8?SWF463_CREATED:SWF463_VARIANT));
 }
 assert(cat->master_count==8&&cat->asset_count==46);
 swf463_master bad={0};strcpy(bad.canonical_key,"hulk hogan");
 bad.historical_identity_reviewed=1;
 assert(swf463_add_master(cat,&bad)==SWF463_INVALID);
 swf463_catalog *cap=calloc(1,sizeof(*cap));assert(cap);
 cap->master_count=SWF463_MASTER_CAP+1;
 assert(swf463_add_master(cap,&bad)==SWF463_INVALID);
 free(cap);free(cat);
 puts("CP463 PASS: 8 canonical identities, config aliases, deduplicated asset roles, 38 synthetic imports, fail-closed protection");
 return 0;
}
