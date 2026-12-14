#ifndef SWF_CP448_GEOMETRY_H
#define SWF_CP448_GEOMETRY_H
#include <stddef.h>
#include <stdint.h>
/* This opt-in geometry module does not alter native combat or original art.
 * Every pose in a character/era sequence uses the SAME canonical scale.
 * A caller-supplied foot/interaction anchor is respected, never inferred by
 * cropping the pose independently. Width is artistic, not derived from weight.
 */
typedef enum {
 SWF_SRC_WF1991=1991, SWF_SRC_SUPERSTARS1989=1989,
 SWF_SRC_WF2012=2012, SWF_SRC_RETROMANIA=2021, SWF_SRC_NEW=0
} swf_art_source;
typedef enum { SWF_ART_NONE=0, SWF_ART_TREATMENT_D=4, SWF_ART_SAVAGE=12,
 SWF_ART_UNREVIEWED=255 } swf_art_treatment;
typedef struct {
 const char *name;
 int32_t source_year;
 uint16_t billed_inches, billed_lb;
 uint16_t canonical_width,canonical_height;
 uint16_t approved_width,approved_height;
 uint16_t source_percent; /* 2012 initial 41%, other sources 100% */
 swf_art_treatment treatment;
 uint8_t visually_approved;
} swf_geometry_profile;
typedef struct {int32_t x,y;} swf_point;
typedef struct {int32_t left,top; uint32_t width,height; swf_point anchor;} swf_pose;
typedef struct {int32_t left,top; uint32_t width,height; swf_point anchor;} swf_transformed_pose;
/* Nearest-neighbour pixel mapping onto the target image dimensions. Both
 * source and transformed rectangle coordinates may be offscreen; use 64-bit
 * intermediate math and explicit preflight before accessing any pixels. */
int swf_geometry_valid(const swf_geometry_profile *p);
int swf_geometry_pose(const swf_geometry_profile *p,const swf_pose *pose,
                      swf_point destination_anchor,swf_transformed_pose *out);
/* Maps actor-local source coordinates relative to the same anchor/scale.
 * Supports coordinated attacker/victim grip, feet, reaction and hitbox points. */
int swf_geometry_point(const swf_geometry_profile *p,const swf_pose *pose,
                       swf_point source_point,swf_point dest_anchor,
                       swf_point *out);
/* Raster output uses pixels in 0xAARRGGBB order and a caller-owned canvas.
 * Transparent source pixels are skipped. No palette mutation. */
int swf_geometry_draw(const swf_geometry_profile *p,const swf_pose *pose,
  const uint32_t *source,size_t src_stride,swf_point dest_anchor,
  uint32_t *canvas,uint32_t cw,uint32_t ch,size_t dst_stride);
extern const swf_geometry_profile swf_geometry_approved_1991[12];
extern const swf_geometry_profile swf_geometry_approved_1989[2];
#endif
