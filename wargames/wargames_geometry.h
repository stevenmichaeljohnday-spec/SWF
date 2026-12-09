#ifndef SWF_WARGAMES_GEOMETRY_H
#define SWF_WARGAMES_GEOMETRY_H
#include <stdint.h>
typedef enum { WG_LEFT=0, WG_RIGHT=1 } wg_ring;
typedef enum { WG_IDLE=0, WG_CLIMB=1, WG_AIRBORNE=2 } wg_transition;
typedef enum { WG_CLOTHESLINE=1, WG_SLAM=2, WG_BACKDROP=3 } wg_impact;
typedef struct {
 int32_t x,y,vx,vy,start_x,end_x;
 uint8_t ring,transit,ticks,duration,crossing_to,impact_kind;
} wg_actor;
typedef struct {
 int world_w,world_h,mat_top,mat_bottom,inner_left,inner_right,outer_left,outer_right;
 int transition_top,transition_bottom,climb_frames,airborne_frames;
} wg_arena;
enum { WG_OK=1,WG_BLOCKED=0 };
void wg_init_arena(wg_arena*);
void wg_place(wg_actor*,int ring,int x,int y);
int wg_try_climb(wg_actor*,const wg_arena*,int toward_ring);
int wg_try_impact(wg_actor*,const wg_arena*,int toward_ring,wg_impact kind);
void wg_tick(wg_actor*,const wg_arena*);
int wg_same_side(const wg_actor*,const wg_actor*);
#endif
