#ifndef SWF_WF_SOURCE_UNITY_H
#define SWF_WF_SOURCE_UNITY_H
#include <stddef.h>
#include <stdint.h>
#include "wf_pair_timeline.h"
/* Donor identifiers are provenance, not alternate engines or physics systems. */
typedef enum {
    WF_SOURCE_ORIGINAL_1991=1,
    WF_SOURCE_SUPERSTARS_1989=2,
    WF_SOURCE_BASIC_FUN=3,
    WF_SOURCE_WF2012=4,
    WF_SOURCE_RETROMANIA=5
} wf_source_id;
/* Quality bits must be granted from evidence, never inferred by the loader. */
enum {WF_UNITY_POSES_VERIFIED=1u,WF_UNITY_GEOMETRY_VERIFIED=2u,
      WF_UNITY_TIMING_VERIFIED=4u};
typedef struct {
    uint16_t wrestler;
    uint16_t native_move;
    uint8_t role;
    uint8_t source;
    uint16_t scale_percent;
    int32_t source_offset_x;
    unsigned pose_min,pose_max;
    uint8_t evidence;
} wf_unity_binding;
enum {WF_UNITY_OK=0,WF_UNITY_BAD=-1,WF_UNITY_MISSING=-2,
      WF_UNITY_UNCERTIFIED=-3};
/* Exact identity+move+role only: never borrow another wrestler's animation. */
int wf_unity_lookup(const wf_unity_binding *rows,size_t n,unsigned wrestler,
                    unsigned native_move,unsigned role,const wf_unity_binding **out);
/* Validate the entire registry before attaching it to a factory profile. */
int wf_unity_validate(const wf_unity_binding *rows,size_t n);
/* All declared sprite poses must belong to the bound donor frame range. */
int wf_unity_prepare_clip(const wf_unity_binding *b,
                          const wf_pair_actor_clip *unbound,wf_pair_actor_clip *out);
/* Promotion requires independent source/geometry/timing evidence. */
int wf_unity_certified(const wf_unity_binding *b);
/* Presentation only: native hit-boxes, HP, knockback, damage remain the 1991 engine's. */
#endif
