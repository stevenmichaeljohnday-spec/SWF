#include "historical_pose.h"
#include <limits.h>
#include <stddef.h>
static const swf_hist_pose history[] = {
#include "historical_poses.inc"
};
#define HIST_COUNT (sizeof(history)/sizeof(history[0]))
size_t swf_hist_count(void) { return HIST_COUNT; }
static int64_t scale_41_micro(int64_t v) {
    /* All source anchors are <366 source pixels; mathematically safe. */
    int64_t p=v*41;
    return p<0 ? -((-p+50)/100) : (p+50)/100;
}
int32_t swf_hist_to_px(int64_t micro) {
    int64_t n = micro/1000000;
    int64_t rem = micro%1000000;
    if (rem>=500000) n++;
    if (rem<=-500000) n--;
    if (n>INT32_MAX) return INT32_MAX;
    if (n<INT32_MIN) return INT32_MIN;
    return (int32_t)n;
}
swf_hist_status swf_hist_lookup(unsigned id,swf_hist_pose *out,
                                swf_hist_anchor *anchor) {
    if (!out || !anchor) return SWF_HIST_NULL;
    size_t lo=0,hi=HIST_COUNT;
    while (lo<hi) {
        size_t mid=lo+(hi-lo)/2;
        if (history[mid].native_pose<id) lo=mid+1;
        else hi=mid;
    }
    if (lo==HIST_COUNT || history[lo].native_pose!=id) return SWF_HIST_NOT_FOUND;
    swf_hist_pose pose=history[lo];
    int64_t x=(int64_t)pose.legacy_x*1000000;
    int64_t y=(int64_t)pose.legacy_y*1000000;
    /* Historical source values: do not truncate to CP405 legacy integers. */
    if (id==360) x=63407425;
    if (id==361) x=111407433;
    *out=pose;
    *anchor=(swf_hist_anchor){x,y,scale_41_micro(x),scale_41_micro(y)};
    return SWF_HIST_OK;
}
swf_hist_status swf_hist_for_actor(const cap0_match_session *session,
    cap0_match_ticket ticket, uint64_t performer_id,uint32_t config_id,
    unsigned id,swf_hist_pose *out,swf_hist_anchor *anchor) {
    if (!session || !out || !anchor) return SWF_HIST_NULL;
    const cap0_match_actor *a=cap0_match_get(session,ticket);
    if (!a || a->performer_id!=performer_id || a->config_id!=config_id)
        return SWF_HIST_STALE;
    return swf_hist_lookup(id,out,anchor);
}
