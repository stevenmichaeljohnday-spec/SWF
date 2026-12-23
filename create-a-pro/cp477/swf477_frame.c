#include "swf477_frame.h"
void swf477_frame_free(swf477_frame *f){if(!f)return;swf477_image_free(&f->source_pixels);f->target_geometry=(swf476_frame){0};}
int swf477_import_frame(const swf477_image *atlas,uint32_t x,uint32_t y,
 const swf476_profile *profile,const swf476_frame *pose,swf477_frame *out){
 swf477_frame tmp={0};
 if(!atlas||!profile||!pose||!out||!pose->width||!pose->height||
 swf476_transform(profile,pose,&tmp.target_geometry)!=0)return -1;
 if(swf477_extract_rect(atlas,x,y,pose->width,pose->height,&tmp.source_pixels)!=0)return -1;
 *out=tmp;return 0;
}
