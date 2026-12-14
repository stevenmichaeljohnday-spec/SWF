#include "cp463_superstars_bridge.h"
#include "wf1989_registry.h"
#include <string.h>

static const struct {const char *name,*key;uint8_t in_wf1991;} names[8]={
 {"Andre the Giant","andre_the_giant",0},
 {"Hulk Hogan","hulk_hogan",1},
 {"Randy Savage","randy_savage",0},
 {"Ultimate Warrior","ultimate_warrior",1},
 {"Big Boss Man","big_boss_man",1},
 {"Hacksaw Jim Duggan","hacksaw_jim_duggan",0},
 {"Honky Tonk Man","honky_tonk_man",0},
 {"Ted DiBiase","ted_dibiase",1},
};
int swf463_load_superstars_registry(swf463_catalog *c){
 if(!c)return -1;
 /* Preflight the *entire* source registry; malformed mappings must not
  * partially import identities. Avoid changing public eight-source ABI. */
 for(size_t i=0;i<8;i++){
  const wf1989_roster_entry *s=&wf1989_roster[i];
  if(!s->name||strcmp(names[i].name,s->name)||
     s->performer_id!=UINT64_C(0x1989000000000014)+i||
     s->era_config_id!=19890020u+i||s->private_pack_id!=20u+i||
     wf1989_find_config(s->era_config_id)!=s)return -1;
 }
 if(c->master_count||c->config_count||c->asset_count)return -1;
 for(size_t i=0;i<8;i++){
  swf463_master m={0};
  swf463_config cfg={0};
  memcpy(m.canonical_key,names[i].key,strlen(names[i].key)+1);
  m.historical_identity_reviewed=1;
  m.original_1991_roster_member=names[i].in_wf1991;
  if(swf463_add_master(c,&m)!=SWF463_CREATED)return -1;
  memcpy(cfg.canonical_key,m.canonical_key,strlen(m.canonical_key)+1);
  cfg.library_id=1989u;
  cfg.source_config_id=wf1989_roster[i].era_config_id;
  cfg.source_performer_id=wf1989_roster[i].performer_id;
  cfg.identity_link_reviewed=1;
  if(swf463_link_config(c,&cfg)!=SWF463_CREATED)return -1;
 }
 return 0;
}
