#ifndef SWF_CP473_SOURCE_PAIR_INVENTORY_H
#define SWF_CP473_SOURCE_PAIR_INVENTORY_H
#include "wf_source_anim_runtime.h"
#include <stdint.h>
#include <stddef.h>
/* Source-only roster-wide coverage. Output is structural sprite references,
 * NEVER an animation clock, native move ID or playable-wrestler certificate. */
typedef struct {
 uint32_t attacker_actor, victim_actor, source_animation;
 uint32_t linked_victim_animation;
 uint32_t total_ordinals, drawable_paired_ordinals;
 uint32_t placeholder_ordinals, missing_ordinals;
 uint8_t bank_structurally_valid;
 uint8_t original_sprite_bytes_verified,source_cadence_measured;
 uint8_t native_1991_move_mapping_verified,gameplay_certified;
} swf473_source_pair_inventory;
enum {SWF473_SA_OK=0,SWF473_SA_BAD=-1,SWF473_SA_NO_PAIR=-2};
/* Doesn't read donor pixels: can't falsely certify a source PNG/SST.
 * Any placeholder or unlinked frame is rejected from drawable count. */
int swf473_inventory_source_pair(const wf_sa_library *library,
 uint32_t attacker,uint32_t victim,uint32_t source_animation,
 swf473_source_pair_inventory *out);
#endif
