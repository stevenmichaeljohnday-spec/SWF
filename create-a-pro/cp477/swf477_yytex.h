#ifndef SWF477_YYTEX_H
#define SWF477_YYTEX_H
#include <stddef.h>
#include <stdint.h>
/* Read-only GameMaker YYTEX importer; no donor bytes in repository. */
typedef struct { uint32_t width,height; size_t length; uint8_t *rgba; } swf477_image;
int swf477_decode_yytex(const uint8_t *input,size_t length,swf477_image *out);
int swf477_extract_rect(const swf477_image *src,uint32_t x,uint32_t y,uint32_t w,uint32_t h,swf477_image *out);
void swf477_image_free(swf477_image *img);
uint64_t swf477_fnv64(const uint8_t *bytes,size_t length);
#endif
