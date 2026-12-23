#ifndef SWF_CP449_PAIR_BRIDGE_H
#define SWF_CP449_PAIR_BRIDGE_H
#include "wf_source_anim_runtime.h"
#include "cp448_move_events.h"
#include "cp448_geometry.h"
#include <stdint.h>
/* Source IDs are NOT equivalent to native WrestleFest 1991 move IDs. */
enum {SWF_PAIR_OK=0,SWF_PAIR_INVALID=-1,SWF_PAIR_UNAVAILABLE=-2,
SWF_PAIR_PLACEHOLDER=-3,SWF_PAIR_NOT_CERTIFIED=-4};
typedef struct {
 uint32_t attacker_actor,victim_actor,attacker_animation,victim_animation;
 uint32_t attacker_frames,victim_frames,timeline_frames;
 uint8_t reciprocal,unequal_length;
} swf_pair_plan;
typedef struct {
 uint32_t timeline_frame,attacker_ordinal,victim_ordinal;
 wf_sa_sample attacker,victim;
 uint8_t source_only;
} swf_pair_frame;
typedef struct {
 swf_transformed_pose attacker,victim;
 uint8_t source_only;
} swf_pair_poses;
int swf_pair_build(const wf_sa_library *lib,uint32_t attacker_actor,
 uint32_t animation,uint32_t victim_actor,int require_reciprocal,swf_pair_plan *out);
int swf_pair_sample(const wf_sa_library *lib,const swf_pair_plan *plan,
 uint32_t frame,swf_pair_frame *out);
int swf_pair_preview_poses(const swf_pair_frame *frame,
 const swf_geometry_profile *attacker_profile,
 const swf_geometry_profile *victim_profile,
 swf_point attacker_origin,swf_point victim_origin,swf_pair_poses *out);
/* Validates explicit caller-provided evidence flags; this is NOT a visual
 * certification or an implicit native source crosswalk. */
int swf_pair_native_gate(const swf_pair_plan *plan,const swf_move_event *event);
#endif
