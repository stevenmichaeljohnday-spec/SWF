#ifndef SWF_CP450_CONTACT_LAB_H
#define SWF_CP450_CONTACT_LAB_H
#include <stdint.h>
#include <stddef.h>
/* Diagnostic silhouette measurement only. Transparency boundaries are NOT
   anatomical hitboxes. No collision, damage, or native combat authorization. */
enum { SWF_CONTACT_OK=0, SWF_CONTACT_INVALID=-1,
       SWF_CONTACT_RANGE=-2, SWF_CONTACT_UNAVAILABLE=-3 };
typedef struct {
 const uint8_t *rgba;   /* straight RGBA; no rescaling or recolouring */
 uint32_t width,height;
 size_t stride_bytes;
 int32_t left,top;      /* source sprite upper-left screen location */
 uint8_t alpha_threshold; /* 1..255 */
} swf_contact_image;
typedef struct {
 uint32_t attacker_opaque,victim_opaque,overlap_opaque;
 uint32_t nearest_manhattan_px; /* 0 means silhouettes overlap, not proven grip */
 int32_t attacker_nearest_x,attacker_nearest_y;
 int32_t victim_nearest_x,victim_nearest_y;
 uint8_t source_only;
} swf_contact_measurement;
typedef struct {int32_t x,y;} swf_contact_point;
typedef struct {
 swf_contact_point attacker_local,victim_local;
 uint8_t reviewed_landmarks; /* curator-provided, never auto-certified */
} swf_contact_landmarks;
typedef struct {
 int32_t victim_dx,victim_dy;
 uint8_t source_only,review_required;
} swf_contact_translation;
/* Two-pass city-block nearest opaque sprite pixel on a bounded world canvas.
   The measurement is deterministic, with no opaque overlap mislabelled as
   contact and without modifying original raster data. */
int swf_contact_measure(const swf_contact_image *attacker,
 const swf_contact_image *victim,swf_contact_measurement *out);
/* Caller must supply physically reviewed landmarks. This merely solves the
   relative translation; it never asserts proper contact or damage. */
int swf_contact_propose_translation(const swf_contact_image *attacker,
 const swf_contact_image *victim,const swf_contact_landmarks *landmarks,
 int32_t max_correction,swf_contact_translation *out);
#endif
