#ifndef SWF_CP467_PAIR_COMPOSITE_H
#define SWF_CP467_PAIR_COMPOSITE_H
#include "cp466_source_preview.h"
#include "wf_source_compositor.h"

/* Read-only C11, atomic pixel commit. No native combat event is dispatched.
 * The engine caller provides two explicit draw anchors and an optional
 * painter's order. Provenance and source-frame legitimacy are checked first.
 * Live native actor identities are NEVER inferred from stock object slots. */
enum { SWF467_OK=0, SWF467_BAD=-1, SWF467_NOT_REVIEWED=-2,
       SWF467_SOURCE_ABSENT=-3, SWF467_RENDER_ABSENT=-4,
       SWF467_MEMORY=-5 };
typedef struct {
 int32_t attacker_x,attacker_y,victim_x,victim_y;
 uint8_t attacker_flip_x,victim_flip_x;
 uint8_t victim_on_top; /* artistically explicit; not inferred combat state */
} swf467_layout;
typedef struct {
 swf466_pair_preview source;
 wf_sc_draw_result attacker,victim;
 uint8_t generated_from_original_source;
 uint8_t native_combat_enabled;
 uint8_t native_1991_move_bound;
 uint8_t timing_certified;
} swf467_draw_pair_result;
/* On any error, framebuffer and out are byte-for-byte unchanged. No fallback.
 * Requires caller-provided authenticated source bank + original source PNGs. */
int swf467_composite_pair(const swf463_catalog *catalog,
 const swf464_source_actor *reviewed,size_t count,const swf465_plan *plan,
 const wf_sa_library *bank,uint32_t attacker_source_index,
 uint32_t victim_source_index,uint32_t original_animation,
 uint32_t original_sample_ordinal,const char *frame_root,
 const swf467_layout *layout,uint32_t *pixels,
 uint32_t width,uint32_t height,uint32_t stride,
 swf467_draw_pair_result *out);
#endif
