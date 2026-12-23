#include "swfrm_pair_session.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TEST(x) do{if(!(x)){fprintf(stderr,"STAGE FAIL %u: %s\n",(unsigned)__LINE__,#x);return 1;}}while(0)
static int sheet(const char *name,unsigned count,unsigned tint){
 png_image img;memset(&img,0,sizeof img);img.version=PNG_IMAGE_VERSION;
 img.width=count*140;img.height=140;img.format=PNG_FORMAT_RGBA;
 size_t n=(size_t)img.width*img.height*4;
 unsigned char *p=calloc(1,n);if(!p)return 0;
 for(unsigned k=0;k<count;k++)for(unsigned y=20;y<120;y++)for(unsigned x=40;x<100;x++){
  size_t o=((size_t)y*img.width+k*140+x)*4;
  if((x+k)%5==0||y<25){p[o]=(unsigned char)(tint+12*k);p[o+1]=(unsigned char)(180-k*20);p[o+2]=(unsigned char)(90+k*25);p[o+3]=255;}
  else{p[o]=(unsigned char)(tint+12*k);p[o+1]=(unsigned char)(110+k*9);p[o+2]=(unsigned char)(60+k*12);p[o+3]=255;}
 }
 int ok=png_image_write_to_file(&img,name,0,p,0,NULL)!=0;
 free(p);return ok;
}
int main(int argc,char **argv){
 TEST(argc==2);
 char sheet_a[512],sheet_b[512],out_file[512];
 TEST(snprintf(sheet_a,sizeof sheet_a,"%s/a.png",argv[1])<(int)sizeof sheet_a);
 TEST(snprintf(sheet_b,sizeof sheet_b,"%s/b.png",argv[1])<(int)sizeof sheet_b);
 TEST(sheet(sheet_a,3,30));TEST(sheet(sheet_b,5,180));
 swfrm_frame frames[8]={0};
 for(unsigned i=0;i<8;i++){
  swfrm_frame *f=frames+i;int first=i<3;unsigned k=first?i:i-3;
  f->actor_id=first?0:1;f->sprite_id=first?11:77;
  f->ordinal=(uint16_t)k;f->sheet_x=(uint16_t)(k*140);
  f->crop_w=f->crop_h=f->canvas_w=f->canvas_h=140;
 }
 swfrm_bank bank={.frames=frames,.count=8,.actors=2};
 uint16_t at[]={2,3,2},rt[]={1,1,1,2,4};
 swfrm_pair p={.source_name_correspondence=1,.animator_pair_reviewed=1,
 .source_timing_authenticated=1,.source_contact_authenticated=1,
 .move_library_binding_authenticated=1,.universal_move_id=241};
 p.attacker=(swfrm_clip){.actor_id=0,.sprite_id=11,.frame_count=3,.native_event_id=241,
 .durations_ticks=at,.timing_verified=1,.move_verified=1,.paired_art_verified=1};
 p.receiver=(swfrm_clip){.actor_id=1,.sprite_id=77,.frame_count=5,.native_event_id=241,
 .durations_ticks=rt,.timing_verified=1,.move_verified=1,.paired_art_verified=1};
 swfrm_pair_sync_proof proof={.contact={2,1,2},.release={6,2,4},
 .end_tick=9,.event_anchors_authenticated=1,.attacker_terminal_hold_authenticated=1};
 swfrm_pair_session s={0};TEST(!swfrm_pair_session_start(&bank,&p,&proof,&s));
 swfrm_stage_actor actors[2]={
  {.actor_id=0,.sprite_id=11,.original_sheet_png=sheet_a,.foot_x=130,.foot_y=205,.geometry_approved=1,
   .geometry={140,140,40,20,60,100,60,100,1}},
  {.actor_id=1,.sprite_id=77,.original_sheet_png=sheet_b,.foot_x=195,.foot_y=205,.geometry_approved=1,
   .geometry={140,140,40,20,60,100,60,100,1}}};
 unsigned char pixels[320u*240u*4u];swfrm_stage_diagnostics d[2]={{0}};
 unsigned events=0,releases=0,finishes=0;
 for(unsigned tick=0;tick<9;tick++){
  swfrm_pair_sample sm={0};
  TEST(!swfrm_pair_session_render_next(&s,actors,NULL,0,pixels,sizeof pixels,d,&sm));
  TEST(sm.tick==tick&&d[0].composited_pixels>=6000&&d[1].composited_pixels>=6000);
  events+=sm.impact_now;releases+=sm.release_now;finishes+=sm.recovery_complete;
  if(tick==0||tick==2||tick==6||tick==8){
   TEST(snprintf(out_file,sizeof out_file,"%s/stage_%02u.rgba",argv[1],tick)<(int)sizeof out_file);
   FILE *fp=fopen(out_file,"wb");TEST(fp);
   TEST(fwrite(pixels,1,sizeof pixels,fp)==sizeof pixels);TEST(!fclose(fp));
  }
 }
 TEST(events==1&&releases==1&&finishes==1&&s.active==0);
 puts("CP490 native paired stage PASS: synthetic PNG sources, 9 ticks, 4 raw visual frames, one-shot events");
 return 0;
}
