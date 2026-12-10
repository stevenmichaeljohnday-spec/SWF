/* CP361 2x2 native front door. Original WrestleFest arcade Game Select
 * is reached untouched by selecting the first pillar.
 * Placeholder graphics are NOT final art or an approved asset. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "scene.h"
#include "swf_hub.h"
#include "swf_hub_nav.h"
#include "exhibition.h"
#include "wg_font.h"
static swf_hub_nav nav;
int swf_hub_pillar_selected(void){return nav.selected;}
static void entry(eng_state *st){
 swf_hub_nav_begin(&nav);
 st->scene=3;st->cam_x=0x140;st->cam_y=0x200;
 eng_scene_publish(3,1);
 if(getenv("WF_SWF_TRACE"))fprintf(stderr,"SWF_HUB_BEGIN frame=%lld\n",(long long)st->frame);
}
static int tick(eng_state *st){
 int sel=swf_hub_nav_step(&nav,st->inputs[0]);
 if(sel<0)return -1;
 if(getenv("WF_SWF_TRACE"))fprintf(stderr,"SWF_HUB_SELECT pillar=%d name=%s\n",sel,swf_hub_pillar_name(sel));
 switch(sel){
  case SWF_PILLAR_WRESTLEFEST:return ENG_SCENE_GAMESELECT;
  case SWF_PILLAR_UNIVERSE:return ENG_SCENE_UNIVERSE;
  case SWF_PILLAR_EXHIBITION:eng_ex_set_entry_source(ENG_SCENE_SWF_HUB);return ENG_SCENE_EXHIBITION;
  case SWF_PILLAR_TITAN_TOWERS:return ENG_SCENE_TITAN_TOWERS;
  default:return -1;
 }
}
static const eng_scene_ops hub_ops={entry,tick,NULL};
static unsigned prior_work;
static void work_begin(eng_state *st){
 prior_work=0;st->scene=3;st->cam_x=0x140;st->cam_y=0x200;eng_scene_publish(3,1);
 if(getenv("WF_SWF_TRACE"))fprintf(stderr,"SWF_PILLAR_BEGIN scene=%d\n",eng_scene_get());
}
static int work_tick(eng_state *st){
 unsigned pad=st->inputs[0];unsigned press=(pad&0x60u)&~prior_work;
 prior_work=pad&0x60u;
 if(press){if(getenv("WF_SWF_TRACE"))fprintf(stderr,"SWF_PILLAR_BACK scene=%d\n",eng_scene_get());return ENG_SCENE_SWF_HUB;}
 return -1;
}
static const eng_scene_ops work_ops={work_begin,work_tick,NULL};
void swf_hub_register(void){
 eng_scene_register(ENG_SCENE_SWF_HUB,&hub_ops);
 eng_scene_register(ENG_SCENE_UNIVERSE,&work_ops);
 eng_scene_register(ENG_SCENE_TITAN_TOWERS,&work_ops);
}
static void rect(uint32_t *p,int pitch,int w,int h,int x,int y,int ww,int hh,uint32_t c){
 int stride=pitch/4;
 for(int yy=y;yy<y+hh;yy++)if(yy>=0&&yy<h)
 for(int xx=x;xx<x+ww;xx++)if(xx>=0&&xx<w)p[(size_t)yy*stride+xx]=c;
}
static void tile(uint32_t *p,int pitch,int w,int h,int x,int y,const char *text,int selected){
 rect(p,pitch,w,h,x,y,141,80,selected?0xffefcd80u:0xff625a68u);
 rect(p,pitch,w,h,x+2,y+2,137,76,0xff282432u);
 rect(p,pitch,w,h,x+7,y+7,127,49,0xff3d3949u);
 wg_font_draw_fit(p,pitch,w,h,x+70,y+61,130,text);
}
void swf_hub_video_draw(uint32_t *p,int pitch,int w,int h){
 if(!p||w<320||h<240||pitch<4*w)return;
 rect(p,pitch,w,h,0,0,w,h,0xff17141du);
 rect(p,pitch,w,h,0,0,w,4,0xffded2b8u);
 if(eng_scene_get()==ENG_SCENE_SWF_HUB){
  wg_font_draw_fit(p,pitch,w,h,160,12,300,"SUPER WRESTLEFEST");
  tile(p,pitch,w,h,13,43,"WRESTLEFEST",nav.selected==0);
  tile(p,pitch,w,h,166,43,"UNIVERSE",nav.selected==1);
  tile(p,pitch,w,h,13,130,"EXHIBITION",nav.selected==2);
  tile(p,pitch,w,h,166,130,"TITAN TOWERS",nav.selected==3);
  wg_font_draw_fit(p,pitch,w,h,160,220,300,"TEMPORARY MENU ART");
 }else{
  int universe=eng_scene_get()==ENG_SCENE_UNIVERSE;
  wg_font_draw_fit(p,pitch,w,h,160,22,300,universe?"UNIVERSE":"TITAN TOWERS");
  rect(p,pitch,w,h,19,62,282,114,0xff615769u);
  rect(p,pitch,w,h,22,65,276,108,0xff292633u);
  wg_font_draw_fit(p,pitch,w,h,160,90,250,universe?"STORY MODE":"CREATION AND SETTINGS");
  wg_font_draw_fit(p,pitch,w,h,160,123,270,universe?"CAMPAIGNS IN DEVELOPMENT":"FACTORIES IN DEVELOPMENT");
  wg_font_draw_fit(p,pitch,w,h,160,197,300,"PLACEHOLDER - NO GAMEPLAY");
  wg_font_draw_fit(p,pitch,w,h,160,218,300,"BUTTON 2 / START - BACK");
 }
}
