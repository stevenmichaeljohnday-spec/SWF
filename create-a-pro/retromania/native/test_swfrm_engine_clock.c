#include "swfrm_engine_clock.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"CP493 FAIL line %u: %s\n",(unsigned)__LINE__,#x);return 1;}}while(0)
static int save_sheet(const char *path,unsigned tint){
 png_image img={0};img.version=PNG_IMAGE_VERSION;
 img.width=140;img.height=140;img.format=PNG_FORMAT_RGBA;
 uint8_t *buf=calloc(140u*140u,4);if(!buf)return 0;
 for(unsigned y=22;y<116;y++)for(unsigned x=43;x<96;x++){
  size_t o=((size_t)y*140u+x)*4u;
  buf[o]=(uint8_t)tint;buf[o+1]=84;buf[o+2]=(uint8_t)(220-tint);buf[o+3]=255;
 }
 int ret=png_image_write_to_file(&img,path,0,buf,0,NULL)!=0;
 free(buf);return ret;
}
static swfrm_pair make_pair(unsigned attacker,unsigned receiver,unsigned move,
 const uint16_t *clock_a,const uint16_t *clock_b){
 swfrm_pair pair={.source_name_correspondence=1,.animator_pair_reviewed=1,
 .source_timing_authenticated=1,.source_contact_authenticated=1,
 .move_library_binding_authenticated=1,.universal_move_id=move};
 pair.attacker=(swfrm_clip){.actor_id=(uint16_t)attacker,.sprite_id=100u+attacker,
 .frame_count=1,.native_event_id=move,.durations_ticks=clock_a,
 .timing_verified=1,.move_verified=1,.paired_art_verified=1};
 pair.receiver=(swfrm_clip){.actor_id=(uint16_t)receiver,.sprite_id=100u+receiver,
 .frame_count=1,.native_event_id=move,.durations_ticks=clock_b,
 .timing_verified=1,.move_verified=1,.paired_art_verified=1};
 return pair;
}
int main(int argc,char **argv){
 CHECK(argc==2);
 char paths[4][512]={{0}};
 swfrm_frame frames[4]={{0}};swfrm_stage_actor actors[4]={{0}};
 for(unsigned i=0;i<4;i++){
  CHECK(snprintf(paths[i],sizeof(paths[i]),"%s/actor%u.png",argv[1],i)<(int)sizeof(paths[i]));
  CHECK(save_sheet(paths[i],(unsigned)(32+i*48)));
  frames[i]=(swfrm_frame){.actor_id=(uint16_t)i,.sprite_id=100u+i,.ordinal=0,
    .crop_w=140,.crop_h=140,.canvas_w=140,.canvas_h=140};
  actors[i]=(swfrm_stage_actor){.actor_id=(uint16_t)i,.sprite_id=100u+i,
   .original_sheet_png=paths[i],.foot_x=(int16_t)(55+65*i),.foot_y=190,
   .geometry_approved=1,.geometry={140,140,40,20,60,100,60,100,1}};
 }
 swfrm_bank bank={.frames=frames,.count=4,.actors=4};
 swfrm_effect_runtime match={0};
 CHECK(swfrm_effect_init(&match,&bank,actors,4)==SWFRM_EFFECT_OK);
 uint16_t duration_a[]={95},duration_b[]={95},duration_c[]={95},duration_d[]={95};
 swfrm_pair p1=make_pair(0,1,310,duration_a,duration_b);
 swfrm_pair p2=make_pair(2,3,311,duration_c,duration_d);
 swfrm_pair_sync_proof pr1={.contact={22,0,0},.release={70,0,0},
  .end_tick=95,.event_anchors_authenticated=1};
 swfrm_pair_sync_proof pr2={.contact={23,0,0},.release={71,0,0},
  .end_tick=95,.event_anchors_authenticated=1};
 swfrm_effect_authority au1={.universal_move_id=310,.attacker_actor=0,
  .receiver_actor=1,.impact_damage=60,.stun_steps=10,
  .event_identity_reviewed=1,.impact_model_reviewed=1,.lifecycle_reviewed=1};
 swfrm_effect_authority au2={.universal_move_id=311,.attacker_actor=2,
  .receiver_actor=3,.impact_damage=45,.stun_steps=5,
  .event_identity_reviewed=1,.impact_model_reviewed=1,.lifecycle_reviewed=1};
 CHECK(swfrm_effect_start(&match,&p1,&pr1,0,1,&au1)==SWFRM_EFFECT_OK);
 CHECK(swfrm_effect_start(&match,&p2,&pr2,2,3,&au2)==SWFRM_EFFECT_OK);
 swfrm_engine_clock clock={.native_frames=900};
 CHECK(swfrm_engine_clock_init(&clock,&match)==SWFRM_CLOCK_OK);
 uint8_t rgba[320u*240u*4u]={0};
 swfrm_stage_diagnostics dg[4]={{0}};swfrm_engine_tick tick={0};
 unsigned contacts[2]={0},releases[2]={0},recoveries[2]={0};
 unsigned two_source_ticks=0;
 for(unsigned native=0;native<100;native++){
  /* At frame 22, original source steps 22 AND 23 occur in ONE native
   * step. Refuse the second contact, then prove full rollback. */
  if(native==22){
   CHECK(clock.source_steps==22&&clock.fraction<SWFRM_ENGINE_PIXEL_CLOCK);
   match.actors[3].impacts_received=UINT32_MAX;
   uint8_t before[320u*240u*4u];memset(rgba,0xA7,sizeof rgba);
   memcpy(before,rgba,sizeof before);
   swfrm_effect_runtime snapshot=match;
   swfrm_engine_clock clock_before=clock;
   tick.native_frame=UINT64_MAX;
   int rc=swfrm_engine_clock_step(&clock,&match,NULL,0,rgba,sizeof rgba,dg,4,&tick);
   CHECK(rc==SWFRM_CLOCK_UNVERIFIED);
   CHECK(!memcmp(&snapshot,&match,sizeof match));
   CHECK(!memcmp(&clock_before,&clock,sizeof clock));
   CHECK(!memcmp(before,rgba,sizeof rgba)&&tick.native_frame==UINT64_MAX);
   match.actors[3].impacts_received=0;
  }
  if(native==30){
   const char *original=match.coordinator.actors[1].original_sheet_png;
   match.coordinator.actors[1].original_sheet_png="/definitely-not-present-cp493.png";
   swfrm_engine_clock before=clock;
   uint16_t health=match.actors[1].health;
   tick.native_frame=UINT64_MAX;
   CHECK(swfrm_engine_clock_step(&clock,&match,NULL,0,rgba,sizeof rgba,dg,4,&tick)==SWFRM_CLOCK_RENDER_FAILED);
   CHECK(clock.native_frames==before.native_frames&&clock.source_steps==before.source_steps);
   CHECK(match.actors[1].health==health&&tick.native_frame==UINT64_MAX);
   match.coordinator.actors[1].original_sheet_png=original;
  }
  CHECK(swfrm_engine_clock_step(&clock,&match,NULL,0,rgba,sizeof rgba,dg,4,&tick)==SWFRM_CLOCK_OK);
  CHECK(tick.native_frame==native&&clock.native_frames==native+1);
  uint64_t math_steps=0;uint32_t math_rem=0;
  CHECK(swfrm_engine_clock_expected(native+1,&math_steps,&math_rem)==SWFRM_CLOCK_OK);
  CHECK(clock.source_steps==math_steps&&clock.fraction==math_rem);
  CHECK(match.coordinator.game_step==clock.source_steps);
  CHECK(tick.source_steps_advanced==1||tick.source_steps_advanced==2);
  two_source_ticks+=(tick.source_steps_advanced==2);
  for(size_t e=0;e<tick.event_count;e++){
   const swfrm_coord_event *evt=&tick.events[e];
   CHECK(evt->action_slot<=1);
   if(evt->kind==SWFRM_EVENT_CONTACT)contacts[evt->action_slot]++;
   else if(evt->kind==SWFRM_EVENT_RELEASE)releases[evt->action_slot]++;
   else if(evt->kind==SWFRM_EVENT_RECOVERY)recoveries[evt->action_slot]++;
   else CHECK(0);
  }
  if(native==22){
   CHECK(tick.source_steps_advanced==2&&tick.first_source_step==22&&tick.final_source_step==23);
   CHECK(tick.event_count==2&&tick.events[0].game_step==22&&tick.events[1].game_step==23);
   CHECK(tick.events[0].kind==SWFRM_EVENT_CONTACT&&tick.events[1].kind==SWFRM_EVENT_CONTACT);
   CHECK(match.actors[1].health==940&&match.actors[3].health==955);
  }
  if(native==0||native==22||native==44||native==90){
   char filename[512];CHECK(snprintf(filename,sizeof filename,"%s/engine_%03u.rgba",argv[1],native)<(int)sizeof filename);
   FILE *f=fopen(filename,"wb");CHECK(f&&fwrite(rgba,1,sizeof rgba,f)==sizeof rgba);
   CHECK(fclose(f)==0);
  }
 }
 CHECK(two_source_ticks==4); /* 100 * (60 * 448 * 272 / 7e6) = 104.448 */
 CHECK(clock.source_steps==104&&match.coordinator.game_step==104);
 CHECK(match.actors[1].health==940&&match.actors[3].health==955);
 for(unsigned a=0;a<2;a++)CHECK(contacts[a]==1&&releases[a]==1&&recoveries[a]==1);
 uint64_t steps=UINT64_MAX;uint32_t rem=UINT32_MAX;
 CHECK(swfrm_engine_clock_expected(UINT64_MAX,&steps,&rem)==SWFRM_CLOCK_BAD);
 swfrm_engine_clock corrupt=clock;corrupt.fraction++;
 CHECK(swfrm_engine_clock_step(&corrupt,&match,NULL,0,rgba,sizeof rgba,dg,4,&tick)==SWFRM_CLOCK_UNVERIFIED);
 corrupt=clock;corrupt.source_steps--;
 CHECK(swfrm_engine_clock_step(&corrupt,&match,NULL,0,rgba,sizeof rgba,dg,4,&tick)==SWFRM_CLOCK_BAD);
 puts("CP493 PASS: 100 native frames, 104 source steps, all two-actor contacts preserved across 2-to-1 tick, full two-substep rollback, exact rational clocks");
 return 0;
}
