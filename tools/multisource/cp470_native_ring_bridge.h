#ifndef SWF_CP470_NATIVE_RING_BRIDGE_H
#define SWF_CP470_NATIVE_RING_BRIDGE_H
#include "cp469_calibrated_pair.h"
/* Isolated, opt-in renderer adapter. No writes to engine state, clock,
 * collision, actor slots, ROM, sprite tables, or Royal Rumble. */
typedef struct {
    uint32_t view_width, view_height, capacity_pixels;
    uint8_t live_match, ring_scene, native_frame_complete;
    /* Addresses in framebuffer pixels, never inferred from stock actor IDs. */
    swf469_pair_geometry geometry;
    uint32_t attacker_source_index, victim_source_index;
    uint32_t original_animation, sample_ordinal;
} swf470_ring_request;
typedef struct {
    swf469_pair_result artwork;
    uint32_t view_width, view_height;
    uint8_t rendered_on_native_frame;
    uint8_t gameplay_certified;
} swf470_ring_result;
enum { SWF470_OK=0, SWF470_INVALID=-1, SWF470_NOT_IN_MATCH=-2,
       SWF470_SOURCE_UNREADY=-3, SWF470_ART_UNAVAILABLE=-4 };
/* Called only AFTER eng_render_frame(st,pixels,0) has completed and the
 * caller has read wf_view_w()/wf_view_h(). Its output is a diagnostic overlay,
 * NOT a replacement of stock wrestler engine sprite dispatch. */
int swf470_render_ring_overlay(const swf463_catalog *catalog,
 const swf464_source_actor *reviewed, size_t actor_count,
 const swf465_plan *plan, const wf_sa_library *bank, const char *root,
 const swf470_ring_request *request, uint32_t *framebuffer,
 swf470_ring_result *out);
#endif
