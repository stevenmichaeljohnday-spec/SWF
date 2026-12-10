#ifndef SWF_WG_LINK_GUARD_H
#define SWF_WG_LINK_GUARD_H
#include <stdint.h>
/* Pure deterministic WarGames invalid-grapple detector. Does not move, damage,
 * or complete a match. The caller must explicitly opt in to repairs. */
typedef struct {
    int16_t partner;
    int32_t x,y;
    uint8_t active,held,ring;
} wg_link_body;
typedef struct {int16_t pair;uint16_t frames;} wg_link_observation;
/* Returns lower-index slot of a mutually linked, persistently impossible
 * pair. Caller supplies exact array length and owns all state edits. */
int wg_link_guard_probe(const wg_link_body *b,int n,
                         wg_link_observation *history,
                         unsigned threshold_frames,
                         unsigned max_dx,unsigned max_dy);
#endif
