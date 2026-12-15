#include "pose_catalog.h"
static const swf_pose_asset assets[] = {
#include "pose_asset_catalog.inc"
};
#define N (sizeof(assets)/sizeof(assets[0]))
size_t swf_pose_asset_count(void) { return N; }
const swf_pose_asset *swf_pose_asset_by_id(unsigned id) {
    size_t lo=0,hi=N;
    while(lo<hi){size_t m=lo+(hi-lo)/2;
        if (assets[m].donor_id<id)lo=m+1;else hi=m;
    }
    return lo<N&&assets[lo].donor_id==id ? &assets[lo] : 0;
}
