#ifndef SWF_WG_SPATIAL_H
#define SWF_WG_SPATIAL_H
#include <stdint.h>
#define WG_SPACE_CAP 12
/* WarGames-exclusive, deterministic fixed-point world-space displacement.
   mode 0: not in contact layer (entrants/transit); mode 1: free wrestler;
   mode 2: animation-locked anchor (existing tieup, grapple, fall).
   A grappling pair owns its existing composite placement: never displace it.
   Pair eligibility and collision are restricted to the same ring. */
typedef struct {
    int32_t x,y;
    int16_t partner;
    uint8_t ring,mode;
} wg_space_body;
typedef struct {unsigned tested,contacts,moved,locked_conflicts; } wg_space_stats;
/* WarGames-only admission control before original midpoint tie-up snap.
 * Existing linked grapples must bypass this as they are not new pairs. */
int wg_space_pair_clear(const wg_space_body *b,int n,int first,int second);
/* Render paired animation at one common world-depth key; stock mode unchanged. */
int wg_space_group_depth(int own_depth,int mate_depth,int linked);
unsigned wg_space_overlap(const wg_space_body *b,int n);
wg_space_stats wg_space_resolve(wg_space_body *b,int n,
                                 int32_t left[2],int32_t right[2],
                                 int32_t top,int32_t bottom);
/* Independent, ring-bound team AI selection with a crowding penalty.
   Existing genuine grapple partners are excluded as active targets where
   possible; each opponent is given a finite congestion cost. */
int wg_space_pick_target(const wg_space_body *b,const uint8_t *team,
                         int count,int self,const uint8_t *selected,
                         const uint8_t *occupied);
#endif
