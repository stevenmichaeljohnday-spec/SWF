#ifndef SWF507_GEOMETRY_H
#define SWF507_GEOMETRY_H
#include <stdint.h>
#include <stddef.h>
/* Deterministic non-generative pixel remapping. Source art remains untouched.
 * Fixed canvas enables retention of source motion excursions without cropping.
 */
typedef struct { uint32_t source_w,source_h,canvas_w,canvas_h,scale_q16;
  int32_t source_pivot_x,source_pivot_y,canvas_pivot_x,canvas_pivot_y; } swf507_layout;
/* Returns 1 on valid inputs. 0 on invalid layout/buffers. Destination is transparent. */
int swf507_transform_rgba(const uint8_t *source, size_t source_bytes,
 uint8_t *destination,size_t destination_bytes,const swf507_layout *layout);
#endif
