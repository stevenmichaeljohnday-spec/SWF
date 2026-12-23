#ifndef SWF_CP443_SOURCE_ANIM_RUNTIME_H
#define SWF_CP443_SOURCE_ANIM_RUNTIME_H
#include <stdint.h>
#include <stddef.h>
/* Recovered 2012 animation identities are NOT native 1991 move identities.
 * The source player selects verified source-only sprite frame ordinals and
 * coordinates. Combat effects/timing require separate measured crosswalks. */
enum { WF_SA_MAX_FRAME=24, WF_SA_MAX_CLIPS=1024, WF_SA_MAX_ACTORS=256,
       WF_SA_MAX_SPRITES=4096, WF_SA_ID_UNRESOLVED=-1 };
enum { WF_SA_OK=0, WF_SA_BAD=-1, WF_SA_MISSING=-2,
       WF_SA_EXTERNAL_OPPONENT=-3, WF_SA_NO_NATIVE_MAPPING=-4,
       WF_SA_PLACEHOLDER=-5 };
typedef struct {
    uint32_t id;
    char name[64];
    uint32_t frame_count;
    int16_t sprite_ids[WF_SA_MAX_FRAME];
    int32_t source_opponent_id;
    float source_x_offset, facing, opposing_facing, hurt_timing;
    uint16_t bottom_layer, upper_layer;
} wf_sa_clip;
typedef struct {
    char key[17]; /* 16 ASCII chars: CP442 source PNG index */
    float source_x, source_y;
    uint16_t width41, height41;
    uint32_t flags; /* Bit zero denotes exact source none_sprite.sst placeholder. */
} wf_sa_sprite;
typedef struct {char name[64];} wf_sa_actor;
typedef struct {
    uint32_t actors, clips, sprites_per_actor;
    wf_sa_clip *clip;
    wf_sa_actor *actor;
    wf_sa_sprite *sprite; /* indexed actor*sprites_per_actor+original sprite ID */
} wf_sa_library;
typedef struct {
    uint32_t actor_index, original_animation_id, sample_ordinal, source_sprite_id;
    char actor_name[64];
    char asset_key[17];
    int32_t scaled_x, scaled_y;
    float original_x, original_y;
    uint16_t width41, height41;
    uint32_t source_flags;
    float source_animation_x_offset, facing, opposing_facing, hurt_timing;
    uint16_t bottom_layer, upper_layer;
} wf_sa_sample;
/* Reads schema-v1 source-only binary; validates each record and all references. */
int wf_sa_load(const char *path, wf_sa_library *out);
void wf_sa_destroy(wf_sa_library *lib);
int wf_sa_actor_index(const wf_sa_library *lib,const char *name);
int wf_sa_sample_at(const wf_sa_library *lib,uint32_t actor,uint32_t animation,
                    uint32_t sample_ordinal,wf_sa_sample *out);
/* Requires an ordinary, in-range original opposing-animation relationship.
 * Weapon/external tokens (1000..1002) are refused as opponent identities. */
int wf_sa_pair_at(const wf_sa_library *lib,uint32_t attacker,uint32_t animation,
                  uint32_t victim,uint32_t sample_ordinal,
                  wf_sa_sample *atk,wf_sa_sample *vic);
/* Explicitly returns no native mapping; this API never guesses one. */
int wf_sa_native_move_id(const wf_sa_library *lib,uint32_t anim_id,uint32_t *out);
uint64_t wf_sa_source_binding_count(const wf_sa_library *lib);
uint64_t wf_sa_drawable_binding_count(const wf_sa_library *lib);
uint64_t wf_sa_drawable_actor_clip_count(const wf_sa_library *lib);
#endif
