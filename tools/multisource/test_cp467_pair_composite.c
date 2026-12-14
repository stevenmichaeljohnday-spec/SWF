#include "cp467_pair_composite.h"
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

int main(int argc,char **argv){
 assert(argc==2||argc==3);
 swf463_catalog *cat=calloc(1,sizeof(*cat));assert(cat);
 swf464_source_actor actors[38]={0};fixture(actors);
 assert(swf463_load_superstars_registry(cat)==0);
 swf465_plan plan={0};assert(swf465_reconcile_2012(cat,actors,38,&plan)==0);
 wf_sa_library lib={0};make_bank(&lib,actors);
 const swf467_layout layout={.attacker_x=30,.attacker_y=22,.victim_x=55,.victim_y=22,.victim_on_top=1};
 uint32_t pixels[80*48];for(unsigned i=0;i<80*48;i++)pixels[i]=0x121212;
 swf467_draw_pair_result out={0};
 assert(swf467_composite_pair(cat,actors,38,&plan,&lib,0,1,0,0,
   argv[1],&layout,pixels,80,48,80,&out)==SWF467_OK);
 assert(out.attacker.drawn_pixels&&out.victim.drawn_pixels);
 assert(!out.native_combat_enabled&&!out.native_1991_move_bound&&!out.timing_certified);
 assert(!out.source.contact_damage_enabled&&!out.source.independent_native_gameplay_enabled);
 unsigned changed=0;for(unsigned i=0;i<80*48;i++)if(pixels[i]!=0x121212)changed++;
 assert(changed>0);
 if(argc==3){
  FILE *output=fopen(argv[2],"wb");assert(output);
  fprintf(output,"P6\n80 48\n255\n");
  for(unsigned i=0;i<80*48;i++){
   const uint32_t rgb=pixels[i];
   const unsigned char row[3]={(unsigned char)(rgb>>16),
     (unsigned char)(rgb>>8),(unsigned char)rgb};
   assert(fwrite(row,1,3,output)==3);
  }
  assert(fclose(output)==0);
 }
 const uint32_t old_pixels[80*48]={0}; /* snapshot per failure case */
 (void)old_pixels;
 uint32_t snapshot[80*48];memcpy(snapshot,pixels,sizeof pixels);
 swf467_draw_pair_result old_out=out;
 assert(swf467_composite_pair(cat,actors,38,&plan,&lib,0,20,0,0,
   argv[1],&layout,pixels,80,48,80,&out)==SWF467_NOT_REVIEWED);
 assert(!memcmp(pixels,snapshot,sizeof pixels)&&!memcmp(&out,&old_out,sizeof out));
 lib.sprite[(size_t)1*lib.sprites_per_actor].flags=1;
 assert(swf467_composite_pair(cat,actors,38,&plan,&lib,0,1,0,0,
   argv[1],&layout,pixels,80,48,80,&out)==SWF467_SOURCE_ABSENT);
 assert(!memcmp(pixels,snapshot,sizeof pixels)&&!memcmp(&out,&old_out,sizeof out));
 lib.sprite[(size_t)1*lib.sprites_per_actor].flags=0;
 assert(swf467_composite_pair(cat,actors,38,&plan,&lib,0,1,0,0,
   "/dev/null/unavailable",&layout,pixels,80,48,80,&out)==SWF467_RENDER_ABSENT);
 assert(!memcmp(pixels,snapshot,sizeof pixels)&&!memcmp(&out,&old_out,sizeof out));
 swf467_layout invalid=layout;invalid.attacker_flip_x=2;
 assert(swf467_composite_pair(cat,actors,38,&plan,&lib,0,1,0,0,
   argv[1],&invalid,pixels,80,48,80,&out)==SWF467_BAD);
 assert(!memcmp(pixels,snapshot,sizeof pixels)&&!memcmp(&out,&old_out,sizeof out));
 invalid=layout;invalid.victim_on_top=2;
 assert(swf467_composite_pair(cat,actors,38,&plan,&lib,0,1,0,0,
   argv[1],&invalid,pixels,80,48,80,&out)==SWF467_BAD);
 /* Original external opponent token (1000) refuses source art playback. */
 assert(swf467_composite_pair(cat,actors,38,&plan,&lib,0,1,2,0,
   argv[1],&layout,pixels,80,48,80,&out)==SWF467_SOURCE_ABSENT);
 assert(!memcmp(pixels,snapshot,sizeof pixels)&&!memcmp(&out,&old_out,sizeof out));
 free(lib.actor);free(lib.clip);free(lib.sprite);free(cat);
 puts("CP467 PASS: reviewed real-source pair, actual compositor probe/draw, no gameplay, atomic failure");
 return 0;
}
