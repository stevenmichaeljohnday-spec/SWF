#include "wf1989_factory_import.h"
#include "wf1989_registry.h"
#include <stdio.h>
#include <string.h>
swf_status wf1989_register_candidates(swf_catalog *catalog){
 if(!catalog||!catalog->identities||!catalog->configs)return SWF_ERR_NULL;
 if(catalog->identity_count>catalog->identity_capacity ||
    catalog->config_count>catalog->config_capacity)return SWF_ERR_ARGUMENT;
 /* Report a repeated wrestler identity as duplicate even when the catalog
  * has less than eight free slots; capacity is checked before any writes. */
 for(size_t i=0;i<8;i++){
  const wf1989_roster_entry *e=&wf1989_roster[i];
  if(swf_find_identity(catalog,e->performer_id)||
     swf_find_config(catalog,e->era_config_id))return SWF_ERR_DUPLICATE;
 }
 if(catalog->identity_capacity-catalog->identity_count<8u||
    catalog->config_capacity-catalog->config_count<8u)return SWF_ERR_CAPACITY;
 cap0_registry staging;
 cap0_wrestler storage[8];
 if(cap0_registry_init(&staging,storage,8)!=CAP0_SUCCESS)return SWF_ERR_INVALID_SOURCE;
 for(size_t i=0;i<8;i++){
  const wf1989_roster_entry *e=&wf1989_roster[i];
  cap0_wrestler *p=NULL;
  if(cap0_spawn(&staging,e->era_config_id,e->name,&p)!=CAP0_SUCCESS || !p)
     return SWF_ERR_INVALID_SOURCE;
  /* Never import an unverified 1989 actor with stock 1991 generic move bytes.
   * Explicitly unmapped moves make production combat impossible until the
   * independent animator and crosswalk certify the character. */
  memset(p->combat.input_to_move,0xFF,sizeof(p->combat.input_to_move));
  p->combat.animation_flags=0;
  p->combat.signature_move=UINT16_MAX;
  p->combat.finisher_move=UINT16_MAX;
  p->assets.sprite_frames=0;
  p->assets.animation_mapped=false;
  p->assets.collision_verified=false;
  p->assets.visually_certified=false;
  (void)snprintf(p->donor_source,sizeof(p->donor_source),"WWF Superstars 1989 CP451");
  if(cap0_validate(p,false)!=CAP0_SUCCESS||cap0_validate(p,true)==CAP0_SUCCESS)
     return SWF_ERR_INVALID_SOURCE;
 }
 for(size_t i=0;i<8;i++){
  const wf1989_roster_entry *e=&wf1989_roster[i];
  swf_status s=swf_register_identity(catalog,e->performer_id,e->name);
  if(s!=SWF_OK)return s;
  /* Id 0 denotes no certified source asset pack (the legacy 20/21 .pak files
   * are original standing-pose laboratory probes, not full runtime assets). */
  s=swf_add_configuration(catalog,e->era_config_id,e->performer_id,&storage[i],
      1989,1989,SWF_GAME_1,SWF_FED_WWF,0);
  if(s!=SWF_OK)return s;
 }
 return SWF_OK;
}
