#ifndef SWF_CAP0_H
#define SWF_CAP0_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../import_gate.h"
#include "../generic_moveset.h"
/* CP385: experimental white-label wrestler ABI. Unmerged, not native gameplay. */
#define CAP0_MOVE_SLOTS 64u
#define CAP0_NAME_MAX 48u
#define CAP0_SOURCE_MAX 80u
#define CAP0_GIMMICK_MAX 48u
#define CAP0_ASSET_MAX 96u
#define CAP0_STOCK_ROSTER 12u
#define CAP0_ID_NONE UINT32_MAX
#define CAP0_TEMPLATE_VERSION 1u
typedef enum {
 CAP0_SUCCESS=0, CAP0_ERR_NULL, CAP0_ERR_INVALID, CAP0_ERR_DUPLICATE_ID,
 CAP0_ERR_FULL, CAP0_ERR_NOT_FOUND, CAP0_ERR_BAD_STOCK_ID,
 CAP0_ERR_NOT_READY, CAP0_ERR_TEXT_TOO_LONG
} cap0_result;
typedef enum {
 CAP0_ORIGIN_NEW=1, CAP0_ORIGIN_STOCK=2, CAP0_ORIGIN_DUPLICATED=3
} cap0_origin;
typedef enum {
 CAP0_STYLE_GENERIC=0, CAP0_STYLE_POWERHOUSE, CAP0_STYLE_TECHNICAL,
 CAP0_STYLE_AGILE, CAP0_STYLE_BRAWLER, CAP0_STYLE_GIANT
} cap0_style;
typedef struct {
 uint16_t walk_x_permille, walk_z_permille, run_permille, acceleration_permille;
 uint16_t mass_permille, height_permille, stamina_permille, recovery_permille;
} cap0_physics;
typedef struct {
 uint8_t input_to_move[CAP0_MOVE_SLOTS];
 uint32_t animation_flags;
 uint16_t signature_move, finisher_move, entrance_animation, victory_animation;
 uint16_t ai_aggression_permille, ai_grapple_permille;
 cap0_style style;
} cap0_combat;
typedef struct {
 char sprite_sheet[CAP0_ASSET_MAX];
 char portrait[CAP0_ASSET_MAX];
 char entrance_scene[CAP0_ASSET_MAX];
 uint32_t sprite_frames;
 bool animation_mapped, collision_verified, visually_certified;
} cap0_assets;
typedef struct {
 uint32_t id, parent_id, template_version;
 cap0_origin origin;
 uint16_t original_slot; /* UINT16_MAX except imported stock */
 char name[CAP0_NAME_MAX], gimmick[CAP0_GIMMICK_MAX], donor_source[CAP0_SOURCE_MAX];
 cap0_physics physique;
 cap0_combat combat;
 cap0_assets assets;
} cap0_wrestler;
typedef struct {
 uint16_t original_slot;
 const char *name;
 const uint8_t *original_move_map; /* 64-byte Golden Master map */
 cap0_physics physique;
 cap0_combat combat;
 cap0_assets assets;
} cap0_stock_snapshot;
typedef struct {
 cap0_wrestler *items; /* caller-supplied capacity, no engine slot ceiling */
 size_t count, capacity;
} cap0_registry;
typedef struct { cap0_physics physique; cap0_combat combat; } cap0_template;
extern const cap0_template cap0_master;
cap0_result cap0_registry_init(cap0_registry *, cap0_wrestler *, size_t);
const cap0_wrestler *cap0_find(const cap0_registry *, uint32_t);
cap0_result cap0_spawn(cap0_registry *, uint32_t, const char *, cap0_wrestler **);
cap0_result cap0_import_stock(cap0_registry *, uint16_t, const char *,
                              const uint8_t[CAP0_MOVE_SLOTS], cap0_wrestler **);
cap0_result cap0_import_stock_snapshot(cap0_registry *,
                                       const cap0_stock_snapshot *, cap0_wrestler **);
cap0_result cap0_duplicate_as(cap0_registry *, uint32_t, uint32_t,
                              const char *, cap0_wrestler **);
cap0_result cap0_set_gimmick(cap0_wrestler *, const char *);
cap0_result cap0_set_sprite(cap0_wrestler *, const char *, uint32_t);
cap0_result cap0_validate(const cap0_wrestler *, bool);
#endif
