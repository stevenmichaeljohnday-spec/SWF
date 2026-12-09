#ifndef WG_ENGINE_BRIDGE_H
#define WG_ENGINE_BRIDGE_H
#include "engine.h"
#include "wargames_geometry.h"
typedef struct {
    wg_arena arena;
    wg_actor body[ENG_MAX_OBJS];
    unsigned char bound[ENG_MAX_OBJS];
    unsigned char team[ENG_MAX_OBJS];
    unsigned char crossing_cooldown[ENG_MAX_OBJS];
} wg_engine_bridge;
void wg_bridge_init(wg_engine_bridge *bridge);
int wg_bridge_bind(wg_engine_bridge *bridge, eng_state *st, int slot, int side, int x, int y, int team);
/* Movement is exclusive to WarGames: do not also invoke the stock floor law. */
void wg_bridge_walk(wg_engine_bridge *bridge, eng_state *st, int slot, int joy, int speed_16_16);
int wg_bridge_climb(wg_engine_bridge *bridge, eng_state *st, int slot, int destination);
int wg_bridge_throw(wg_engine_bridge *bridge, eng_state *st, int target_slot, int destination, wg_impact impact);
void wg_bridge_step(wg_engine_bridge *bridge, eng_state *st);
int wg_bridge_is_foe(const wg_engine_bridge *bridge, int first, int second);
/* Team-aware contact and target selection. A transfer is temporarily intangible. */
int wg_bridge_can_contact(const wg_engine_bridge *bridge, const eng_state *st, int first, int second);
int wg_bridge_find_target(const wg_engine_bridge *bridge, const eng_state *st, int slot);
void wg_bridge_retarget(wg_engine_bridge *bridge, eng_state *st);
int wg_bridge_camera_x(const wg_engine_bridge *bridge, const eng_state *st, int focus_slot,
                       int current_x, int view_width, int max_step);
#endif
