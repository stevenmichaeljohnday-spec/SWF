#ifndef SWF506_NAMED_LIBRARY_H
#define SWF506_NAMED_LIBRARY_H
#include <stdint.h>
#include "swf505_bank.h"
/* Original-pixel source-name lookup only. No gameplay roles, timing, or pairing certified. */
typedef struct swf506_library swf506_library;
typedef struct {uint32_t candidate,source_in_sprite,source_counterpart_sprite,source_in_frames,source_counterpart_frames;} swf506_pair;
swf506_library *swf506_open(const char *bank_path,const char *name_index_path);
int swf506_find(const swf506_library *library,const char *actor_group,const char *source_stem,swf506_pair *result);
int swf506_frame(const swf506_library *library,const swf506_pair *pair,uint32_t lane,uint32_t original_ordinal,unsigned char *rgba,uint32_t capacity);
uint32_t swf506_count(const swf506_library *library);
void swf506_close(swf506_library *library);
#endif
