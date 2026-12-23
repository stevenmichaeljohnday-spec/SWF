#ifndef SWF_CP466_SOURCE_PREVIEW_H
#define SWF_CP466_SOURCE_PREVIEW_H
#include <stddef.h>
#include <stdint.h>
#include "cp465_2012_catalog_bridge.h"
#include "wf_source_anim_runtime.h"
/* Isolated rendering-only path. Never dispatches native 1991 combat events. */
typedef enum {
 SWF466_OK=0, SWF466_INVALID=-1, SWF466_UNREVIEWED=-2,
 SWF466_MISSING=-3, SWF466_PLACEHOLDER=-4,
 SWF466_EXTERNAL=-5
} swf466_result;
typedef struct {
 char canonical_key[SWF463_KEY_LEN];
 uint32_t source_config_id, source_actor_index;
 wf_sa_sample source_frame;
} swf466_draw;
typedef struct {
 swf466_draw attacker, victim;
 uint32_t original_source_animation, sample_ordinal;
 uint8_t independent_native_gameplay_enabled;
 uint8_t contact_damage_enabled;
 uint8_t source_timing_certified;
} swf466_pair_preview;
/* Requires CP464 original archive digests, CP465 reviewed registrations,
 * and actual CP443 decoded source sprite references. The 30 pending identities
 * cannot enter here until separately reviewed and registered.
 * out is not modified on failure. */
swf466_result swf466_preview_pair(
 const swf463_catalog *catalog, const swf464_source_actor *reviewed,
 size_t reviewed_count, const swf465_plan *registered,
 const wf_sa_library *source_bank, uint32_t attacker_source_index,
 uint32_t victim_source_index, uint32_t original_source_animation,
 uint32_t sample_ordinal, swf466_pair_preview *out);
#endif
