#ifndef SWF_WG_SPREAD_H
#define SWF_WG_SPREAD_H
#include "wg_spatial.h"
#include <stdint.h>
typedef struct {uint64_t initial,final;unsigned moves,trials;} wg_spread_stats;
/* Pure congestion metric: free-body overlaps + locked grapple footprints. */
uint64_t wg_spread_congestion(const wg_space_body *body,int count);
/* Strictly opt-in temporal correction; skipped frames never shift walkers. */
int wg_spread_due(int64_t frame,int period);
/* Opt-in strict-improvement bounded-motion solver. Never moves locked pairs. */
wg_spread_stats wg_spread_resolve(wg_space_body *body,int count,
    const int32_t left[2],const int32_t right[2],int32_t top,int32_t bottom);
#endif
