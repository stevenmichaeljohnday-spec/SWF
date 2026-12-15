#ifndef SWFRM_PAIR_DIAGNOSTIC_H
#define SWFRM_PAIR_DIAGNOSTIC_H
#include "swfrm_pair.h"
#include "swfrm_silhouette.h"
#include "swfrm_stage.h"
#include <stddef.h>
#include <stdint.h>
/* Audited source-ordinal pairing, with independent presentation coordinates.
 * This is not a timed gameplay route and cannot be used to certify an impact. */
typedef struct {
    uint16_t ordinal;
    uint8_t source_ordinal_verified;
    uint8_t gameplay_authorized;  /* ALWAYS zero for this diagnostic API. */
    uint8_t spatial_overlap_is_hit; /* ALWAYS zero, overlap is NOT a hitbox. */
    swfrm_silhouette_measure silhouette;
    swfrm_stage_diagnostics stage[2];
} swfrm_pair_diagnostic;
/* Fail closed and transactional: on any error, leave out_rgba and out_diag
 * unchanged. Coordinates/poses must match registered source performer IDs.
 * Caller owns RGBA of 320x240x4 bytes and two actor source paths. */
int swfrm_pair_diagnostic_frame(const swfrm_bank *bank,
    const swfrm_pair *candidate,
    uint16_t ordinal,
    const swfrm_stage_actor actors[2],
    const uint8_t *background_rgba,size_t background_bytes,
    uint8_t *out_rgba,size_t out_size,
    swfrm_pair_diagnostic *out_diag);
#endif
