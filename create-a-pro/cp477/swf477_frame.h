#ifndef SWF477_FRAME_H
#define SWF477_FRAME_H
#include "swf477_yytex.h"
#include "../cp476/swf476_geometry.h"
/* Original raster crop and separate target frame/anchor geometry. */
typedef struct {swf477_image source_pixels;swf476_frame target_geometry;} swf477_frame;
int swf477_import_frame(const swf477_image *atlas,uint32_t x,uint32_t y,
 const swf476_profile *profile,const swf476_frame *source_pose,swf477_frame *out);
void swf477_frame_free(swf477_frame *frame);
#endif
