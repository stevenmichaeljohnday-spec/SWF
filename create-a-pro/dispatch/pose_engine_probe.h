#ifndef SWF_CP407_POSE_ENGINE_PROBE_H
#define SWF_CP407_POSE_ENGINE_PROBE_H
#include "pose_dispatch.h"
#include <stdint.h>
void swf_pose_engine_probe_attach(const cap0_match_session *session,
    uint64_t savage_performer_id,uint32_t savage_config_id);
void swf_pose_engine_probe_detach(void);
void swf_pose_engine_observe(unsigned actor, unsigned engine_pose_word,
    int sx,int sy,unsigned list,int partner);
typedef struct { uint32_t raw_events, resolved, rejected; } swf_pose_probe_counts;
swf_pose_probe_counts swf_pose_engine_counts(void);
int swf_pose_engine_last(swf_pose_draw_intent *out);
#endif
