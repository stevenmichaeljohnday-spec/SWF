#ifndef WF89_SPRITE_BOUNDS_H
#define WF89_SPRITE_BOUNDS_H
#include <stdint.h>
#include <stddef.h>
typedef struct { unsigned x0,y0,x1,y1; } wf89_rect;
/* Source sprite-only RGBA, reviewed ROI; never infers actor identity or collision. */
int wf89_visible_bounds(const uint8_t *rgba, unsigned width, unsigned height,
                        wf89_rect reviewed, wf89_rect *visible);
#endif
