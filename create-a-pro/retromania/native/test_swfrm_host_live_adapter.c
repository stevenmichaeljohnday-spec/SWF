#include "swfrm_host_live_adapter.h"
#include "swfrm_live_engine_bridge.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void synthetic_update(eng_state *st){st->frame++;st->obj[0].x+=(int32_t)65536;}
#define CHECK(x) do{if(!(x)){fprintf(stderr,"CP494 FAIL %d: %s\n",__LINE__,#x);return 1;}}while(0)
static int make_sheet(const char *f,unsigned tint){
 png_image image={0};image.version=PNG_IMAGE_VERSION;
 image.width=140;image.height=140;image.format=PNG_FORMAT_RGBA;
 uint8_t *p=calloc(140u*140u,4);if(!p)return 0;
 for(unsigned y=20;y<120;y++)for(unsigned x=40;x<100;x++){
  size_t n=((size_t)y*140u+x)*4;p[n]=(uint8_t)tint;p[n+1]=120;p[n+2]=240;p[n+3]=255;
 }
 int ok=png_image_write_to_file(&image,f,0,p,0,NULL)!=0;free(p);return ok;
}
static swfrm_pair pair(unsigned a,unsigned b,unsigned move,const uint16_t *ta,const uint16_t *tb){
 swfrm_pair p={.source_name_correspondence=1,.animator_pair_reviewed=1,
 .source_timing_authenticated=1,.source_contact_authenticated=1,
 .move_library_binding_authenticated=1,.universal_move_id=move};
 p.attacker=(swfrm_clip){.actor_id=(uint16_t)a,.sprite_id=(uint32_t)(100+a),
  .frame_count=1,.native_event_id=move,.durations_ticks=ta,
  .timing_verified=1,.move_verified=1,.paired_art_verified=1};
 p.receiver=(swfrm_clip){.actor_id=(uint16_t)b,.sprite_id=(uint32_t)(100+b),
  .frame_count=1,.native_event_id=move,.durations_ticks=tb,
  .timing_verified=1,.move_verified=1,.paired_art_verified=1};return p;
}
int main(int argc,char **argv){
 CHECK(argc==2);
 char files[4][512]={{0}};swfrm_frame frames[4]={{0}};
 swfrm_stage_actor actors[4]={{0}};
 for(unsigned i=0;i<4;i++){
  CHECK(snprintf(files[i],sizeof files[i],"%s/a%u.png",argv[1],i)<(int)sizeof files[i]);
  CHECK(make_sheet(files[i],40+i*50));
  frames[i]=(swfrm_frame){.actor_id=(uint16_t)i,.sprite_id=100+i,.ordinal=0,
   .crop_w=140,.crop_h=140,.canvas_w=140,.canvas_h=140};
  actors[i]=(swfrm_stage_actor){.actor_id=(uint16_t)i,.sprite_id=100+i,
   .original_sheet_png=files[i],.foot_x=(int16_t)(45+i*70),.foot_y=190,
   .geometry_approved=1,.geometry={140,140,40,20,60,100,60,100,1}};
 }
 swfrm_bank bank={.frames=frames,.count=4,.actors=4};
 swfrm_effect_runtime effect={0};CHECK(swfrm_effect_init(&effect,&bank,actors,4)==0);
 uint16_t td[4][1]={{95},{95},{95},{95}};
 swfrm_pair p1=pair(0,1,310,td[0],td[1]),p2=pair(2,3,311,td[2],td[3]);
 swfrm_pair_sync_proof pr1={.contact={22,0,0},.release={70,0,0},.end_tick=95,.event_anchors_authenticated=1};
 swfrm_pair_sync_proof pr2={.contact={23,0,0},.release={71,0,0},.end_tick=95,.event_anchors_authenticated=1};
 swfrm_effect_authority a1={.universal_move_id=310,.attacker_actor=0,.receiver_actor=1,
  .impact_damage=60,.stun_steps=10,.event_identity_reviewed=1,.impact_model_reviewed=1,.lifecycle_reviewed=1};
 swfrm_effect_authority a2={.universal_move_id=311,.attacker_actor=2,.receiver_actor=3,
  .impact_damage=45,.stun_steps=5,.event_identity_reviewed=1,.impact_model_reviewed=1,.lifecycle_reviewed=1};
 CHECK(swfrm_effect_start(&effect,&p1,&pr1,0,1,&a1)==0);
 CHECK(swfrm_effect_start(&effect,&p2,&pr2,2,3,&a2)==0);
 /* Real CP125 eng_state ABI and eng_obj fields, not a duplicated mock struct. */
 eng_state *before=calloc(1,sizeof(eng_state)),*after=calloc(1,sizeof(eng_state));
 CHECK(before&&after);
 swfrm_live_binding bind[4]={0};
 for(unsigned i=0;i<4;i++){
  bind[i]=(swfrm_live_binding){.native_slot=(uint8_t)i,.source_actor_id=(uint16_t)i,
   .native_wrestler_id=(int)(i+30)};
  before->obj[i].active=1;before->obj[i].wrestler=(int)(i+30);
  before->obj[i].hp=500;before->obj[i].hp_max=500;
 }
 swfrm_live_bridge bridge={0};
 CHECK(swfrm_live_bridge_init(&bridge,before,&effect,bind,4,0)!=0);
 CHECK(swfrm_live_bridge_init(&bridge,before,&effect,bind,4,1)==0);
 uint8_t rgba[320u*240u*4u];swfrm_stage_diagnostics diag[4]={{0}};
 swfrm_live_observation out={0};unsigned paired=0;
 /* CP495: actual update-wrapper to authenticated CP494 adapter with two
  * source contacts from one native frame. Approvals remain synthetic fixture. */
 swfrm_host_hook host={0};swfrm_host_live_adapter adapter={0};
 CHECK(swfrm_host_live_attach(&host,&adapter,&bridge,rgba,sizeof rgba,diag,4,&out,0)==SWFRM_HOST_INVALID);
 CHECK(swfrm_host_live_attach(&host,&adapter,&bridge,rgba,sizeof rgba,diag,4,&out,1)==SWFRM_HOST_OK);
 eng_state initial=*before;
 for(unsigned k=0;k<23;k++){
  CHECK(swfrm_host_tick(before,synthetic_update,&host)==SWFRM_HOST_OK);
  CHECK(before->frame==(int64_t)k+1&&bridge.clock.native_frames==k+1);
  if(k==22){
   CHECK(out.event_count==2&&out.events[0].source_step==22&&out.events[1].source_step==23);
   CHECK(out.events[0].native_receiver_slot==1&&out.events[1].native_receiver_slot==3);
   CHECK(bridge.shadow.actors[1].health==940&&bridge.shadow.actors[3].health==955);
   CHECK(before->obj[1].hp==500&&before->obj[3].hp==500);
  }
 }
 CHECK(host.engine_ticks==23&&host.accepted==23&&host.refused==0);
 CHECK(adapter.attempts==23&&adapter.accepted==23&&adapter.refused==0);
 /* Revert only the SYNTHETIC fixture for the inherited CP494 test. */
 *before=initial;
 CHECK(swfrm_live_bridge_init(&bridge,before,&effect,bind,4,1)==SWFRM_LIVE_OK);

 for(unsigned i=0;i<100;i++){
  *after=*before;after->frame=before->frame+1;
  after->obj[0].x+=(int32_t)65536;
  if(i==22){
   eng_state *bad=calloc(1,sizeof(eng_state));CHECK(bad);*bad=*after;
   bad->obj[1].wrestler=999;
   CHECK(swfrm_live_bridge_observe(&bridge,before,bad,NULL,0,rgba,sizeof rgba,diag,4,&out)==SWFRM_LIVE_UNVERIFIED);
   CHECK(bridge.clock.source_steps==22);free(bad);
   /* Real source event arrives, but the explicit source-to-native map was
    * tampered. Neither preview nor sidecar may partially commit. */
   uint16_t original_binding=bridge.bind[1].source_actor_id;
   bridge.bind[1].source_actor_id=999;
   swfrm_live_bridge previous_bridge=bridge;
   memset(rgba,0xA5,sizeof rgba);
   out.native_frame=-77;
   CHECK(swfrm_live_bridge_observe(&bridge,before,after,NULL,0,rgba,sizeof rgba,diag,4,&out)==SWFRM_LIVE_UNVERIFIED);
   CHECK(memcmp(&bridge,&previous_bridge,sizeof bridge)==0);
   CHECK(rgba[0]==0xA5&&out.native_frame==-77);
   bridge.bind[1].source_actor_id=original_binding;
  }
  if(i==25){
   *after=*before;after->frame=before->frame+1;after->rumble_phase=1;
   CHECK(swfrm_live_bridge_observe(&bridge,before,after,NULL,0,rgba,sizeof rgba,diag,4,&out)==SWFRM_LIVE_UNSAFE_SCENE);
   CHECK(bridge.clock.native_frames==25);
   after->rumble_phase=0;
  }
  CHECK(swfrm_live_bridge_observe(&bridge,before,after,NULL,0,rgba,sizeof rgba,diag,4,&out)==0);
  CHECK(bridge.clock.native_frames==i+1&&out.native_frame==after->frame);
  CHECK(after->obj[1].hp==500&&after->obj[3].hp==500);
  if(i==22){
   CHECK(out.source_steps==2&&out.event_count==2);
   CHECK(out.events[0].source_step==22&&out.events[1].source_step==23);
   CHECK(out.events[0].native_receiver_slot==1&&out.events[1].native_receiver_slot==3);
   CHECK(out.actors[1].proposed_shadow_damage==60&&out.actors[3].proposed_shadow_damage==45);
   paired++;
  }
  if(i==22||i==30){
   char path[512];CHECK(snprintf(path,sizeof path,"%s/live_%03u.rgba",argv[1],i)<(int)sizeof path);
   FILE *f=fopen(path,"wb");CHECK(f);
   CHECK(fwrite(rgba,1,sizeof rgba,f)==sizeof rgba);CHECK(!fclose(f));
  }
  *before=*after;
 }
 CHECK(paired==1&&bridge.clock.source_steps==104);
 CHECK(before->obj[1].hp==500&&before->obj[3].hp==500);
 CHECK(bridge.shadow.actors[1].health==940&&bridge.shadow.actors[3].health==955);
 CHECK(bridge.last_native_frame==100);
 free(before);free(after);
 puts("CP495 PASS hooked CP494 live adapter (23 native frames + two simultaneous contacts), plus CP494 legacy audit: 100 native frames, 104 source steps, typed matched events, read-only engine health, rumble/mismatch gate");
 return 0;
}
