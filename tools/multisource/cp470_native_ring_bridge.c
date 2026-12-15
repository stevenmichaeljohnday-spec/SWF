#include "cp470_native_ring_bridge.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

int swf470_render_ring_overlay(const swf463_catalog *catalog,
 const swf464_source_actor *reviewed, size_t actor_count,
 const swf465_plan *plan, const wf_sa_library *bank, const char *root,
 const swf470_ring_request *request, uint32_t *framebuffer,
 swf470_ring_result *out) {
 if(!request || !framebuffer || !out || !catalog || !reviewed || !plan || !bank ||
    !root || !root[0] || !request->view_width || !request->view_height ||
    request->view_width > 512u || request->view_height > 384u ||
    request->capacity_pixels < (size_t)request->view_width * request->view_height)
   return SWF470_INVALID;
 if(!request->live_match || !request->ring_scene ||
    !request->native_frame_complete) return SWF470_NOT_IN_MATCH;
 /* One calibrated and authenticated pair is committed atomically by CP469.
  * No guessed timings, foot contacts or physical gameplay state. */
 swf469_pair_result source={0};
 const int rc=swf469_render_calibrated_pair(catalog,reviewed,actor_count,
  plan,bank,request->attacker_source_index,request->victim_source_index,
  request->original_animation,request->sample_ordinal,root,
  &request->geometry,framebuffer,request->view_width,request->view_height,
  request->view_width,&source);
 if(rc!=SWF469_OK)
  return rc==SWF469_ART_MISSING?SWF470_ART_UNAVAILABLE:SWF470_SOURCE_UNREADY;
 swf470_ring_result ready={0};
 ready.artwork=source;
 ready.view_width=request->view_width;
 ready.view_height=request->view_height;
 ready.rendered_on_native_frame=1;
 /* Always zero: only full live combat evidence can change certification. */
 *out=ready;
 return SWF470_OK;
}
