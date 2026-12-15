#ifndef SWF_CP455_FRAME_DELTA_H
#define SWF_CP455_FRAME_DELTA_H
#include <stdint.h>
#include <stddef.h>
#include "wf1989_sprite_assembly.h"
/* No invented sprite identities, gameplay actions, or frame boundaries.
 * Pure diagnostic of exact consecutive captured logical-memory snapshots. */
typedef struct {
 uint16_t changed_record_indices[WF1989_SPR_RECORD_COUNT];
 uint16_t changed_palette_indices[WF1989_PALETTE_RAM_BYTES/2u];
 uint16_t changed_records, changed_palette_entries;
 uint16_t enabled_records_previous,enabled_records_current;
 uint16_t enabled_state_transitions;
 uint8_t sprite_padding_changed, complete_source_only;
} swf455_frame_delta;
int swf455_compare_frames(const uint8_t *sprite_before,size_t before_size,
 const uint8_t *palette_before,size_t before_palette_size,
 const uint8_t *sprite_after,size_t after_size,
 const uint8_t *palette_after,size_t after_palette_size,
 swf455_frame_delta *out);
#endif
