#ifndef SWF511_REGISTRY_H
#define SWF511_REGISTRY_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#define SWF511_ACTOR_MAX 48u
#define SWF511_STEM_MAX 64u
#define SWF511_PATH_MAX 256u
#define SWF511_LINE_MAX 1024u
#define SWF511_MAX_NATIVE_SLOTS 4u
#define SWF511_MANIFEST_VERSION 1u
/* Opt-in reference sidecar: never mutates eng_state, registers roster slots,
 * or certifies source-name-derived move roles. */
typedef enum {SWF511_RATE_PER_SECOND=0, SWF511_RATE_PER_SOURCE_STEP=1} swf511_rate_unit;
typedef struct {
    uint32_t candidate_index, original_sprite_id, frame_count;
    uint8_t lane, rate_unit;
    double source_authored_rate;
    char actor[SWF511_ACTOR_MAX], stem[SWF511_STEM_MAX];
    char original[SWF511_PATH_MAX], approved[SWF511_PATH_MAX];
} swf511_reference;
typedef struct {swf511_reference *records; size_t count;} swf511_registry;
typedef struct {
    uint8_t attacker_role_authenticated, receiver_role_authenticated;
    uint8_t contact_release_authenticated, effective_timing_authenticated;
    uint8_t relative_positions_authenticated, engine_scene_authenticated;
} swf511_independent_proof;
typedef struct {
    const char *actor, *stem;
    uint8_t attacker_lane, receiver_lane;
    uint8_t attacker_native_slot, receiver_native_slot;
    uint8_t explicit_opt_in, royal_rumble_scene;
    const swf511_independent_proof *proof;
} swf511_pair_request;
typedef struct {
    const swf511_reference *attacker, *receiver;
    uint8_t attacker_native_slot, receiver_native_slot;
} swf511_pair_route;
typedef enum {
    SWF511_OK=0, SWF511_INVALID=-1, SWF511_BAD_MANIFEST=-2,
    SWF511_DUPLICATE=-3, SWF511_NOT_FOUND=-4,
    SWF511_UNVERIFIED=-5, SWF511_PROTECTED_SCENE=-6
} swf511_status;
int swf511_registry_load(FILE *input, swf511_registry *out);
void swf511_registry_free(swf511_registry *registry);
const swf511_reference *swf511_find(const swf511_registry *registry,
                                    const char *actor,const char *stem,uint8_t lane);
/* Never changes engine state; independent proofs are external to this library.
 * Source default rates do NOT establish effective runtime timing. */
int swf511_prepare_pair(const swf511_registry *registry,
                        const swf511_pair_request *request,swf511_pair_route *out);
#endif
