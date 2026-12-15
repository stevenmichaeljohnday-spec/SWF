#ifndef SWF_WF1989_ROM_TILES_H
#define SWF_WF1989_ROM_TILES_H
#include <stdint.h>
#include <stddef.h>
/* Recovered official MAME Technos WWF Superstars 16x16/4bpp sprite layout.
   Palette index only; palette selection happens at native runtime from
   colour RAM, so these are not individually approved Treatment D sprites.
   Caller supplies exactly 0x200000 region bytes (six verified chips).
   Do not embed donor ROM data into public C source. */
#define WF1989_SPRITE_REGION_BYTES 0x200000u
#define WF1989_SPRITE_TILE_COUNT 16384u
#define WF1989_SPRITE_TILE_SIDE 16u
#define WF1989_SPRITE_TILE_PIXELS 256u
typedef enum { WF1989_TILE_OK=0,WF1989_TILE_ARGUMENT=-1,WF1989_TILE_RANGE=-2 } wf1989_tile_status;
int wf1989_decode_tile(const uint8_t *rom,size_t region_bytes,uint32_t tile_id,
                       uint8_t pixels[WF1989_SPRITE_TILE_PIXELS]);
/* CRC32 IEEE for validation against supplied source ROM headers. */
uint32_t wf1989_crc32(const uint8_t *data,size_t count);
#endif
