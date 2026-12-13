#include "pose_engine_probe.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static const cap0_match_session *match;
static uint64_t performer;
static uint32_t config;
static swf_pose_probe_counts counts;
static swf_pose_draw_intent last;
static int have_last;
void swf_pose_engine_probe_attach(const cap0_match_session *session,
    uint64_t performer_id,uint32_t config_id) {
    match=session; performer=performer_id;config=config_id;
    memset(&counts,0,sizeof counts);have_last=0;
}
void swf_pose_engine_probe_detach(void) {
    match=0;performer=0;config=0;have_last=0;
}
swf_pose_probe_counts swf_pose_engine_counts(void) {return counts;}
int swf_pose_engine_last(swf_pose_draw_intent *out) {
    if(!out || !have_last) return 0;
    *out=last;return 1;
}
void swf_pose_engine_observe(unsigned actor,unsigned pose_word,int sx,int sy,
                             unsigned list,int partner) {
    if(counts.raw_events<UINT32_MAX)counts.raw_events++;
    if (!match || !match->actors || actor>=match->capacity || !performer || !config) {
        if(getenv("SWF_CP407_OBSERVE") && counts.raw_events<=6)
            fprintf(stderr,"CP407 raw engine sprite event actor=%u pose=%u list=%u (NOT Savage-bound)\n",
                    actor,pose_word&0x7fffu,list);
        return;
    }
    const cap0_match_actor *a=&match->actors[actor];
    if (!a->occupied || a->performer_id!=performer || a->config_id!=config)
        return;
    cap0_match_ticket t={(uint32_t)actor,a->generation};
    swf_pose_draw_intent candidate;
    swf_dispatch_status s=swf_pose_dispatch_capture(match,t,performer,config,
        pose_word,sx,sy,list,partner,&candidate);
    if(s==SWF_DISPATCH_OK) {
        last=candidate;have_last=1;
        if(counts.resolved<UINT32_MAX)counts.resolved++;
    } else if(counts.rejected<UINT32_MAX) counts.rejected++;
}
