#ifndef SWF_LIVE_H
#define SWF_LIVE_H
#include "lineup.h"
#include "actor.h"

/* Explicitly keyed strike-only extension to the independent registry. */
typedef struct {
    uint64_t person;
    uint32_t configuration;
    unsigned run, recovery_frames;
    unsigned primary, secondary;
} swf_policy;

const char *swf_live_singles(swf_match *match, eng_state *, const swf_registry *,
                             const swf_lineup *, const swf_policy *, size_t);
#endif
