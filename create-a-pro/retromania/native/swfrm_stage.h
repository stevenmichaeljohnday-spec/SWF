#ifndef SWFRM_STAGE_HEADER_H
#define SWFRM_STAGE_HEADER_H
#include "swfrm_native.h"
#include "swfrm_geometry.h"
#include <stddef.h>
#include <stdint.h>
#define SWFRM_STAGE_W 320u
#define SWFRM_STAGE_H 240u
#define SWFRM_STAGE_MAX_ACTORS 4u
/* Debug/diagnostic compositor only. Production match dispatcher is NOT connected. */
typedef struct {
  uint16_t actor_id;
  uint32_t sprite_id;
  uint16_t frame_ordinal;
  const char *original_sheet_png;
  swfrm_geometry_profile geometry;
  int16_t foot_x, foot_y;
  int16_t z_order;
  uint8_t geometry_approved;
} swfrm_stage_actor;
typedef struct {
  uint32_t source_opaque_pixels;
  uint32_t transformed_opaque_pixels;
  uint32_t source_border_pixels;
  uint32_t transformed_border_pixels;
  uint32_t composited_pixels;
  uint8_t cropped_by_viewport;
} swfrm_stage_diagnostics;
/* Fail closed: all actors must have source frames AND explicitly approved
   geometry; all frame checks pass before output is modified. Stable sort
   z-order ascending then actor_id. RGBA8 byte layout, full 320x240. */
int swfrm_stage_render_diagnostic(const swfrm_bank *bank,
  const swfrm_stage_actor *actors,size_t actor_count,
  const uint8_t *background_rgba,size_t background_bytes,
  uint8_t *destination_rgba,size_t destination_bytes,
  swfrm_stage_diagnostics *diagnostics);
#endif
