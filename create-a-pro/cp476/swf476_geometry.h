#ifndef SWF476_GEOMETRY_H
#define SWF476_GEOMETRY_H
#include <stdint.h>
#include <stddef.h>
/* Source-neutral geometry adapter: coordinates are local sprite pixels.
 * No raster editing or gameplay release certification occurs here. */
typedef struct { int32_t x,y; } swf476_point;
typedef struct { int32_t x,y,w,h; } swf476_rect;
typedef struct { uint32_t base_w,base_h,target_w,target_h; } swf476_profile;
typedef struct { uint32_t width,height; swf476_point foot,grip,impact; swf476_rect collision; } swf476_frame;
int swf476_validate_profile(const swf476_profile *p);
int swf476_transform(const swf476_profile *p,const swf476_frame *in,swf476_frame *out);
#endif
