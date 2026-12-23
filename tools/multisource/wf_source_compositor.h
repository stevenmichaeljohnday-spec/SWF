#ifndef SWF_SOURCE_COMPOSITOR_H
#define SWF_SOURCE_COMPOSITOR_H
#include "wf_source_anim_runtime.h"
#include <stddef.h>
#include <stdint.h>
/* Pure renderer-facing sprite reader. Source animation ID and ordinal are
 * EXPLICIT developer inputs, never inferred as native 1991 combat move IDs. */
enum {WF_SC_OK=0, WF_SC_BAD=-1, WF_SC_UNAVAILABLE=-2,
      WF_SC_PLACEHOLDER=-3, WF_SC_PNG_MISMATCH=-4};
typedef struct {
  uint32_t actor, animation, ordinal;
  int32_t screen_x, screen_y; /* Desired location of AUTHOR-DEFINED sprite anchor. */
  uint8_t flip_x;           /* Explicit; source facing is not native facing. */
} wf_sc_draw_request;
typedef struct {
  uint32_t actor, animation, ordinal;
  char asset_key[17];
  int32_t x,y;
  uint16_t width,height;
  uint32_t drawn_pixels;
} wf_sc_draw_result;
/* Cross-engine, source-neutral raw image entry point. The caller supplies a
 * reviewed 16-hex content key, expected artwork dimensions and explicit
 * destination. It does NOT infer source scale, character or combat behavior.
 * 1989 Superstars art can use original 100% dimensions, while imported 2012
 * artwork remains at verified 41%, without separate sprite rendering code. */
typedef struct {
 const char *asset_key;
 uint16_t expected_width, expected_height;
 int32_t left, top;
 uint8_t flip_x;
} wf_sc_raw_request;
int wf_sc_raw_probe(const char *root,const wf_sc_raw_request *req,
                    unsigned canvas_w,unsigned canvas_h);
int wf_sc_raw_draw(const char *root,const wf_sc_raw_request *req,
                   uint32_t *pixels,unsigned width,unsigned height,
                   unsigned stride_pixels,wf_sc_draw_result *result);
/* Cache is reusable across every wrestler, not bound to any roster limit.
 * No native engine state is changed, no stock sprite is replaced. */
void wf_sc_cache_reset(void);
/* Source-pose availability preflight to preserve native fallback on missing art. */
int wf_sc_probe(const wf_sa_library *library,const char *frame_root,
                const wf_sc_draw_request *req,unsigned canvas_w,unsigned canvas_h);
int wf_sc_draw(const wf_sa_library *library, const char *frame_root,
               const wf_sc_draw_request *req,
               uint32_t *framebuffer,unsigned width,unsigned height,
               unsigned stride_pixels,wf_sc_draw_result *result);
#include "cp469_header_extension.inc"
#endif
