#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include "../scene_catalog.h"
static uint32_t n,hash;
static void seen(const swf_cue *c,void *unused){
 (void)unused;n++;hash=(hash^c->frame)*16777619u;hash=(hash^(uint32_t)c->action)*16777619u;
}
int main(void){
 assert(swf_catalog_size()==7);
 assert(swf_catalog_get(0)==NULL);
 for(size_t i=0;i<swf_catalog_size();i++){
  const uint32_t ids[]={3003,3006,4001,4002,4003,4004,4005};
  const swf_sequence *s=swf_catalog_get(ids[i]);swf_player p;
  assert(s && swf_scene_validate(s)==SWF_SCENE_OK);
  assert(swf_scene_start(&p,s)==SWF_SCENE_OK);
  n=0;hash=2166136261u;
  assert(swf_scene_advance(&p,0,seen,NULL)==SWF_SCENE_OK);
  assert(n>=1);
  for(uint32_t t=0;t<s->duration_frames;t++)assert(swf_scene_advance(&p,1,seen,NULL)==SWF_SCENE_OK);
  assert(n==s->cue_count && p.finished && p.frame==s->duration_frames);
  assert(swf_scene_advance(&p,1,seen,NULL)==SWF_SCENE_OK && n==s->cue_count);
  assert(p.view==SWF_VIEW_RING || p.view==SWF_VIEW_AISLE || p.view==SWF_VIEW_RAMP || p.view==SWF_VIEW_BACKSTAGE);
  printf("scene %u PASS cues=%u hash=%08x\n",s->scene_id,n,hash);
 }
 const swf_cue badc[]={ {4,SWF_ACT_CUT,SWF_VIEW_RAMP,0,0,0,0},{3,SWF_ACT_CUT,SWF_VIEW_RAMP,0,0,0,0} };
 swf_sequence bad={9,"invalid",10,badc,2};assert(swf_scene_validate(&bad)==SWF_SCENE_INVALID);
 bad.cues=NULL;assert(swf_scene_validate(&bad)==SWF_SCENE_INVALID);
 bad.cues=badc;bad.duration_frames=0;assert(swf_scene_validate(&bad)==SWF_SCENE_INVALID);
 swf_player p;assert(swf_scene_start(&p,NULL)==SWF_SCENE_INVALID);
 assert(swf_scene_advance(NULL,5,NULL,NULL)==SWF_SCENE_INVALID);
 const swf_sequence *s=swf_catalog_get(3003);assert(swf_scene_start(&p,s)==SWF_SCENE_OK);
 assert(swf_scene_advance(&p,UINT32_MAX,NULL,NULL)==SWF_SCENE_OK);
 assert(swf_scene_advance(&p,1,NULL,NULL)==SWF_SCENE_OK);
 assert(p.cart_visible && p.cart_x==168 && p.cart_y==104 && p.view==SWF_VIEW_RING);
 int16_t x=0,y=0;
 assert(swf_scene_cart_at(s,60,&x,&y)==SWF_SCENE_OK && x==-24 && y==104);
 assert(swf_scene_cart_at(s,120,&x,&y)==SWF_SCENE_OK && x==96 && y==104);
 assert(swf_scene_cart_at(s,150,&x,&y)==SWF_SCENE_OK && x==168 && y==104);
 assert(swf_scene_cart_at(swf_catalog_get(SWF_ID_WM6_CART),52,&x,&y)==SWF_SCENE_OK && x==-11 && y==112);
 assert(swf_scene_cart_at(swf_catalog_get(SWF_ID_MDM_ANDRE),60,&x,&y)==SWF_SCENE_INVALID);
 assert(swf_scene_cart_at(NULL,60,&x,&y)==SWF_SCENE_INVALID);
 assert(swf_scene_cart_at(s,60,NULL,&y)==SWF_SCENE_INVALID);
 assert(swf_scene_start(&p,s)==SWF_SCENE_OK);
 assert(swf_scene_advance(&p,60,NULL,NULL)==SWF_SCENE_OK && p.cart_x==-24);
 assert(swf_scene_advance(&p,60,NULL,NULL)==SWF_SCENE_OK && p.cart_x==96);
 assert(swf_scene_advance(&p,60,NULL,NULL)==SWF_SCENE_OK && p.cart_x==168);
 puts("CP383 timeline kernel PASS");
 return 0;
}
