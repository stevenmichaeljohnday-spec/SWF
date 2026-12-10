#ifndef SWF_WG_IDENTITY_H
#define SWF_WG_IDENTITY_H
#include <stdint.h>
/* Optional custom name overrides default team identity; unmatched identities
 * deliberately use the reusable native WarGames font. */
const char *wg_identity_name(int team);
const char *wg_identity_logo(int team);
/* RGBA alpha compositor; returns 1 only when actual asset was loaded. */
int wg_identity_draw_logo(uint32_t *pixels,int pitch,int w,int h,int team,int center_x,int y,int max_width,int max_height);
#endif
