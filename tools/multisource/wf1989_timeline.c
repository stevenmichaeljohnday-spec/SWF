#include "wf1989_timeline.h"
#include <limits.h>
static int32_t scaled_anchor(int32_t v,uint16_t native,uint16_t natural){
 int64_t n=(int64_t)v*native;
 if(n>=0)n=(n+natural/2)/natural;
 else n=-((-n+natural/2)/natural);
 return (int32_t)n;
}
int wf1989_timeline_validate(const wf1989_timeline_clip *c,int require_authentic){
 if(!c||!c->frames||c->config_id<WF1989_MIN_CONFIG||
    c->config_id>WF1989_MAX_CONFIG||!c->count||
    c->count>WF1989_MAX_CLIP_FRAMES||
    !c->natural_base_w||!c->natural_base_h||
    !c->approved_base_w||!c->approved_base_h||
    c->natural_base_w>4096||c->natural_base_h>4096||
    c->approved_base_w>4096||c->approved_base_h>4096)return WF1989_TIMELINE_INVALID;
 uint64_t total=0;
 for(uint32_t i=0;i<c->count;i++){
  const wf1989_timeline_frame *f=&c->frames[i];
  if(f->ordinal!=i||!f->src_w||!f->src_h||
     f->src_w>4096||f->src_h>4096||
     f->anchor_x< -32768||f->anchor_x>32768||
     f->anchor_y< -32768||f->anchor_y>32768||
     !f->duration_ticks||f->duration_ticks>36000||
     !f->source_pixel_hash)return WF1989_TIMELINE_INVALID;
  total+=f->duration_ticks;
  if(total>=WF1989_INVALID_TICK)return WF1989_TIMELINE_INVALID;
  if(require_authentic&&!f->source_verified)return WF1989_TIMELINE_UNVERIFIED;
 }
 if(require_authentic&&(!c->complete_source_sequence||
    !c->original_timing_verified))return WF1989_TIMELINE_UNVERIFIED;
 return WF1989_TIMELINE_OK;
}
int wf1989_timeline_duration(const wf1989_timeline_clip *c,uint32_t *total){
 if(!total||wf1989_timeline_validate(c,0)!=WF1989_TIMELINE_OK)
   return WF1989_TIMELINE_INVALID;
 uint32_t sum=0;
 for(uint32_t i=0;i<c->count;i++)sum+=c->frames[i].duration_ticks;
 *total=sum;return WF1989_TIMELINE_OK;
}
int wf1989_timeline_sample_at(const wf1989_timeline_clip *c,uint32_t tick,
                              wf1989_timeline_sample *out){
 if(!out)return WF1989_TIMELINE_INVALID;
 int st=wf1989_timeline_validate(c,1);
 if(st!=WF1989_TIMELINE_OK)return st;
 uint32_t remaining=tick;
 for(uint32_t i=0;i<c->count;i++){
  const wf1989_timeline_frame *f=&c->frames[i];
  if(remaining<f->duration_ticks){
   uint32_t w=(uint32_t)(((uint64_t)f->src_w*c->approved_base_w+
                          c->natural_base_w/2)/c->natural_base_w);
   uint32_t h=(uint32_t)(((uint64_t)f->src_h*c->approved_base_h+
                          c->natural_base_h/2)/c->natural_base_h);
   if(!w||!h||w>8192||h>8192)return WF1989_TIMELINE_INVALID;
   wf1989_timeline_sample candidate={
    i,remaining,f->duration_ticks,
    scaled_anchor(f->anchor_x,c->approved_base_w,c->natural_base_w),
    scaled_anchor(f->anchor_y,c->approved_base_h,c->natural_base_h),
    w,h,f->source_pixel_hash,1
   };
   *out=candidate;
   return WF1989_TIMELINE_OK;
  }
  remaining-=f->duration_ticks;
 }
 return WF1989_TIMELINE_MISSING;
}
int wf1989_timeline_native_eligible(const wf1989_timeline_clip *c){
 /* Artwork + timings + hitbox provenance still insufficient to certify a
  * character in the independent engine. A separate actual native gameplay
  * certification gate MUST be implemented and executed. */
 (void)c;
 return 0;
}
