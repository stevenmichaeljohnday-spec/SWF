#ifndef SWF_CP400_SAVAGE_ANIM_H
#define SWF_CP400_SAVAGE_ANIM_H
#include <stddef.h>
#include <stdint.h>
/* Source metadata only; donor pixels are never stored in this repository. */
typedef struct {
  uint32_t animation_id;
  uint16_t frame_index;
  const char *source_filename;
  uint16_t source_width, source_height;
  uint16_t display_width, display_height;
} swf_savage_frame;
/* These references have NO verified tick duration, collision or gameplay certification. */
const swf_savage_frame *swf_savage_frame_at(uint32_t animation_id, size_t index);
size_t swf_savage_frame_count(uint32_t animation_id);
size_t swf_savage_catalog_count(void);
size_t swf_savage_next_frame(uint32_t animation_id, size_t current, int loop);
#endif
