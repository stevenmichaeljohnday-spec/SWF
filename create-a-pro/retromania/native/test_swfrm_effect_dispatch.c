#include "swfrm_effect_dispatch.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define REQUIRE(x) do {if(!(x)){fprintf(stderr,"CP492 FAIL %u %s\n",(unsigned)__LINE__,#x);return 1;}}while(0)
static int sheet(const char *path,unsigned frames,unsigned tint){
 png_image image={0};image.version=PNG_IMAGE_VERSION;
 image.width=frames*140;image.height=140;image.format=PNG_FORMAT_RGBA;
 size_t size=(size_t)image.width*image.height*4;
 uint8_t *rgba=calloc(1,size);if(!rgba)return 0;
 for(unsigned frame=0;frame<frames;frame++)
  for(unsigned y=22;y<116;y++)for(unsigned x=43;x<96;x++){
   size_t index=((size_t)y*image.width+frame*140+x)*4;
   rgba[index]=(uint8_t)(tint+frame*5);
   rgba[index+1]=(uint8_t)(90+frame*5);
   rgba[index+2]=(uint8_t)(130+frame*5);
   rgba[index+3]=255;
  }
 int ok=png_image_write_to_file(&image,path,0,rgba,0,NULL)!=0;
 free(rgba);return ok;
}
static swfrm_pair pair(uint16_t a,uint16_t b,uint32_t move,
 uint16_t na,uint16_t nb,const uint16_t *ta,const uint16_t *tb){
 swfrm_pair p={.source_name_correspondence=1,.animator_pair_reviewed=1,
  .source_timing_authenticated=1,.source_contact_authenticated=1,
  .move_library_binding_authenticated=1,.universal_move_id=move};
 p.attacker=(swfrm_clip){.actor_id=a,.sprite_id=(uint32_t)100+a,.frame_count=na,
  .native_event_id=move,.durations_ticks=ta,.timing_verified=1,
  .move_verified=1,.paired_art_verified=1};
 p.receiver=(swfrm_clip){.actor_id=b,.sprite_id=(uint32_t)100+b,.frame_count=nb,
  .native_event_id=move,.durations_ticks=tb,.timing_verified=1,
  .move_verified=1,.paired_art_verified=1};
 return p;
}
int main(int argc,char **argv){
 REQUIRE(argc==2);
 const unsigned lengths[]={3,5,4,3};
 char files[4][512]={{0}};
 swfrm_frame frames[15]={{0}}; size_t offset=0;
 swfrm_stage_actor actors[4]={{0}};
 for(unsigned a=0;a<4;a++){
  REQUIRE(snprintf(files[a],sizeof files[a],"%s/actor%u.png",argv[1],a)<(int)sizeof files[a]);
  REQUIRE(sheet(files[a],lengths[a],(unsigned)(50+a*45)));
  for(unsigned i=0;i<lengths[a];i++)frames[offset++]=(swfrm_frame){
   .actor_id=(uint16_t)a,.sprite_id=100+a,.ordinal=(uint16_t)i,
   .sheet_x=(uint16_t)(140*i),.crop_w=140,.crop_h=140,.canvas_w=140,.canvas_h=140};
  actors[a]=(swfrm_stage_actor){.actor_id=(uint16_t)a,.sprite_id=100+a,
   .original_sheet_png=files[a],.foot_x=(int16_t)(55+65*a),.foot_y=190,
   .geometry_approved=1,.geometry={140,140,40,20,60,100,60,100,1}};
 }
 REQUIRE(offset==15);
 swfrm_bank bank={.frames=frames,.count=15,.actors=4};
 swfrm_effect_runtime match={0};
 REQUIRE(swfrm_effect_init(&match,&bank,actors,4)==SWFRM_EFFECT_OK);
 uint16_t a1[]={2,3,2},b1[]={1,1,1,2,4};
 uint16_t a2[]={1,2,1,2},b2[]={2,1,3};
 swfrm_pair p1=pair(0,1,241,3,5,a1,b1);
 swfrm_pair p2=pair(2,3,242,4,3,a2,b2);
 swfrm_pair_sync_proof proof1={.contact={2,1,2},.release={6,2,4},
  .end_tick=9,.event_anchors_authenticated=1,.attacker_terminal_hold_authenticated=1};
 swfrm_pair_sync_proof proof2={.contact={2,1,1},.release={5,3,2},
  .end_tick=6,.event_anchors_authenticated=1};
 swfrm_effect_authority auth1={.universal_move_id=241,.attacker_actor=0,
  .receiver_actor=1,.impact_damage=60,.stun_steps=4,
  .event_identity_reviewed=1,.impact_model_reviewed=1,.lifecycle_reviewed=1};
 swfrm_effect_authority auth2={.universal_move_id=242,.attacker_actor=2,
  .receiver_actor=3,.impact_damage=40,.stun_steps=2,
  .event_identity_reviewed=1,.impact_model_reviewed=1,.lifecycle_reviewed=1};
 /* No association automatically authorizes effect state: manual fixture gates. */
 swfrm_effect_authority invalid=auth1; invalid.impact_model_reviewed=0;
 REQUIRE(swfrm_effect_start(&match,&p1,&proof1,0,1,&invalid)==SWFRM_EFFECT_UNVERIFIED);
 REQUIRE(match.coordinator.game_step==0&&!match.authority_present[0]);
 REQUIRE(swfrm_effect_start(&match,&p1,&proof1,0,1,&auth1)==SWFRM_EFFECT_OK);
 REQUIRE(swfrm_effect_start(&match,&p1,&proof1,0,1,&auth1)==SWFRM_EFFECT_UNVERIFIED);
 REQUIRE(swfrm_effect_start(&match,&p2,&proof2,2,3,&auth2)==SWFRM_EFFECT_OK);
 unsigned count_contact[2]={0},count_release[2]={0},count_recovery[2]={0};
 uint8_t rgba[320u*240u*4u];
 swfrm_stage_diagnostics diag[4]={{0}};
 swfrm_effect_sample sample={0};
 for(unsigned tick=0;tick<10;tick++){
  if(tick==3){
   const char *original=match.coordinator.actors[3].original_sheet_png;
   match.coordinator.actors[3].original_sheet_png="/missing-CP492-stage.png";
   memset(rgba,0x4A,sizeof rgba);sample.stage.game_step=UINT32_MAX;
   swfrm_effect_runtime snapshot=match;
   REQUIRE(swfrm_effect_step(&match,NULL,0,rgba,sizeof rgba,diag,4,&sample)==SWFRM_EFFECT_RENDER_FAILED);
   REQUIRE(match.coordinator.game_step==3&&sample.stage.game_step==UINT32_MAX&&rgba[0]==0x4A);
   REQUIRE(match.actors[1].health==snapshot.actors[1].health&&
           match.actors[3].health==snapshot.actors[3].health&&
           match.actors[1].stun_remaining==snapshot.actors[1].stun_remaining);
   match.coordinator.actors[3].original_sheet_png=original;
  }
  REQUIRE(swfrm_effect_step(&match,NULL,0,rgba,sizeof rgba,diag,4,&sample)==SWFRM_EFFECT_OK);
  REQUIRE(sample.stage.game_step==tick&&match.coordinator.game_step==tick+1);
  for(unsigned a=0;a<4;a++)REQUIRE(diag[a].composited_pixels>2500);
  for(size_t e=0;e<sample.stage.event_count;e++){
   const swfrm_coord_event *evt=&sample.stage.events[e];
   REQUIRE(evt->action_slot<2&&evt->game_step==tick);
   if(evt->kind==SWFRM_EVENT_CONTACT)count_contact[evt->action_slot]++;
   else if(evt->kind==SWFRM_EVENT_RELEASE)count_release[evt->action_slot]++;
   else if(evt->kind==SWFRM_EVENT_RECOVERY)count_recovery[evt->action_slot]++;
   else REQUIRE(0);
  }
  if(tick==2){
   REQUIRE(sample.stage.event_count==2&&sample.health_changed[1]&&sample.health_changed[3]);
   REQUIRE(match.actors[1].health==940&&match.actors[3].health==960);
   REQUIRE(match.actors[1].stun_remaining==4&&match.actors[3].stun_remaining==2);
  }
  if(tick==5)REQUIRE(!match.authority_present[1]&&match.authority_present[0]);
  if(tick==8)REQUIRE(!match.authority_present[0]);
  if(tick==0||tick==2||tick==5||tick==8){
   char out[512];REQUIRE(snprintf(out,sizeof out,"%s/effect_%02u.rgba",argv[1],tick)<(int)sizeof out);
   FILE *fp=fopen(out,"wb");REQUIRE(fp&&fwrite(rgba,1,sizeof rgba,fp)==sizeof rgba);
   REQUIRE(!fclose(fp));
  }
 }
 REQUIRE(match.actors[1].health==940&&match.actors[3].health==960);
 REQUIRE(match.actors[1].stun_remaining==0&&match.actors[3].stun_remaining==0);
 REQUIRE(match.actors[1].impacts_received==1&&match.actors[3].impacts_received==1);
 REQUIRE(match.actors[1].releases_received==1&&match.actors[3].releases_received==1);
 REQUIRE(match.actors[1].recoveries_received==1&&match.actors[3].recoveries_received==1);
 for(unsigned i=0;i<2;i++)REQUIRE(count_contact[i]==1&&count_release[i]==1&&count_recovery[i]==1);
 /* Tampering with event authority after start blocks the entire step. */
 REQUIRE(swfrm_effect_start(&match,&p1,&proof1,0,1,&auth1)==SWFRM_EFFECT_OK);
 match.active_authorities[0].receiver_actor=3;
 memset(rgba,0xA9,sizeof rgba);sample.stage.game_step=999;
 REQUIRE(swfrm_effect_step(&match,NULL,0,rgba,sizeof rgba,diag,4,&sample)==SWFRM_EFFECT_UNVERIFIED);
 REQUIRE(match.coordinator.game_step==10&&rgba[0]==0xA9&&sample.stage.game_step==999);
 match.active_authorities[0]=auth1;
 match.active_authorities[0].impact_damage=1000;
 for(unsigned tick=0;tick<9;tick++){
  REQUIRE(swfrm_effect_step(&match,NULL,0,rgba,sizeof rgba,diag,4,&sample)==SWFRM_EFFECT_OK);
  if(tick==2)REQUIRE(match.actors[1].health==0);
 }
 REQUIRE(match.actors[1].health==0&&match.actors[1].impacts_received==2);
 REQUIRE(match.actors[1].releases_received==2&&match.actors[1].recoveries_received==2);
 swfrm_effect_authority forged=auth2;
 forged.impact_damage=1001;
 REQUIRE(swfrm_effect_start(&match,&p2,&proof2,2,3,&forged)==SWFRM_EFFECT_UNVERIFIED);
 forged=auth2;forged.attacker_actor=1;
 REQUIRE(swfrm_effect_start(&match,&p2,&proof2,2,3,&forged)==SWFRM_EFFECT_UNVERIFIED);
 puts("CP492 PASS: four-actor guarded effect dispatch, atomic health/stun, dual contact, lifecycle, render rollback, event refusal, zero-floor damage; synthetic-only values");
 return 0;
}
