#ifndef SWF_FRAME_TRACE_H
#define SWF_FRAME_TRACE_H
#include <stdint.h>
/* Optional observational trace from CP380 native spriteram emission.
 * Producer must identify actor slots after successful native emission.
 * These are object/pose records, NOT pixel mask measurements or hitboxes. */
typedef struct {
    uint32_t frame;
    int32_t actor_slot;
    int32_t wrestler_id;
    int32_t partner_slot;
    uint32_t pose_word;
    int32_t sx;
    int32_t sy;
    uint32_t sprite_first;
    uint32_t sprite_end;
    uint32_t composed_partner_row;
} swf_frame_trace_event;
/* SWF_FRAME_TRACE filename enables opt-in JSONL output, maximum 50,000
 * observations per run. Without env, functions have no filesystem effects. */
void swf_frame_trace_observe(const swf_frame_trace_event *event);
void swf_frame_trace_close(void);
uint32_t swf_frame_trace_count(void);
#endif
