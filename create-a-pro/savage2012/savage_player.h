#ifndef SWF_CP402_SAVAGE_PLAYER_H
#define SWF_CP402_SAVAGE_PLAYER_H
#include "savage_anim.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
/* A staging-only animation/asset adapter. Runtime generations prevent stale
 * wrestler configurations from inheriting unrelated animation assets.
 * Timing, contact and release certification are deliberately absent. */
typedef enum {
    SAVAGE_PLAYER_OK=0, SAVAGE_PLAYER_NULL, SAVAGE_PLAYER_INVALID,
    SAVAGE_PLAYER_STALE, SAVAGE_PLAYER_UNKNOWN_TRACK, SAVAGE_PLAYER_NOT_BOUND
} savage_player_status;
typedef struct {
    uint64_t performer_id;
    uint32_t config_id;
    uint32_t generation;
    uint32_t animation_id;
    size_t frame;
    bool bound;
    bool track_selected;
    bool loop;
} savage_player;
typedef struct {
    const char *asset_filename; /* resolved against private original donor */
    uint32_t animation_id;
    size_t frame;
    uint16_t source_width, source_height;
    uint16_t draw_width, draw_height;
    int32_t left_px, top_px;
} savage_draw_command;
savage_player_status savage_player_bind(savage_player *player,
    uint64_t performer_id, uint32_t config_id, uint32_t generation);
savage_player_status savage_player_reset(savage_player *player);
savage_player_status savage_player_set_track(savage_player *player,
    uint64_t performer_id, uint32_t config_id, uint32_t generation,
    uint32_t animation_id, bool loop);
/* Explicit one-frame event supplied by the engine ONLY when verified timing
 * becomes available. This is NOT an engine-tick callback. */
savage_player_status savage_player_advance(savage_player *player,
    uint64_t performer_id, uint32_t config_id, uint32_t generation);
/* Preview only: caller supplies a floor-centre point, NOT a measured hitbox. */
savage_player_status savage_player_preview_draw(const savage_player *player,
    uint64_t performer_id, uint32_t config_id, uint32_t generation,
    int32_t floor_centre_x_px, int32_t floor_y_px, savage_draw_command *command);
/* No release-certificate function or production renderer attach path. */
#endif
