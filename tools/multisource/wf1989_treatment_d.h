#ifndef WF1989_TREATMENT_D_H
#define WF1989_TREATMENT_D_H
#include <stddef.h>
#include <stdint.h>
/* Bytes in RGBA byte order: byte[0]=red, byte[3]=alpha. Palette keys pack
 * RGBA into R<<24|G<<16|B<<8|A. Unknown colours REJECT without output. */
typedef struct {uint32_t from,to;} wf1989_color_pair;
typedef struct {uint32_t index,color;} wf1989_pixel_patch;
typedef struct {
 const char *actor;
 uint16_t width,height;
 const wf1989_color_pair *palette;size_t palette_count;
 const wf1989_pixel_patch *base;size_t base_count;
 const wf1989_pixel_patch *refine;size_t refine_count;
 uint64_t known_input_hash,approved_output_hash;
} wf1989_recipe;
typedef enum {WF1989_PALETTE_ONLY=1,WF1989_REFERENCE_EXACT=2} wf1989_mode;
enum {WF1989_OK=0,WF1989_BAD_INPUT=-1,WF1989_UNKNOWN_COLOR=-2,
 WF1989_BAD_REFERENCE=-3};
typedef struct {uint32_t palette_pixels,source_pose_exceptions,refined_pixels;
 uint8_t approval_is_pose_only;} wf1989_conversion_audit;
uint64_t wf1989_hash_rgba(const uint8_t *rgba,size_t bytes);
/* Output scratch copied only if whole conversion succeeds. Caller may use
 * in-place buffers, but no writes occur on rejected input. */
int wf1989_convert(const wf1989_recipe *recipe,const uint8_t *src,
 uint32_t w,uint32_t h,wf1989_mode mode,uint8_t *dst,size_t capacity,
 wf1989_conversion_audit *audit);
const wf1989_recipe *wf1989_treatment_d_recipe(const char *actor);
#endif
