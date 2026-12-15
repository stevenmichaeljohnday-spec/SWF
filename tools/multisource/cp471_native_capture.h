#ifndef SWF_CP471_NATIVE_CAPTURE_H
#define SWF_CP471_NATIVE_CAPTURE_H
#include "cp471_ring_source_probe.h"
#include <stdint.h>
/* Opt-in diagnostic capture. Coordinates are genuine native projected actor
 * origin plus explicitly provisional developer adjustment, not certified feet. */
int swf471_native_savage_capture(const char *reviewed_argb_file,
 uint32_t *native_frame,uint32_t view_w,uint32_t view_h,
 int32_t projected_actor_x,int32_t projected_actor_y,int32_t provisional_foot_dy,
 const char *out_ppm,swf471_preview_result *report);
#endif
