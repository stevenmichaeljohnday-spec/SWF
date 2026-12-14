#ifndef SWF481_RETRO_MAP_H
#define SWF481_RETRO_MAP_H
#include <stddef.h>
#include <stdint.h>
#include "swf479_gm_form.h"
typedef struct {
 uint16_t x,y,w,h,offset_x,offset_y,trim_w,trim_h,canvas_w,canvas_h,texture_id;
} swf481_page;
typedef struct {
 uint32_t file_offset, width,height,frame_start,frame_count;
 char name[192];
} swf481_sprite;
typedef struct {
 char name[96];uint32_t first_texture,texture_count;
} swf481_group;
typedef struct {
 swf481_sprite *sprites;swf481_page *pages;uint32_t *frame_page;
 swf481_group *groups;uint32_t *texture_group;
 uint32_t nsprites,npages,nframes,ntextures,ngroups;
} swf481_catalog;
int swf481_parse(const unsigned char*,size_t,const swf479_directory*,swf481_catalog*);
void swf481_free(swf481_catalog*);
int swf481_get(const swf481_catalog*,uint32_t,uint32_t,const swf481_page**);
int swf481_get_group(const swf481_catalog*,uint16_t,const char**);
#endif
