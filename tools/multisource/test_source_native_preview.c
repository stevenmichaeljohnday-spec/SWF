#define _POSIX_C_SOURCE 200809L
#include "wf_source_native_preview.h"
#include "wf_source_compositor.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int rumble,scene,demo;
int eng_rumble_armed(void) {return rumble;}
int eng_scene_active(void) {return scene;}
int eng_demo_active(void) {return demo;}
int wf_view_w(void) {return 320;}
int wf_view_h(void) {return 240;}
static uint32_t screen[320u*240u];
int main(int argc,char **argv) {
 if(argc!=3)return 2;
 eng_state st={0};
 for(int i=0;i<4;i++) {
  st.obj[i].active=1;st.obj[i].sx=160+i*10;st.obj[i].sy=155;
  st.obj[i].spr=0;st.obj[i].grap44=0;
 }
 assert(setenv("WF2012_SOURCE_BANK",argv[1],1)==0);
 assert(setenv("WF2012_SOURCE_FRAMES",argv[2],1)==0);
 assert(setenv("WF2012_NATIVE_BULK_STEP","4",1)==0);
 assert(setenv("WF2012_NATIVE_BULK_ACTOR0","Alpha",1)==0);
 assert(setenv("WF2012_NATIVE_BULK_ACTOR1","Beta",1)==0);
 assert(setenv("WF2012_NATIVE_BULK_ANIM0","0",1)==0);
 assert(setenv("WF2012_NATIVE_BULK_ANIM1","1",1)==0);
 assert(setenv("WF2012_NATIVE_BULK_REPLACE","1",1)==0);
 assert(wf_source_native_preview_should_replace(&st,0)==0);
 assert(setenv("WF2012_LAB_ENABLE","1",1)==0);
 assert(setenv("WF2012_NATIVE_BULK_PREVIEW","1",1)==0);
 assert(wf_source_native_preview_should_replace(&st,0)==1);
 assert(wf_source_native_preview_should_replace(&st,1)==1);
 assert(wf_source_native_preview_should_replace(&st,2)==0);
 rumble=1;
 assert(wf_source_native_preview_should_replace(&st,0)==0);
 rumble=0;scene=1;
 assert(wf_source_native_preview_should_replace(&st,0)==0);
 scene=0;demo=1;
 assert(wf_source_native_preview_should_replace(&st,0)==0);
 demo=0;
 for(size_t i=0;i<320u*240u;i++)screen[i]=0x102030;
 wf_source_native_preview_draw(&st,screen,320,240);
 size_t different=0;
 for(size_t i=0;i<320u*240u;i++)if(screen[i]!=0x102030)different++;
 assert(different>0);
 assert(setenv("WF2012_NATIVE_BULK_ACTOR0","not a real actor",1)==0);
 assert(wf_source_native_preview_should_replace(&st,0)==0);
 assert(wf_source_native_preview_should_replace(&st,1)==1);
 assert(setenv("WF2012_NATIVE_BULK_ANIM1","1",1)==0);
 /* Route original-scale Superstars-style PNG through the same native renderer.
  * This synthetic fixture validates the source-agnostic contract, not a true
  * 1989 sprite (the full-source tests separately verify authentic originals). */
 wf_sa_library example={0};
 assert(wf_sa_load(argv[1],&example)==WF_SA_OK);
 const wf_sa_sprite *still=&example.sprite[0];
 assert(setenv("WF_NATIVE_SOURCE_KIND2","superstars1989",1)==0);
 assert(setenv("WF_NATIVE_SOURCE_KEY2",still->key,1)==0);
 assert(setenv("WF_NATIVE_SOURCE_WIDTH2","41",1)==0);
 assert(setenv("WF_NATIVE_SOURCE_HEIGHT2","50",1)==0);
 assert(setenv("WF_NATIVE_SOURCE_SCALE2","100",1)==0);
 assert(wf_source_native_preview_should_replace(&st,2)==1);
 assert(setenv("WF_NATIVE_SOURCE_SCALE2","41",1)==0);
 assert(wf_source_native_preview_should_replace(&st,2)==0);
 assert(setenv("WF_NATIVE_SOURCE_SCALE2","100",1)==0);
 assert(setenv("WF_NATIVE_SOURCE_KIND2","retromania",1)==0);
 assert(wf_source_native_preview_should_replace(&st,2)==0);
 assert(setenv("WF_NATIVE_SOURCE_KIND2","superstars1989",1)==0);
 wf_sa_destroy(&example);
 st.frame=4;
 /* Synthetic Beta paired animation second sample has original none_sprite. */
 assert(wf_source_native_preview_should_replace(&st,1)==0);
 puts("PASS CP444 mixed-1989/2012 4-player native-style opt-in preview, genuine input gate and safe fallback");
 return 0;
}
