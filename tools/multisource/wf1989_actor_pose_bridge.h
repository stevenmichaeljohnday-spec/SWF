#ifndef WF1989_ACTOR_POSE_BRIDGE_H
#define WF1989_ACTOR_POSE_BRIDGE_H
#include "wf1989_sprite_assembly.h"
#include "wf1989_registry.h"
#include <stdint.h>
#include <stddef.h>
/* Preview-only actor grouping. Caller MUST supply manually reviewed sprite
 * RAM record IDs from genuine source capture. Never invent a wrestler ID
 * from tile appearance or infer gameplay/animation completeness. */
typedef struct {
 uint64_t performer_id;
 uint32_t config_id;
 uint32_t selected_records;
 wf1989_sprite_frame preview;
 uint8_t grouping_reviewed,gameplay_certified;
} wf1989_actor_sprite_preview;
int wf1989_extract_reviewed_actor(const wf1989_sprite_frame *source,
 uint32_t config_id,const uint16_t *record_ids,size_t n,
 int grouping_reviewed,wf1989_actor_sprite_preview *out);
#endif
