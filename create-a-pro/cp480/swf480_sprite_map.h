
#ifndef SWF480_SPRITE_MAP_H
#define SWF480_SPRITE_MAP_H
#include <stddef.h>
#include <stdint.h>
#include "swf479_gm_form.h"
typedef struct {
 uint16_t source_x,source_y,source_w,source_h,target_x,target_y,target_w,target_h,bbox_w,bbox_h;
 int16_t page_id;uint32_t file_offset;
} swf480_tpag;
typedef struct {uint32_t file_offset,name_address,width,height,first_frame,frame_count;char name[128];} swf480_sprite;
typedef struct {swf480_tpag *pages;uint32_t page_count;swf480_sprite *sprites;uint32_t sprite_count;uint32_t *frame_page_indices;uint32_t frame_count;} swf480_map;
enum {SWF480_OK=0,SWF480_INVALID=-1,SWF480_UNSUPPORTED=-2,SWF480_OOM=-3};
int swf480_parse_legacy(const uint8_t*,size_t,const swf479_directory*,swf480_map*);
int swf480_frame_page(const swf480_map*,uint32_t,uint32_t,const swf480_tpag**);
void swf480_map_free(swf480_map*);
#endif
