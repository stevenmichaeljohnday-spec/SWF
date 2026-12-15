#ifndef SWF505_BANK_H
#define SWF505_BANK_H
#include <stdint.h>
/* RetroMania donor artwork bank only. Identifiers are source-name hints, not validated gameplay roles. */
typedef struct swf505_bank swf505_bank;
/* Load lossless bank and validate all metadata/offsets. Returns NULL on error. */
swf505_bank *swf505_asset_open(const char *path);
/* Query an original source-named clip by candidate index + role: 0='In', 1=counterpart. */
int swf505_asset_query(const swf505_bank *b,uint32_t candidate,uint32_t role,uint32_t *sprite_id,uint32_t *frame_count);
/* Retrieve exactly one 140x140 RGBA8888 original-pixel canvas to caller-owned 78400-byte buffer. */
int swf505_asset_frame(const swf505_bank *b,uint32_t candidate,uint32_t role,uint32_t ordinal,unsigned char *rgba,uint32_t rgba_capacity);
/* Close and free all allocations. */
void swf505_asset_close(swf505_bank *b);
#endif
