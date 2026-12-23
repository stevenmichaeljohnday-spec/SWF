#include "wf_source_unity.h"
#include <limits.h>
#include <string.h>
static int valid_source(unsigned source){
    return source>=WF_SOURCE_ORIGINAL_1991 && source<=WF_SOURCE_RETROMANIA;
}
static int valid_row(const wf_unity_binding *b){
    if(!b||!valid_source(b->source)||b->role==0 ||b->role>2 ||
       b->native_move>255u||b->scale_percent==0||b->scale_percent>1000||
       b->pose_min>b->pose_max||b->pose_max>UINT16_MAX||
       (b->evidence&~(WF_UNITY_POSES_VERIFIED|WF_UNITY_GEOMETRY_VERIFIED|WF_UNITY_TIMING_VERIFIED)))
        return 0;
    /* Native baseline units; currently verified 2012 import scale is 41%.
     * Other donors require independently calibrated geometry per mapping. */
    if(b->source==WF_SOURCE_ORIGINAL_1991&&b->scale_percent!=100)return 0;
    if(b->source==WF_SOURCE_WF2012&&b->scale_percent!=41)return 0;
    return 1;
}
int wf_unity_validate(const wf_unity_binding *rows,size_t n){
    if(!rows||!n||n>4096)return WF_UNITY_BAD;
    for(size_t i=0;i<n;i++){
        if(!valid_row(&rows[i]))return WF_UNITY_BAD;
        for(size_t j=0;j<i;j++)
            if(rows[j].wrestler==rows[i].wrestler&&
               rows[j].native_move==rows[i].native_move&&
               rows[j].role==rows[i].role)return WF_UNITY_BAD;
    }
    return WF_UNITY_OK;
}
int wf_unity_lookup(const wf_unity_binding *rows,size_t n,unsigned wrestler,
                    unsigned native_move,unsigned role,const wf_unity_binding **out){
    if(!out)return WF_UNITY_BAD;
    *out=NULL;
    if(!rows||!n||n>4096||role==0||role>2||native_move>255)return WF_UNITY_BAD;
    for(size_t i=0;i<n;i++){
        if(!valid_row(&rows[i]))return WF_UNITY_BAD;
        if(rows[i].wrestler==wrestler&&rows[i].native_move==native_move&&rows[i].role==role){
            if(*out){*out=NULL;return WF_UNITY_BAD;}
            *out=&rows[i];
        }
    }
    return *out?WF_UNITY_OK:WF_UNITY_MISSING;
}
int wf_unity_prepare_clip(const wf_unity_binding *b,
                          const wf_pair_actor_clip *unbound,wf_pair_actor_clip *out){
    if(!out)return WF_UNITY_BAD;
    memset(out,0,sizeof *out);
    if(!valid_row(b)||!unbound||unbound->wrestler!=b->wrestler||
       unbound->role!=b->role||!unbound->pose||
       unbound->pose_count==0||unbound->pose_count>WF_PAIR_MAX_FRAMES||
       unbound->scale_percent!=0)return WF_UNITY_BAD;
    for(size_t i=0;i<unbound->pose_count;i++)
        if(unbound->pose[i]<b->pose_min||unbound->pose[i]>b->pose_max)
            return WF_UNITY_BAD;
    /* Source only determines visual mapping. Native action mechanics are invariant. */
    *out=*unbound;
    out->scale_percent=b->scale_percent;
    out->source_offset_x=b->source_offset_x;
    return WF_UNITY_OK;
}
int wf_unity_certified(const wf_unity_binding *b){
    if(!valid_row(b))return WF_UNITY_BAD;
    return (b->evidence==(WF_UNITY_POSES_VERIFIED|WF_UNITY_GEOMETRY_VERIFIED|
                           WF_UNITY_TIMING_VERIFIED))?WF_UNITY_OK:WF_UNITY_UNCERTIFIED;
}
