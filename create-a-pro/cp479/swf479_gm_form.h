#ifndef SWF479_GM_FORM_H
#define SWF479_GM_FORM_H
#include <stdint.h>
#include <stddef.h>
/* Read-only bounded GameMaker FORM chunk directory. No mutation of donor data. */
typedef struct {char tag[5];uint64_t offset;uint32_t length;} swf479_chunk;
typedef struct {uint32_t size,count;swf479_chunk *chunks;uint64_t present_mask;} swf479_directory;
enum {SWF479_OK=0,SWF479_INVALID=-1,SWF479_SIZE=-2,SWF479_DUPLICATE=-3,SWF479_MEMORY=-4};
enum {SWF479_SPRT=0,SWF479_TPAG=1,SWF479_TXTR=2,SWF479_OBJT=3,SWF479_CODE=4,SWF479_STRG=5,SWF479_GEN8=6,SWF479_ROOM=7};
int swf479_parse_form(const uint8_t *data,size_t length,swf479_directory *out);
int swf479_find_chunk(const swf479_directory *d,const char tag[4],const swf479_chunk **out);
int swf479_has_sprite_directory(const swf479_directory *d);
void swf479_free(swf479_directory *d);
#endif
