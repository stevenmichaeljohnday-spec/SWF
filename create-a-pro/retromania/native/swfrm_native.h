#ifndef SWFRM_NATIVE_H
#define SWFRM_NATIVE_H
#include <stddef.h>
#include <stdint.h>
typedef struct {
    uint16_t actor_id;
    uint32_t sprite_id;
    uint16_t ordinal, sheet_page, sheet_x, sheet_y, crop_w, crop_h;
    int16_t offset_x, offset_y;
    uint16_t canvas_w, canvas_h;
} swfrm_frame;
typedef struct {
    swfrm_frame *frames;
    uint32_t count, actors;
} swfrm_bank;
/* Load an immutable verified source frame index. Binary search by actor, sprite and ordinal. */
int swfrm_open(swfrm_bank *bank, const char *index_path);
void swfrm_close(swfrm_bank *bank);
const swfrm_frame *swfrm_find(const swfrm_bank *bank,uint16_t actor,uint32_t sprite,uint16_t ordinal);
/* Decode genuine source PNG crop and reconstruct original canvas pixels, caller frees *out_rgba. */
int swfrm_compose_png(const char *sheet_png,const swfrm_frame *f,unsigned char **out_rgba,size_t *length);
#endif
