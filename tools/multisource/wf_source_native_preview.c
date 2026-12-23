#include "wf_source_native_preview.h"
#include "wf_source_compositor.h"
#include "scene.h"
#include "wf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* All source identities are supplied explicitly by a lab, never inferred
 * from an unrelated native stock wrestler ID or animation. */
typedef struct {
 int kind;                  /* 4: WF2012 41% table; 2: reviewed 1989 PNG 100%. */
 wf_sc_draw_request source2012;
 wf_sc_raw_request source1989;
} wf_preview_candidate;
static wf_sa_library bank;
static int initialized,valid;
static int enabled(void) {
 const char *lab=getenv("WF2012_LAB_ENABLE");
 const char *view=getenv("WF2012_NATIVE_BULK_PREVIEW");
 return lab&&!strcmp(lab,"1")&&view&&!strcmp(view,"1");
}
static int parse_id(const char *s,unsigned *out) {
 if(!s||!*s||*s=='-'||*s=='+'||*s==' ')return 0;
 errno=0;char *end;
 unsigned long n=strtoul(s,&end,10);
 if(errno||!end||*end||n>UINT32_MAX)return 0;
 *out=(unsigned)n;return 1;
}
static int live_scene(void) {
 return enabled()&&!eng_rumble_armed()&&!eng_scene_active()&&!eng_demo_active();
}
static int source_2012_ready(void) {
 if(!initialized) {
  initialized=1;
  const char *path=getenv("WF2012_SOURCE_BANK");
  if(path&&wf_sa_load(path,&bank)==WF_SA_OK)valid=1;
 }
 return valid;
}
static const char *option(char *buf,size_t size,const char *format,int slot) {
 int n=snprintf(buf,size,format,slot);
 return (n<0||(size_t)n>=size)?NULL:getenv(buf);
}
static int configure(const eng_state *st,int k,wf_preview_candidate *out) {
 if(!st||!out||k<0||k>=4||k>=ENG_MAX_OBJS||!live_scene())return 0;
 const eng_obj *o=&st->obj[k];
 if(!o->active||!getenv("WF2012_SOURCE_FRAMES"))return 0;
 char keyname[48],kindname[48],other[48],widthname[48],heightname[48],scalename[48];
 const char *kind=option(kindname,sizeof kindname,"WF_NATIVE_SOURCE_KIND%d",k);
 if(kind) {
  /* Source-original Superstars stills only: timing / second poses unavailable.
   * RetroMania atlas scales are not calibrated, so fail closed for that kind. */
  if(strcmp(kind,"superstars1989"))return 0;
  const char *key=option(keyname,sizeof keyname,"WF_NATIVE_SOURCE_KEY%d",k);
  const char *wstr=option(widthname,sizeof widthname,"WF_NATIVE_SOURCE_WIDTH%d",k);
  const char *hstr=option(heightname,sizeof heightname,"WF_NATIVE_SOURCE_HEIGHT%d",k);
  const char *scale=option(scalename,sizeof scalename,"WF_NATIVE_SOURCE_SCALE%d",k);
  unsigned w=0,h=0;
  if(!key||!scale||strcmp(scale,"100")||
     !parse_id(wstr,&w)||!parse_id(hstr,&h)||
     !w||!h||w>2048||h>2048)return 0;
  out->kind=2;
  /* Original 1989 still: explicit provisional bottom-centre anchor. */
  out->source1989=(wf_sc_raw_request){key,(uint16_t)w,(uint16_t)h,
                                  o->sx-(int)w/2,o->sy-(int)h,0};
  return 1;
 }
 if(!source_2012_ready())return 0;
 const char *name=option(other,sizeof other,"WF2012_NATIVE_BULK_ACTOR%d",k);
 const char *animation=option(keyname,sizeof keyname,"WF2012_NATIVE_BULK_ANIM%d",k);
 unsigned anim=0,step=0;
 if(!name||!parse_id(animation,&anim)||anim>=bank.clips||
    !parse_id(getenv("WF2012_NATIVE_BULK_STEP"),&step)||step==0||step>128)return 0;
 int actor=wf_sa_actor_index(&bank,name);
 if(actor<0)return 0;
 const wf_sa_clip *clip=&bank.clip[anim];
 if(!clip->frame_count)return 0;
 const unsigned ordinal=(unsigned)(((uint64_t)(st->frame<0?0:st->frame)/step)%clip->frame_count);
 out->kind=4;
 out->source2012=(wf_sc_draw_request){(unsigned)actor,anim,ordinal,o->sx,o->sy,0};
 return 1;
}
int wf_source_native_preview_should_replace(const eng_state *st,int index) {
 const char *replace=getenv("WF2012_NATIVE_BULK_REPLACE");
 if(!replace||strcmp(replace,"1")||index<0||index>=4)return 0;
 wf_preview_candidate candidate={0};
 if(!configure(st,index,&candidate))return 0;
 const eng_obj *o=&st->obj[index];
 if(o->apron||o->list==2||o->list==4||(o->grap44&0x8000u)||
    (o->spr&0x7fffu)==0x7fffu)return 0;
 const char *root=getenv("WF2012_SOURCE_FRAMES");
 if(candidate.kind==2)
  return wf_sc_raw_probe(root,&candidate.source1989,
                         (unsigned)wf_view_w(),(unsigned)wf_view_h())==WF_SC_OK;
 return wf_sc_probe(&bank,root,&candidate.source2012,
                    (unsigned)wf_view_w(),(unsigned)wf_view_h())==WF_SC_OK;
}
void wf_source_native_preview_draw(const eng_state *st,uint32_t *pixels,unsigned w,unsigned h) {
 if(!st||!pixels||!live_scene())return;
 const char *root=getenv("WF2012_SOURCE_FRAMES");
 if(!root)return;
 const char *replace=getenv("WF2012_NATIVE_BULK_REPLACE");
 for(int k=0;k<4;k++) {
  wf_preview_candidate candidate={0};
  if(!configure(st,k,&candidate))continue;
  if(replace&&!strcmp(replace,"1")&&
     !wf_source_native_preview_should_replace(st,k))continue;
  wf_sc_draw_result result;
  if(candidate.kind==2)
   (void)wf_sc_raw_draw(root,&candidate.source1989,pixels,w,h,w,&result);
  else
   (void)wf_sc_draw(&bank,root,&candidate.source2012,pixels,w,h,w,&result);
 }
}
