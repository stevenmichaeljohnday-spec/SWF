#ifndef SWF_CP471_RING_SOURCE_PROBE_H
#define SWF_CP471_RING_SOURCE_PROBE_H
#include "cp468_universal_geometry.h"
#include <stddef.h>
#include <stdint.h>
/* Diagnostic-only, post-native-render compositing. No native combat dispatch. */
typedef struct {
    swf468_profile profile;
    swf468_point source_foot;
    swf468_point native_screen_foot;
    uint32_t src_width,src_height;
    uint32_t view_width,view_height;
    uint8_t real_native_frame,live_match_scene,reviewed_source_hash;
} swf471_preview_request;
typedef struct {
    swf468_rect projected_bounds;
    uint32_t opaque_source_pixels,composited_pixels;
    uint8_t native_frame_used,source_geometry_provisional;
    uint8_t animation_timing_certified,foot_contact_certified;
    uint8_t native_combat_enabled,gameplay_certified;
} swf471_preview_result;
enum {SWF471_OK=0,SWF471_BAD=-1,SWF471_NOT_READY=-2,
      SWF471_NO_VISIBLE_ART=-3,SWF471_NO_MEMORY=-4};
/* Atomic compositing: unchanged framebuffer/result on any unsuccessful return.
 * Pixel inputs/outputs are 0xAARRGGBB, same as native rendering.
 * Caller must verify reviewed asset SHA-256 before marking source evidence. */
int swf471_preview_source_on_native_ring(const swf471_preview_request *request,
 const uint32_t *source_pixels,size_t source_capacity,
 uint32_t *framebuffer,size_t framebuffer_capacity,swf471_preview_result *out);
#endif
