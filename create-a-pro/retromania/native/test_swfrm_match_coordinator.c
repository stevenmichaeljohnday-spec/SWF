#include "swfrm_match_coordinator.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"CP491 FAIL %u: %s\n",(unsigned)__LINE__,#x);return 1;}}while(0)
static int sheet(const char *path,unsigned count,unsigned tint){
 png_image image={0};image.version=PNG_IMAGE_VERSION;
 image.width=count*140;image.height=140;image.format=PNG_FORMAT_RGBA;
 size_t bytes=(size_t)image.width*image.height*4;
 uint8_t *pixels=calloc(1,bytes);if(!pixels)return 0;
 for(unsigned k=0;k<count;k++)for(unsigned y=22;y<116;y++)for(unsigned x=43;x<96;x++){
  size_t offset=((size_t)y*image.width+k*140+x)*4;
  pixels[offset]=(uint8_t)(tint+5*k);pixels[offset+1]=(uint8_t)(72+7*k);
  pixels[offset+2]=(uint8_t)(110+5*k);pixels[offset+3]=255;
 }
 int result=png_image_write_to_file(&image,path,0,pixels,0,NULL)!=0;
 free(pixels);return result;
}
static swfrm_pair make_pair(uint16_t attacker,uint16_t receiver,
 uint32_t sprite_attacker,uint32_t sprite_receiver,uint16_t frames_attacker,
 uint16_t frames_receiver,uint32_t move,const uint16_t *dur_a,const uint16_t *dur_b){
 swfrm_pair pair={.source_name_correspondence=1,.animator_pair_reviewed=1,
 .source_timing_authenticated=1,.source_contact_authenticated=1,
 .move_library_binding_authenticated=1,.universal_move_id=move};
 pair.attacker=(swfrm_clip){.actor_id=attacker,.sprite_id=sprite_attacker,
 .frame_count=frames_attacker,.native_event_id=move,.durations_ticks=dur_a,
 .timing_verified=1,.move_verified=1,.paired_art_verified=1};
 pair.receiver=(swfrm_clip){.actor_id=receiver,.sprite_id=sprite_receiver,
 .frame_count=frames_receiver,.native_event_id=move,.durations_ticks=dur_b,
 .timing_verified=1,.move_verified=1,.paired_art_verified=1};
 return pair;
}
int main(int argc,char **argv){
 CHECK(argc==2);
 char names[4][512]={0};const unsigned lengths[4]={3,5,4,3};
 swfrm_frame frames[15]={0};size_t index=0;
 for(unsigned actor=0;actor<4;actor++){
  CHECK(snprintf(names[actor],sizeof names[actor],"%s/actor%u.png",argv[1],actor)<(int)sizeof names[actor]);
  CHECK(sheet(names[actor],lengths[actor],(unsigned)(40+actor*49)));
  for(unsigned ord=0;ord<lengths[actor];ord++){
   frames[index++]=(swfrm_frame){.actor_id=(uint16_t)actor,.sprite_id=100u+actor,
    .ordinal=(uint16_t)ord,.sheet_x=(uint16_t)(140*ord),.crop_w=140,.crop_h=140,
    .canvas_w=140,.canvas_h=140};
  }
 }
 CHECK(index==15);
 swfrm_bank bank={.frames=frames,.count=15,.actors=4};
 swfrm_stage_actor actors[4]={0};
 for(unsigned i=0;i<4;i++){
  actors[i]=(swfrm_stage_actor){.actor_id=(uint16_t)i,.sprite_id=100+i,
   .original_sheet_png=names[i],.foot_x=(int16_t)(55+65*i),
   .foot_y=190,.geometry_approved=1,
   .geometry={140,140,40,20,60,100,60,100,1}};
 }
 swfrm_match_coordinator match={0};
 CHECK(swfrm_coord_init(&match,&bank,actors,4)==SWFRM_COORD_OK);
 uint16_t a1[]={2,3,2},b1[]={1,1,1,2,4};
 uint16_t a2[]={1,2,1,2},b2[]={2,1,3};
 swfrm_pair first=make_pair(0,1,100,101,3,5,241,a1,b1);
 swfrm_pair second=make_pair(2,3,102,103,4,3,242,a2,b2);
 swfrm_pair_sync_proof p1={.contact={2,1,2},.release={6,2,4},
   .end_tick=9,.event_anchors_authenticated=1,.attacker_terminal_hold_authenticated=1};
 swfrm_pair_sync_proof p2={.contact={2,1,1},.release={5,3,2},
   .end_tick=6,.event_anchors_authenticated=1};
 CHECK(swfrm_coord_start(&match,&first,&p1,0,1)==SWFRM_COORD_OK);
 CHECK(swfrm_coord_start(&match,&first,&p1,0,1)==SWFRM_COORD_BUSY);
 CHECK(swfrm_coord_start(&match,&second,&p2,2,3)==SWFRM_COORD_OK);
 CHECK(swfrm_coord_start(&match,&second,&p2,2,3)==SWFRM_COORD_BUSY);
 uint8_t stage[320u*240u*4u];
 swfrm_stage_diagnostics diag[4]={{0}};
 swfrm_coord_sample sample={0};
 unsigned contacts[2]={0},releases[2]={0},recoveries[2]={0};
 for(unsigned tick=0;tick<11;tick++){
  if(tick==3){
   const char *saved=match.actors[3].original_sheet_png;
   match.actors[3].original_sheet_png="/this-sheet-must-not-exist.png";
   memset(stage,0xCA,sizeof stage);sample.game_step=999;
   CHECK(swfrm_coord_step(&match,NULL,0,stage,sizeof stage,diag,4,&sample)==SWFRM_COORD_RENDER_ERROR);
   CHECK(match.game_step==3&&stage[0]==0xCA&&sample.game_step==999);
   match.actors[3].original_sheet_png=saved;
  }
  CHECK(swfrm_coord_step(&match,NULL,0,stage,sizeof stage,diag,4,&sample)==SWFRM_COORD_OK);
  CHECK(sample.game_step==tick&&match.game_step==tick+1);
  for(unsigned k=0;k<4;k++)CHECK(diag[k].composited_pixels>3000);
  for(size_t e=0;e<sample.event_count;e++){
   const swfrm_coord_event *event=&sample.events[e];
   CHECK(event->game_step==tick&&event->action_slot<2);
   if(event->kind==SWFRM_EVENT_CONTACT)contacts[event->action_slot]++;
   else if(event->kind==SWFRM_EVENT_RELEASE)releases[event->action_slot]++;
   else if(event->kind==SWFRM_EVENT_RECOVERY)recoveries[event->action_slot]++;
   else CHECK(0);
  }
  if(tick==2)CHECK(sample.event_count==2);
  if(tick==5)CHECK(sample.active_action_count==1);
  if(tick==8)CHECK(sample.active_action_count==0);
  if(tick==0||tick==2||tick==5||tick==8){
   char file[512];CHECK(snprintf(file,sizeof file,"%s/match_%02u.rgba",argv[1],tick)<(int)sizeof file);
   FILE *fp=fopen(file,"wb");CHECK(fp&&fwrite(stage,1,sizeof stage,fp)==sizeof stage);CHECK(!fclose(fp));
  }
 }
 for(unsigned i=0;i<2;i++)CHECK(contacts[i]==1&&releases[i]==1&&recoveries[i]==1);
 CHECK(swfrm_coord_start(&match,&second,&p2,2,3)==SWFRM_COORD_OK);
 CHECK(swfrm_coord_start(&match,&first,&p1,0,1)==SWFRM_COORD_OK);
 puts("CP491 PASS: four actor native stage, simultaneous independent sessions, dual events, atomic failure, slot release/reuse (synthetic fixtures)");
 return 0;
}
