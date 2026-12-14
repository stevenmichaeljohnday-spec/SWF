#ifndef SWF_CP468_UNIVERSAL_GEOMETRY_H
#define SWF_CP468_UNIVERSAL_GEOMETRY_H
#include <stddef.h>
#include <stdint.h>
#include "cp448_geometry.h"
/* The 41% WrestleFest 2012 source-art conversion is performed upstream.
 * This stage is uniformly applied afterwards to every pose of the actor.
 * A source measuring 99 px at 41% must NOT be scaled by 41% twice. */
#define SWF468_SOURCE_SCALE 41u
#define SWF468_REFERENCE_COUNT 13u
#define SWF468_HOGAN_BILLED_IN 79u
#define SWF468_ANDRE_BILLED_IN 88u
#define SWF468_HOGAN_APPROVED_PX 106u
#define SWF468_ANDRE_APPROVED_PX 118u

typedef enum {
 SWF468_OK=0, SWF468_INVALID=-1, SWF468_UNVERIFIED=-2,
 SWF468_RANGE=-3, SWF468_MISMATCH=-4
} swf468_status;
typedef enum {
 SWF468_PROVISIONAL_STATURE=1,
 SWF468_APPROVED_REFERENCE_STATURE=2
} swf468_stature_status;
typedef struct {
 char canonical_key[48];
 uint16_t billed_inches;
 uint16_t base_standing_width_41, base_standing_height_41;
 /* Both must be sourced from an identified 2012 source pose; no guessed
  * bbox inferred from a different wrestler or an action/squash frame. */
 uint8_t source_sha256_verified, reference_pose_measured;
} swf468_request;
typedef struct {
 char canonical_key[48];
 uint16_t billed_inches, source_scale_percent;
 uint16_t standing_width_41, standing_height_41;
 uint16_t target_standing_height;
 uint16_t approved_reference_width; /* 0 if none; width is NOT stretched to it. */
 uint8_t geometry_reviewed; /* never gameplay authority */
 swf468_stature_status stature_status;
 uint8_t native_combat_authorized, source_timing_certified;
} swf468_profile;
typedef struct {int32_t x,y;} swf468_point;
typedef struct {int32_t left,top;uint32_t width,height;} swf468_rect;
/* 1991 approved height & width from CP447/CP448; exact keys, no fuzzy names. */
int swf468_find_reference(const char *key,uint16_t *height,uint16_t *width,
 uint16_t *billed_inches);
/* Hogan 79in/106px and Andre 88in/118px anchor a reproducible
 * PROVISIONAL stature for characters with no individually approved geometry.
 * Integer rational calculation, no arbitrary artist-wide 41% final size. */
int swf468_preview_height(uint16_t billed_inches,uint16_t *out);
int swf468_calibrate(const swf468_request *request,swf468_profile *out);
/* Uniform transform for ALL 2012 poses, including locomotion & paired
 * opponent landmarks. Every pose uses original standing 41%-height as denom. */
int swf468_map_rect(const swf468_profile *profile,const swf468_rect *source,
 swf468_point source_foot,swf468_point destination_foot,swf468_rect *out);
int swf468_map_point(const swf468_profile *profile,swf468_point source,
 swf468_point source_foot,swf468_point destination_foot,swf468_point *out);
/* Nearest-neighbour source-pixel reprojection for offline sprite staging.
 * Each pixel is a source-original 0xAARRGGBB value: no remastering,
 * colours, alpha or artwork are synthesized. No combat renderer attachment.
 * On rejection destination pixels and output sizes are unchanged. */
int swf468_resize_argb_preview(const swf468_profile *profile,
 const uint32_t *source,uint32_t src_width,uint32_t src_height,
 uint32_t *destination,size_t destination_pixels,
 uint32_t *result_width,uint32_t *result_height);
#endif
