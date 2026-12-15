#include "savage_player.h"
#include <limits.h>
#include <string.h>
static savage_player_status validate(const savage_player *p,
    uint64_t performer, uint32_t config, uint32_t generation) {
    if (!p) return SAVAGE_PLAYER_NULL;
    if (!p->bound) return SAVAGE_PLAYER_NOT_BOUND;
    if (p->performer_id!=performer || p->config_id!=config ||
        p->generation!=generation) return SAVAGE_PLAYER_STALE;
    return SAVAGE_PLAYER_OK;
}
savage_player_status savage_player_bind(savage_player *p,
    uint64_t performer, uint32_t config, uint32_t generation) {
    if (!p) return SAVAGE_PLAYER_NULL;
    if (!performer || !config || !generation ||
        performer==UINT64_MAX || config==UINT32_MAX) return SAVAGE_PLAYER_INVALID;
    memset(p,0,sizeof(*p));
    p->performer_id=performer;
    p->config_id=config;
    p->generation=generation;
    p->bound=true;
    return SAVAGE_PLAYER_OK;
}
savage_player_status savage_player_reset(savage_player *p) {
    if (!p) return SAVAGE_PLAYER_NULL;
    memset(p,0,sizeof(*p));
    return SAVAGE_PLAYER_OK;
}
savage_player_status savage_player_set_track(savage_player *p,
    uint64_t performer, uint32_t config, uint32_t generation,
    uint32_t animation_id, bool loop) {
    savage_player_status s=validate(p,performer,config,generation);
    if (s!=SAVAGE_PLAYER_OK) return s;
    if (!swf_savage_frame_count(animation_id)) return SAVAGE_PLAYER_UNKNOWN_TRACK;
    p->animation_id=animation_id;
    p->frame=0;
    p->loop=loop;
    p->track_selected=true;
    return SAVAGE_PLAYER_OK;
}
savage_player_status savage_player_advance(savage_player *p,
    uint64_t performer, uint32_t config, uint32_t generation) {
    savage_player_status s=validate(p,performer,config,generation);
    if (s!=SAVAGE_PLAYER_OK) return s;
    if (!p->track_selected) return SAVAGE_PLAYER_UNKNOWN_TRACK;
    if (!swf_savage_frame_count(p->animation_id)) return SAVAGE_PLAYER_UNKNOWN_TRACK;
    p->frame=swf_savage_next_frame(p->animation_id,p->frame,p->loop);
    return SAVAGE_PLAYER_OK;
}
savage_player_status savage_player_preview_draw(const savage_player *p,
    uint64_t performer, uint32_t config, uint32_t generation,
    int32_t x,int32_t y,savage_draw_command *out) {
    if (!out) return SAVAGE_PLAYER_NULL;
    savage_player_status s=validate(p,performer,config,generation);
    if (s!=SAVAGE_PLAYER_OK) return s;
    if (!p->track_selected) return SAVAGE_PLAYER_UNKNOWN_TRACK;
    const swf_savage_frame *f=swf_savage_frame_at(p->animation_id,p->frame);
    if (!f) return SAVAGE_PLAYER_UNKNOWN_TRACK;
    int64_t left=(int64_t)x - f->display_width/2;
    int64_t top=(int64_t)y - f->display_height;
    if (left<INT32_MIN || left>INT32_MAX || top<INT32_MIN || top>INT32_MAX)
        return SAVAGE_PLAYER_INVALID;
    savage_draw_command cmd={f->source_filename,p->animation_id,p->frame,
        f->source_width,f->source_height,f->display_width,f->display_height,
        (int32_t)left,(int32_t)top};
    *out=cmd;
    return SAVAGE_PLAYER_OK;
}
