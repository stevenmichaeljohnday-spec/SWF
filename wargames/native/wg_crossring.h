#ifndef SWF_WG_CROSSRING_H
#define SWF_WG_CROSSRING_H
#include "wargames_geometry.h"
#include <stdint.h>
/* A real move may project across the shared seam only from the inside
 * and facing the adjoining ring. All coordinates are world pixels. */
int wg_crossring_eligible(const wg_arena *g,int ring,int victim_x,int victim_y,
                          uint16_t attacker_facing,int reach);
/* Reuse the original WrestleFest 0x66/0x67 tag rope-straddle poses for
 * climbing and original 0x13/0x12 fall poses for airborne transfers. */
uint16_t wg_crossring_pose(int kind,unsigned tick,unsigned duration,int destination);
#endif
