#include "cp469_calibrated_pair.h"
#include "cp463_superstars_bridge.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char *const known[8]={"randy_savage","big_boss_man","ted_dibiase",
 "jake_the_snake","sgt_slaughter","animal","hawk","mr_perfect"};
static void actors_init(swf464_source_actor a[38]){
 for(unsigned i=0;i<38;i++){
  snprintf(a[i].source_actor_label,sizeof a[i].source_actor_label,"original_%02u",i);
  if(i<8)snprintf(a[i].canonical_candidate_key,sizeof a[i].canonical_candidate_key,"%s",known[i]);
  else snprintf(a[i].canonical_candidate_key,sizeof a[i].canonical_candidate_key,"candidate_%02u",i);
  a[i].source_package_sha256[0]=(uint8_t)(i+1);
  a[i].source_nested_archive_crc_verified=1;a[i].source_data_sml_verified=1;
  a[i].reviewed_existing_identity=(uint8_t)(i<8);
  a[i].animation_definitions=269;a[i].complete_animations=(uint16_t)(i==37?206:173);
  a[i].partial_animations=(uint16_t)(i<18);
  a[i].empty_animations=(uint16_t)(269-a[i].complete_animations-a[i].partial_animations);
  a[i].nonplaceholder_positions=(i==37?1467u:1600u);
  a[i].placeholder_positions=2669u-a[i].nonplaceholder_positions;
 }
}
static void bank_init(wf_sa_library *lib,const swf464_source_actor actors[38]){
 lib->actors=38;lib->clips=269;lib->sprites_per_actor=1093;
 lib->actor=calloc(38,sizeof *lib->actor);
 lib->clip=calloc(269,sizeof *lib->clip);
 lib->sprite=calloc((size_t)38*1093,sizeof *lib->sprite);
 assert(lib->actor&&lib->clip&&lib->sprite);
 for(unsigned a=0;a<38;a++){
  snprintf(lib->actor[a].name,sizeof lib->actor[a].name,"%s",actors[a].source_actor_label);
  for(unsigned s=0;s<1093;s++){
   wf_sa_sprite *f=&lib->sprite[(size_t)a*1093+s];
   strcpy(f->key,"0123456789abcdef");f->width41=10;f->height41=10;
   f->flags=1;
  }
  lib->sprite[(size_t)a*1093].flags=0;
  lib->sprite[(size_t)a*1093+1].flags=0;
 }
 for(unsigned c=0;c<269;c++){
  lib->clip[c].id=c;lib->clip[c].frame_count=2;
  lib->clip[c].sprite_ids[0]=0;lib->clip[c].sprite_ids[1]=1;
  lib->clip[c].source_opponent_id=-1;
 }
 lib->clip[0].source_opponent_id=1;lib->clip[1].source_opponent_id=0;
 lib->clip[2].source_opponent_id=1000;
}
static swf468_profile calibrated(const char *key,unsigned inches){
 swf468_request request={0};
 snprintf(request.canonical_key,sizeof request.canonical_key,"%s",key);
 request.billed_inches=(uint16_t)inches;
 request.base_standing_width_41=54;request.base_standing_height_41=99;
 request.source_sha256_verified=1;request.reference_pose_measured=1;
 swf468_profile p={0};assert(swf468_calibrate(&request,&p)==SWF468_OK);
 return p;
}
int main(int argc,char **argv){
 assert(argc==2||argc==3);
 swf463_catalog *catalog=calloc(1,sizeof(*catalog));assert(catalog);
 swf464_source_actor actors[38]={0};actors_init(actors);
 assert(swf463_load_superstars_registry(catalog)==0);
 swf465_plan plan={0};assert(swf465_reconcile_2012(catalog,actors,38,&plan)==0);
 wf_sa_library bank={0};bank_init(&bank,actors);
 swf469_pair_geometry geo={0};
 geo.attacker=calibrated("randy_savage",72);
 geo.victim=calibrated("big_boss_man",78);
 geo.layout=(swf467_layout){.attacker_x=25,.attacker_y=30,
   .victim_x=52,.victim_y=30,.victim_on_top=1};
 assert(geo.attacker.target_standing_height==97);
 assert(geo.victim.target_standing_height==105);
 uint32_t pixels[90*60];for(size_t i=0;i<90u*60u;i++)pixels[i]=0x141414;
 swf469_pair_result out={0};
 assert(swf469_render_calibrated_pair(catalog,actors,38,&plan,&bank,0,1,0,0,
  argv[1],&geo,pixels,90,60,90,&out)==SWF469_OK);
 assert(out.source_silhouettes_calibrated&&out.provisional_stature_present);
 assert(!out.foot_contact_certified&&!out.native_combat_enabled);
 assert(!out.pair.native_combat_enabled&&!out.pair.timing_certified);
 assert(out.pair.attacker.width==10&&out.pair.attacker.height==10);
 assert(out.pair.victim.width==11&&out.pair.victim.height==11);
 assert(out.pair.attacker.drawn_pixels&&out.pair.victim.drawn_pixels);
 if(argc==3){
  FILE *f=fopen(argv[2],"wb");assert(f);
  assert(fprintf(f,"P6\n90 60\n255\n")>0);
  for(size_t k=0;k<90u*60u;k++){
   uint32_t rgb=pixels[k];unsigned char p[3]={rgb>>16,(rgb>>8)&255, rgb&255};
   assert(fwrite(p,1,3,f)==3);
  }
  assert(fclose(f)==0);
 }
 uint32_t original[90*60];memcpy(original,pixels,sizeof pixels);
 swf469_pair_result old=out;
 /* Geometry cannot assign Savage to a Boss Man config. */
 strcpy(geo.attacker.canonical_key,"big_boss_man");
 assert(swf469_render_calibrated_pair(catalog,actors,38,&plan,&bank,0,1,0,0,
  argv[1],&geo,pixels,90,60,90,&out)==SWF469_UNREVIEWED);
 assert(!memcmp(original,pixels,sizeof pixels)&&!memcmp(&out,&old,sizeof out));
 strcpy(geo.attacker.canonical_key,"randy_savage");
 geo.attacker.target_standing_height=130; /* illegal forged approved height */
 assert(swf469_render_calibrated_pair(catalog,actors,38,&plan,&bank,0,1,0,0,
  argv[1],&geo,pixels,90,60,90,&out)==SWF469_UNREVIEWED);
 geo.attacker.target_standing_height=97;
 geo.victim.native_combat_authorized=1;
 assert(swf469_render_calibrated_pair(catalog,actors,38,&plan,&bank,0,1,0,0,
  argv[1],&geo,pixels,90,60,90,&out)==SWF469_UNREVIEWED);
 geo.victim.native_combat_authorized=0;
 assert(swf469_render_calibrated_pair(catalog,actors,38,&plan,&bank,0,20,0,0,
  argv[1],&geo,pixels,90,60,90,&out)==SWF469_UNREVIEWED);
 bank.sprite[1093].flags=1;
 assert(swf469_render_calibrated_pair(catalog,actors,38,&plan,&bank,0,1,0,0,
  argv[1],&geo,pixels,90,60,90,&out)==SWF469_SOURCE_MISSING);
 bank.sprite[1093].flags=0;
 assert(swf469_render_calibrated_pair(catalog,actors,38,&plan,&bank,0,1,2,0,
  argv[1],&geo,pixels,90,60,90,&out)==SWF469_SOURCE_MISSING);
 assert(swf469_render_calibrated_pair(catalog,actors,38,&plan,&bank,0,1,0,0,
  "/fake/root",&geo,pixels,90,60,90,&out)==SWF469_ART_MISSING);
 assert(!memcmp(original,pixels,sizeof pixels)&&!memcmp(&out,&old,sizeof out));
 /* Test original CP444 compositor still works with no new scale stage. */
 const wf_sc_draw_request legacy={0,0,0,25,30,0};
 assert(wf_sc_probe(&bank,argv[1],&legacy,90,60)==WF_SC_OK);
 free(bank.actor);free(bank.clip);free(bank.sprite);free(catalog);
 puts("CP469 PASS: authentic identity + 41%-based actor stature + paired native compositor; atomically fail-closed; gameplay OFF");
 return 0;
}
