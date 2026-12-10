#ifndef SWF_WG_CAMERA_H
#define SWF_WG_CAMERA_H
#include <stdint.h>
#define WG_CAMERA_CAP 12
/* Arena world coordinates. Only live entrants not in transit are eligible.
 * State 1 = free, 2 = committed move/animation. Teams affect which
 * collision partners count as engagements, never Golden Master camera. */
typedef struct {
    int32_t x;
    int16_t partner;
    uint8_t ring,team,state;
} wg_camera_actor;
typedef struct {
    int target_x, active, engaged, chosen_ring;
} wg_camera_focus;
/* Returns an in-bounds smooth camera target, with hysteresis across rings.
 * Does not modify actors or the game's original camera controller. */
wg_camera_focus wg_camera_choose(const wg_camera_actor *actors,int count,
     int current_camera_x,int screen_width,int world_width,int max_step);
#endif
