#include "wf1989_timeline.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 wf1989_timeline_frame frames[3]={
  {0,2,0x123,22,87,44,87,1,1},
  {1,5,0x234,24,88,55,91,1,0},
  {2,3,0x345,21,80,43,96,1,0}
 };
 wf1989_timeline_clip c={19890021,3,UINT32_MAX,44,87,54,106,3,1,1,0,frames};
 uint32_t sum=0;
 assert(wf1989_timeline_validate(&c,1)==0);
 assert(wf1989_timeline_duration(&c,&sum)==0&&sum==10);
 wf1989_timeline_sample s={0};
 for(uint32_t t=0;t<10;t++){
  assert(wf1989_timeline_sample_at(&c,t,&s)==0);
  uint32_t expected=t<2?0:t<7?1:2;
  assert(s.ordinal==expected&&s.local_tick==(t<2?t:t<7?t-2:t-7));
  assert(s.source_only);
 }
 assert(wf1989_timeline_sample_at(&c,10,&s)==WF1989_TIMELINE_MISSING);
 assert(!wf1989_timeline_native_eligible(&c));
 assert(s.native_w==53 && s.native_h==117); /* consistent baseline ratio */
 c.original_timing_verified=0;
 assert(wf1989_timeline_sample_at(&c,0,&s)==WF1989_TIMELINE_UNVERIFIED);
 c.original_timing_verified=1;
 c.complete_source_sequence=0;
 assert(wf1989_timeline_sample_at(&c,0,&s)==WF1989_TIMELINE_UNVERIFIED);
 c.complete_source_sequence=1;
 frames[1].source_verified=0;
 assert(wf1989_timeline_sample_at(&c,0,&s)==WF1989_TIMELINE_UNVERIFIED);
 frames[1].source_verified=1;
 frames[1].ordinal=0;
 assert(wf1989_timeline_validate(&c,0)==WF1989_TIMELINE_INVALID);
 frames[1].ordinal=1;
 frames[0].duration_ticks=0;
 assert(wf1989_timeline_validate(&c,0)==WF1989_TIMELINE_INVALID);
 frames[0].duration_ticks=2;
 c.config_id=3;
 assert(wf1989_timeline_validate(&c,0)==WF1989_TIMELINE_INVALID);
 c.config_id=19890021;
 c.count=0;
 assert(wf1989_timeline_validate(&c,0)==WF1989_TIMELINE_INVALID);
 puts("CP452 timeline PASS: variable-size poses, exact durations, per-pose anchors, full-source and release rejection");
}
