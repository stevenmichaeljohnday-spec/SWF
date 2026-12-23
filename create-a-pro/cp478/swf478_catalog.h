#ifndef SWF478_CATALOG_H
#define SWF478_CATALOG_H
#include <stddef.h>
#include <stdint.h>
#include "swf476_geometry.h"
#include "swf477_yytex.h"
#include "cp448_move_events.h"
typedef enum {
 SWF478_SOURCE_WRESTLEFEST=1,SWF478_SOURCE_SUPERSTARS=2,
 SWF478_SOURCE_PREMIUM2012=3,SWF478_SOURCE_RETROMANIA=4
} swf478_source;
typedef struct {
 uint32_t ordinal,atlas_x,atlas_y,duration_ticks;
 swf476_frame source_geometry;
 uint8_t measured_crop,measured_landmarks,measured_duration;
} swf478_frame_record;
typedef struct {
 swf478_source source;
 uint32_t actor_id,animation_id,native_event_id,frame_count;
 const swf478_frame_record *frames;
 uint8_t verified_provenance,verified_crosswalk;
} swf478_clip;
typedef struct {
 uint32_t atlas_width,atlas_height;
 uint64_t rgba_fnv64;
} swf478_atlas_pin;
typedef struct {
 uint32_t frame_index,local_tick,total_ticks;
 swf476_frame target_geometry;
 swf477_image source_pixels;
} swf478_sample;
enum {SWF478_OK=0,SWF478_INVALID=-1,SWF478_UNVERIFIED=-2,
 SWF478_PIN_MISMATCH=-3,SWF478_OUTSIDE_CLIP=-4};
int swf478_validate_clip(const swf478_clip *clip,const swf478_atlas_pin *pin,
 const swf477_image *atlas,const swf476_profile *profile,
 int require_verified,uint32_t *total_ticks);
int swf478_sample_clip(const swf478_clip *clip,const swf478_atlas_pin *pin,
 const swf477_image *atlas,const swf476_profile *profile,
 uint32_t tick,int require_verified,swf478_sample *out);
int swf478_validate_move_bridge(const swf478_clip *clip,const swf_move_event *move,
 uint32_t total_ticks,int require_verified);
void swf478_release_sample(swf478_sample *sample);
#endif
