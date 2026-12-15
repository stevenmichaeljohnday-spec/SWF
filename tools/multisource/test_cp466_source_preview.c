#include "cp466_source_preview.h"
#include "cp463_superstars_bridge.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char *known[8]={"randy_savage","big_boss_man","ted_dibiase",
 "jake_the_snake","sgt_slaughter","animal","hawk","mr_perfect"};
static void fixture(swf464_source_actor a[38]){
 for(unsigned i=0;i<38;i++){
  snprintf(a[i].source_actor_label,sizeof a[i].source_actor_label,"original_%02u",i);
  if(i<8)snprintf(a[i].canonical_candidate_key,sizeof a[i].canonical_candidate_key,"%s",known[i]);
  else snprintf(a[i].canonical_candidate_key,sizeof a[i].canonical_candidate_key,"candidate_%02u",i);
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
}
static void make_bank(wf_sa_library *lib,const swf464_source_actor actors[38]){
 lib->actors=38;lib->clips=269;lib->sprites_per_actor=1093;
 lib->actor=calloc(lib->actors,sizeof(*lib->actor));
 lib->clip=calloc(lib->clips,sizeof(*lib->clip));
 lib->sprite=calloc((size_t)lib->actors*lib->sprites_per_actor,sizeof(*lib->sprite));
 assert(lib->actor&&lib->clip&&lib->sprite);
 for(unsigned a=0;a<38;a++){
  snprintf(lib->actor[a].name,sizeof(lib->actor[a].name),"%s",actors[a].source_actor_label);
  for(unsigned s=0;s<lib->sprites_per_actor;s++){
   wf_sa_sprite *f=&lib->sprite[(size_t)a*lib->sprites_per_actor+s];
   strcpy(f->key,"0123456789abcdef");f->width41=10;f->height41=10;
   f->flags=1; /* missing sprite by default, never borrowed */
  }
  lib->sprite[(size_t)a*lib->sprites_per_actor].flags=0;
  lib->sprite[(size_t)a*lib->sprites_per_actor+1].flags=0;
 }
 for(unsigned i=0;i<lib->clips;i++){
  lib->clip[i].id=i;lib->clip[i].frame_count=2;
  lib->clip[i].sprite_ids[0]=0;lib->clip[i].sprite_ids[1]=1;
  lib->clip[i].source_opponent_id=-1;
 }
 lib->clip[0].source_opponent_id=1;
 lib->clip[1].source_opponent_id=0;
 lib->clip[2].source_opponent_id=1000; /* original external actor token */
}
int main(void){
 swf463_catalog *cat=calloc(1,sizeof(*cat));assert(cat);
 swf464_source_actor actors[38]={0};fixture(actors);
 assert(swf463_load_superstars_registry(cat)==0);
 swf465_plan plan={0};assert(swf465_reconcile_2012(cat,actors,38,&plan)==0);
 wf_sa_library lib={0};make_bank(&lib,actors);
 swf466_pair_preview out={0};
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,1,0,0,&out)==SWF466_OK);
 assert(!strcmp(out.attacker.canonical_key,"randy_savage"));
 assert(!strcmp(out.victim.canonical_key,"big_boss_man"));
 assert(out.attacker.source_config_id==20120001u&&out.victim.source_config_id==20120002u);
 assert(!out.independent_native_gameplay_enabled&&!out.contact_damage_enabled&&!out.source_timing_certified);
 assert(out.attacker.source_frame.original_animation_id==0);
 assert(out.victim.source_frame.original_animation_id==1);
 swf466_pair_preview snapshot=out;
 /* The thirty unreviewed characters cannot obtain animation authority. */
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,20,0,0,&out)==SWF466_UNREVIEWED);
 assert(!memcmp(&out,&snapshot,sizeof out));
 /* Source paired-frame missing is a hard stop, never stock actor fallback. */
 lib.sprite[(size_t)1*lib.sprites_per_actor].flags=1;
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,1,0,0,&out)==SWF466_PLACEHOLDER);
 assert(!memcmp(&out,&snapshot,sizeof out));
 lib.sprite[(size_t)1*lib.sprites_per_actor].flags=0;
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,1,2,0,&out)==SWF466_EXTERNAL);
 /* The source art digest is checked against registered CP465 evidence. */
 actors[0].source_package_sha256[0]=0xff;
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,1,0,0,&out)==SWF466_UNREVIEWED);
 actors[0].source_package_sha256[0]=1;
 strcpy(lib.actor[0].name,"someone_else");
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,1,0,0,&out)==SWF466_MISSING);
 strcpy(lib.actor[0].name,actors[0].source_actor_label);
 /* Bad count, self-match and unknown event cannot sneak past the read-only gate. */
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,0,0,0,&out)==SWF466_INVALID);
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,1,269,0,&out)==SWF466_INVALID);
 assert(swf466_preview_pair(cat,actors,38,&plan,&lib,0,1,0,3,&out)==SWF466_MISSING);
 assert(swf466_preview_pair(cat,actors,37,&plan,&lib,0,1,0,0,&out)==SWF466_INVALID);
 assert(!memcmp(&out,&snapshot,sizeof out));
 free(lib.actor);free(lib.clip);free(lib.sprite);free(cat);
 puts("CP466 PASS: authentic-identity art aliases, isolated source paired-frame preview, strict no-playability and no-fallback gates");
}
