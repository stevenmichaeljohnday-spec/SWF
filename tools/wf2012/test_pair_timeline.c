#include "wf_pair_timeline.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
static const uint16_t ticks[6]={9,9,13,21,13,20};
static const unsigned att[14]={640,640,641,641,642,642,643,643,644,644,645,645,646,646};
static const unsigned vic[12]={647,647,648,648,649,649,650,650,651,651,652,652};
int main(void){
    wf_pair_timeline t={ticks,6};
    wf_pair_actor_clip clips[]={
      {45,1,att,14,0,41,0,14},
      {71,2,vic,12,60,41,0,14},
      {72,2,vic,12,-60,41,17,14},
    };
    const wf_pair_actor_clip *found=0;
    wf_pair_sample s;
    assert(wf_pair_timeline_validate(&t)==WF_PAIR_OK);
    assert(wf_pair_find_clip(clips,3,71,2,&found)==WF_PAIR_OK&&found==&clips[1]);
    assert(wf_pair_sample_native(&t,found,0,8,&s)==WF_PAIR_OK);
    assert(s.pose==647&&s.offset_x==25&&s.elapsed_ticks==1);
    assert(wf_pair_sample_native(&t,&clips[1],1,1,&s)==WF_PAIR_OK);
    assert(s.ordinal==1); /* t=17: 14-step action -> 12-step victim resampling. */
    /* Preserve the prior CP418 source-pose projection over all countdowns. */
    unsigned base=0;
    for(size_t phase=0;phase<6;phase++){
        for(unsigned countdown=0;countdown<=ticks[phase];countdown++){
            unsigned elapsed=base+ticks[phase]-countdown;
            unsigned attacker_ordinal=elapsed*14u/85u;
            if(attacker_ordinal>13u)attacker_ordinal=13u;
            unsigned victim_ordinal=attacker_ordinal*12u/14u;
            assert(wf_pair_sample_native(&t,&clips[0],phase,countdown,&s)==WF_PAIR_OK);
            assert(s.pose==att[attacker_ordinal]);
            assert(wf_pair_sample_native(&t,&clips[1],phase,countdown,&s)==WF_PAIR_OK);
            assert(s.pose==vic[victim_ordinal]);
        }
        base+=ticks[phase];
    }
    assert(wf_pair_sample_native(&t,&clips[0],3,11,&s)==WF_PAIR_OK);
    assert(s.pose>=640&&s.pose<=646);
    assert(wf_pair_sample_native(&t,&clips[2],0,9,&s)==WF_PAIR_OK);
    assert(s.pose==647&&s.offset_x==-25);
    assert(wf_pair_sample_native(&t,&clips[2],5,0,&s)==WF_PAIR_OK);
    assert(s.ordinal==11);
    assert(wf_pair_find_clip(clips,3,33,1,&found)==WF_PAIR_NO_CLIP&&found==0);
    clips[2].wrestler=71;
    assert(wf_pair_find_clip(clips,3,71,2,&found)==WF_PAIR_INVALID&&found==0);
    clips[2].wrestler=72;
    assert(wf_pair_sample_native(&t,&clips[0],6,0,&s)==WF_PAIR_INVALID);
    assert(wf_pair_sample_native(&t,&clips[0],0,UINT_MAX,&s)==WF_PAIR_OK&&s.elapsed_ticks==0);
    assert(wf_pair_sample_native(&t,&clips[0],0,0,&s)==WF_PAIR_OK&&s.elapsed_ticks==9);
    wf_pair_actor_clip bad=clips[1];bad.source_offset_x=INT32_MIN;bad.scale_percent=1000;
    assert(wf_pair_sample_native(&t,&bad,0,0,&s)==WF_PAIR_INVALID);
    bad=clips[1];bad.pose_count=WF_PAIR_MAX_FRAMES+1;
    assert(wf_pair_sample_native(&t,&bad,0,0,&s)==WF_PAIR_INVALID);
    bad=clips[1];bad.hold_start_ticks=85;
    assert(wf_pair_sample_native(&t,&bad,0,0,&s)==WF_PAIR_INVALID);
    uint16_t zero[6]={9,9,0,21,13,20};wf_pair_timeline z={zero,6};
    assert(wf_pair_timeline_validate(&z)==WF_PAIR_INVALID);
    assert(wf_pair_sample_native(&t,&clips[0],0,8,0)==WF_PAIR_INVALID);
    puts("CP420_PAIR_TIMELINE_REGRESSION_PASS");
    return 0;
}
