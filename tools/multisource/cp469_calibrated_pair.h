#ifndef SWF_CP469_CALIBRATED_PAIR_H
#define SWF_CP469_CALIBRATED_PAIR_H
#include "cp467_pair_composite.h"
#include "cp468_universal_geometry.h"
/* Source geometry is measured on the same original 41%-stage canonical pose.
 * No damage, input, hitbox or frame-time authority crosses this interface. */
typedef struct {
  swf468_profile attacker, victim;
  swf467_layout layout; /* floor-anchor screen positions are explicitly supplied */
} swf469_pair_geometry;
typedef struct {
  swf467_draw_pair_result pair;
  uint8_t source_silhouettes_calibrated;
  uint8_t provisional_stature_present;
  uint8_t foot_contact_certified;
  uint8_t native_combat_enabled;
} swf469_pair_result;
enum { SWF469_OK=0, SWF469_INVALID=-1, SWF469_UNREVIEWED=-2,
       SWF469_SOURCE_MISSING=-3, SWF469_ART_MISSING=-4,
       SWF469_MEMORY=-5 };
/* Renders BOTH original 41%-stage PNGs, nearest-neighbour resized to their
 * own per-actor CP468 profile with a matching geometric anchor transform.
 * Zero partial writes: caller buffer and result stay unchanged on rejection. */
int swf469_render_calibrated_pair(
 const swf463_catalog *catalog,const swf464_source_actor *reviewed,
 size_t count,const swf465_plan *plan,const wf_sa_library *bank,
 uint32_t attacker_source_index,uint32_t victim_source_index,
 uint32_t original_animation,uint32_t sample_ordinal,
 const char *frame_root,const swf469_pair_geometry *geometry,
 uint32_t *pixels,uint32_t width,uint32_t height,uint32_t stride,
 swf469_pair_result *out);
#endif
