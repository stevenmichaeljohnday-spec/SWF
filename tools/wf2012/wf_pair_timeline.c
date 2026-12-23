#include "wf_pair_timeline.h"
#include <limits.h>
#include <string.h>
static int total_ticks(const wf_pair_timeline *t,uint32_t *total){
    if(!t||!total||!t->phase_ticks||!t->phase_count||t->phase_count>WF_PAIR_MAX_PHASES)
        return WF_PAIR_INVALID;
    uint32_t sum=0;
    for(size_t i=0;i<t->phase_count;i++){
        if(t->phase_ticks[i]==0)return WF_PAIR_INVALID;
        sum+=(uint32_t)t->phase_ticks[i];
    }
    *total=sum;
    return WF_PAIR_OK;
}
int wf_pair_timeline_validate(const wf_pair_timeline *t){
    uint32_t total=0;
    return total_ticks(t,&total);
}
int wf_pair_find_clip(const wf_pair_actor_clip *clips,size_t count,
                      unsigned wrestler,unsigned role,const wf_pair_actor_clip **found){
    if(!found||(!clips&&count)||role>UINT8_MAX)return WF_PAIR_INVALID;
    *found=0;
    for(size_t i=0;i<count;i++)if(clips[i].wrestler==wrestler&&clips[i].role==role){
        if(*found){*found=0;return WF_PAIR_INVALID;}
        *found=&clips[i];
    }
    return *found?WF_PAIR_OK:WF_PAIR_NO_CLIP;
}
int wf_pair_sample_native(const wf_pair_timeline *timeline,
                          const wf_pair_actor_clip *clip,
                          size_t phase,unsigned native_countdown,
                          wf_pair_sample *out){
    if(!out)return WF_PAIR_INVALID;
    memset(out,0,sizeof(*out));
    uint32_t total=0;
    if(total_ticks(timeline,&total)!=WF_PAIR_OK||!clip||!clip->pose||
       !clip->pose_count||clip->pose_count>WF_PAIR_MAX_FRAMES||
       !clip->scale_percent||clip->scale_percent>1000||
       clip->hold_start_ticks>=total||phase>=timeline->phase_count)
        return WF_PAIR_INVALID;
    uint32_t elapsed=0;
    for(size_t i=0;i<phase;i++)elapsed+=timeline->phase_ticks[i];
    unsigned duration=timeline->phase_ticks[phase];
    if(native_countdown>duration)native_countdown=duration;
    elapsed+=duration-native_countdown;
    uint32_t progress=elapsed>clip->hold_start_ticks ? elapsed-clip->hold_start_ticks : 0;
    uint32_t window=total-clip->hold_start_ticks;
    unsigned steps=clip->source_steps?clip->source_steps:(unsigned)clip->pose_count;
    if(steps>WF_PAIR_MAX_FRAMES)return WF_PAIR_INVALID;
    uint64_t source_ordinal=(uint64_t)progress*steps/window;
    if(source_ordinal>=steps)source_ordinal=steps-1;
    uint64_t ordinal=source_ordinal*clip->pose_count/steps;
    int64_t raw=clip->source_offset_x;
    int64_t mag=raw<0?-raw:raw;
    int64_t scaled=(mag*clip->scale_percent+50)/100;
    if(scaled>INT_MAX)return WF_PAIR_INVALID;
    out->pose=clip->pose[ordinal];
    out->ordinal=(unsigned)ordinal;
    out->elapsed_ticks=elapsed;
    out->offset_x=(int)(raw<0?-scaled:scaled);
    return WF_PAIR_OK;
}
