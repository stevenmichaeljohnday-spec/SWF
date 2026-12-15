#ifndef SWF508_GEOMETRY_H
#define SWF508_GEOMETRY_H
#include <stdint.h>
#include <stddef.h>
/* Source preserving two-axis affine nearest-neighbour transform. No filtering/palette alteration. */
typedef struct {
 uint32_t source_w,source_h,canvas_w,canvas_h;
 uint32_t scale_x_q16,scale_y_q16;
 int32_t source_pivot_x,source_pivot_y,canvas_pivot_x,canvas_pivot_y;
} swf508_layout;
int swf508_transform_rgba(const uint8_t *source,size_t source_bytes,uint8_t *destination,size_t destination_bytes,const swf508_layout *layout);
#endif
