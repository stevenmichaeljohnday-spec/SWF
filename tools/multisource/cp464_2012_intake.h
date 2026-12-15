#ifndef SWF_CP464_2012_INTAKE_H
#define SWF_CP464_2012_INTAKE_H
#include <stddef.h>
#include <stdint.h>
#include "cp463_roster_reconcile.h"
#define SWF464_SOURCE_ACTORS 38u
#define SWF464_SOURCE_ANIMATIONS 269u
#define SWF464_LABEL_CAP 80u

typedef struct {
 char source_actor_label[SWF464_LABEL_CAP];
 char canonical_candidate_key[SWF463_KEY_LEN];
 uint8_t source_package_sha256[32];
 uint8_t source_nested_archive_crc_verified;
 uint8_t source_data_sml_verified;
 /* Reviewed only means 1989/1991 identity equivalence, NOT move approval. */
 uint8_t reviewed_existing_identity;
 /* Nonoverlaps remain candidates; never imply new character is certified. */
 uint16_t animation_definitions, complete_animations,partial_animations,empty_animations;
 uint32_t nonplaceholder_positions,placeholder_positions;
} swf464_source_actor;
typedef enum {
 SWF464_ACTOR_NEW_CANDIDATE=0,
 SWF464_ACTOR_EXISTING_IN_CP463=1,
 SWF464_ACTOR_EXISTING_1991_UNLOADED=2
} swf464_actor_status;
typedef struct {
 swf464_actor_status status[SWF464_SOURCE_ACTORS];
 size_t existing_in_cp463,existing_1991_unloaded,new_candidates;
 uint32_t complete_animation_pairs,nonplaceholder_positions,placeholder_positions;
 uint8_t gameplay_enabled;
} swf464_intake_plan;
/* No changes to CP463 catalogue or 1991 native engine. Reject unknown links.
 * Reconciliation output is a review-only, ordered staging manifest. */
int swf464_validate_original_intake(const swf463_catalog *catalog,
 const swf464_source_actor *actors,size_t count,swf464_intake_plan *plan);
#endif
