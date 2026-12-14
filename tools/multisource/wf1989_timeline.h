#ifndef SWF_WF1989_TIMELINE_H
#define SWF_WF1989_TIMELINE_H
#include <stdint.h>
#include <stddef.h>
/* All IDs are independent historical Superstars configurations. No ROM
 * wrestler ID or 1991 native combat move ID can enter this API. */
#define WF1989_MAX_CLIP_FRAMES 512u
#define WF1989_MIN_CONFIG 19890020u
#define WF1989_MAX_CONFIG 19890027u
#define WF1989_TIMELINE_VERSION 1u
#define WF1989_INVALID_TICK UINT32_MAX

typedef enum {
 WF1989_TIMELINE_OK=0,
 WF1989_TIMELINE_INVALID=-1,
 WF1989_TIMELINE_MISSING=-2,
 WF1989_TIMELINE_UNVERIFIED=-3
} wf1989_timeline_status;
typedef struct {
 uint32_t ordinal;            /* exact source order: 0,1,...,n-1 */
 uint32_t duration_ticks;     /* authenticated original timing; never guessed */
 uint64_t source_pixel_hash;  /* source frame fingerprint, not a gameplay ID */
 int32_t anchor_x, anchor_y;  /* per-frame SOURCE-space origin coordinates */
 uint16_t src_w, src_h;       /* variable source sprite dimensions */
 uint8_t source_verified;
 uint8_t visual_approved;
} wf1989_timeline_frame;
typedef struct {
 uint32_t config_id;
 uint32_t clip_id;            /* only unique within this actor configuration */
 uint32_t native_action_id;   /* UINT32_MAX means unmapped / unsafe */
 uint16_t natural_base_w,natural_base_h;
 uint16_t approved_base_w,approved_base_h;
 uint16_t count;
 uint8_t complete_source_sequence;
 uint8_t original_timing_verified;
 uint8_t native_collision_verified;
 const wf1989_timeline_frame *frames;
} wf1989_timeline_clip;
typedef struct {
 uint32_t ordinal;
 uint32_t local_tick;
 uint32_t duration_ticks;
 int32_t native_anchor_x,native_anchor_y;
 uint32_t native_w,native_h;
 uint64_t source_pixel_hash;
 uint8_t source_only;
} wf1989_timeline_sample;
/* Preview validation accepts incomplete clips but strictly verifies ordered
 * frames and bounds. If require_authentic=1, missing source/timing rejects. */
int wf1989_timeline_validate(const wf1989_timeline_clip *c,int require_authentic);
int wf1989_timeline_duration(const wf1989_timeline_clip *c,uint32_t *total);
int wf1989_timeline_sample_at(const wf1989_timeline_clip *c,uint32_t tick,
                              wf1989_timeline_sample *sample);
/* This independent artwork library never authorizes native gameplay. */
int wf1989_timeline_native_eligible(const wf1989_timeline_clip *c);
#endif
