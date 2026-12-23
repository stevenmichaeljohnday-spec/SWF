#ifndef WF1989_SPRITE_ASSEMBLY_H
#define WF1989_SPRITE_ASSEMBLY_H
#include <stdint.h>
#include <stddef.h>
#define WF1989_SPR_RAM_BYTES 1024u
#define WF1989_SPR_RECORD_BYTES 10u
#define WF1989_SPR_RECORD_COUNT 102u
#define WF1989_SPR_TILE_COUNT 16384u
#define WF1989_SPR_MAX_PARTS (WF1989_SPR_RECORD_COUNT*2u)
#define WF1989_SPR_TRANSPARENT UINT16_MAX
/* Exactly the MAME Technos Superstars sprite RAM layout, not a source game
 * animation manifest. No actor ID, hitbox or timing inferred from memory. */
typedef struct {
 uint16_t tile;     /* one of 16,384 16x16 raw sprite IDs */
 int32_t x,y;       /* final output coordinate after screen flip */
 uint8_t palette_bank,flipx,flipy;
 uint16_t record_index;
} wf1989_sprite_part;
typedef struct {
 wf1989_sprite_part parts[WF1989_SPR_MAX_PARTS];
 uint32_t count,enabled_records,disabled_records;
 uint8_t source_ram_verified; /* 1 iff provided by caller from trace; not gameplay certification */
} wf1989_sprite_frame;
enum {WF1989_ASSEMBLY_OK=0,WF1989_ASSEMBLY_ARGUMENT=-1,WF1989_ASSEMBLY_RANGE=-2};
/* RAM is raw 68000 big-endian bytes, not host-endian u16s.
 * The final 4 bytes are padding; 102 records are scanned in hardware order. */
int wf1989_assemble_sprite_ram(const uint8_t *bytes,size_t size,int screen_flipped,
 wf1989_sprite_frame *out);
/* Result is a MAME palette index, 128..383, or transparent=UINT16_MAX.
 * Never assign a physical identity, palette RGB or key frame from this. */
int wf1989_render_sprite_indices(const uint8_t *rom,size_t rom_len,
 const wf1989_sprite_frame *frame,uint32_t canvas_w,uint32_t canvas_h,
 uint16_t *out,size_t out_elements);
/* Optional original palette RAM dump (0x140000..0x1402ff), 384 big-endian
 * xBGR444 entries. Renderer does NOT assume this palette is archived in ROM.
 * Missing palette => do not call this; index-only diagnostic remains honest. */
#define WF1989_PALETTE_RAM_BYTES 0x300u
int wf1989_indices_to_rgba(const uint16_t *indices,uint32_t w,uint32_t h,
 const uint8_t *palette_ram,size_t palette_len,uint8_t *rgba,size_t rgba_len);
#endif
