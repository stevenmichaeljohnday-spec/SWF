#ifndef SWF_CP474_VERIFIED_PAIR_H
#define SWF_CP474_VERIFIED_PAIR_H
#include "wf_source_anim_runtime.h"
#include <stddef.h>
#include <stdint.h>

/* Pinned against an external, independently reviewed ledger: SHA matches the
 * provided pin, not proof that the original artist approved the bytes. */
typedef struct {
    char asset_key[17];
    unsigned char sha256[32];
    uint16_t expected_width, expected_height;
} swf474_asset_pin;
typedef struct {
    uint32_t attacker_index, victim_index, animation_id;
    uint32_t linked_victim_animation, source_ordinals;
    uint32_t asset_samples_tested, distinct_assets_verified;
    uint8_t all_source_files_match_pins;
    uint8_t native_crosswalk_verified, source_cadence_measured;
    uint8_t contact_landmarks_reviewed, gameplay_certified;
} swf474_pair_evidence;
enum { SWF474_OK=0, SWF474_INVALID=-1, SWF474_BAD_PAIR=-2,
       SWF474_UNPINNED=-3, SWF474_FILE_MISSING=-4,
       SWF474_HASH_MISMATCH=-5, SWF474_DIMENSION_MISMATCH=-6,
       SWF474_PNG_INVALID=-7, SWF474_MEMORY=-8 };

/* Does not modify the library or the output on failure. Checks genuine
 * per-ordinal paired references AND all actual PNG bytes. A game frame is not
 * accepted as source-cadence or native impact evidence. */
int swf474_verify_paired_source(const wf_sa_library *library,
    uint32_t attacker, uint32_t victim, uint32_t original_animation,
    const char *frame_root, const swf474_asset_pin *pins, size_t pin_count,
    swf474_pair_evidence *out);

/* The caller MUST independently review the expected digest. Calculating a
 * digest here never authenticates its origin or licensing. 32 MiB cap. */
int swf474_sha256_file(const char *path, unsigned char digest[32]);
#endif
