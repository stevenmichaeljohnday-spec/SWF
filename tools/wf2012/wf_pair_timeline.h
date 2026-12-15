#ifndef SWF_WF_PAIR_TIMELINE_H
#define SWF_WF_PAIR_TIMELINE_H
#include <stddef.h>
#include <stdint.h>
/* Engine-neutral, read-only animation sampling. Callers own the native event. */
#define WF_PAIR_MAX_PHASES 16u
#define WF_PAIR_MAX_FRAMES 4096u
typedef struct {
    const uint16_t *phase_ticks;
    size_t phase_count;
} wf_pair_timeline;
typedef struct {
    uint16_t wrestler;
    uint8_t role;
    const unsigned *pose;
    size_t pose_count;
    int32_t source_offset_x;
    uint16_t scale_percent;
    uint32_t hold_start_ticks;
    /* Optional source choreography samples before role-specific resampling. */
    uint16_t source_steps;
} wf_pair_actor_clip;
typedef struct {
    unsigned pose;
    int offset_x;
    unsigned ordinal;
    uint32_t elapsed_ticks;
} wf_pair_sample;
enum {WF_PAIR_OK=0, WF_PAIR_INVALID=-1, WF_PAIR_NO_CLIP=-2};
int wf_pair_timeline_validate(const wf_pair_timeline *t);
/* A missing clip is never silently replaced by a different wrestler's art. */
int wf_pair_find_clip(const wf_pair_actor_clip *clips,size_t count,
                      unsigned wrestler,unsigned role,const wf_pair_actor_clip **found);
int wf_pair_sample_native(const wf_pair_timeline *timeline,
                          const wf_pair_actor_clip *clip,
                          size_t phase,unsigned native_countdown,
                          wf_pair_sample *out);
#endif
