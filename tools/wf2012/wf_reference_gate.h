#ifndef SWF_WF_REFERENCE_GATE_H
#define SWF_WF_REFERENCE_GATE_H
#include "wf_source_unity.h"
#include <stddef.h>
#include <stdint.h>

/* Cross-library knowledge is not a combat move crosswalk. */
typedef enum {
    WF_REF_ARTWORK = 1, WF_REF_PAIR = 2, WF_REF_KICKOUT = 3,
    WF_REF_SUBMISSION = 4, WF_REF_CAGE = 5, WF_REF_REVERSAL = 6
} wf_ref_concept;
enum {
    WF_REF_EVID_NAME = 1u,
    WF_REF_EVID_ART = 2u,
    WF_REF_EVID_BEHAVIOUR = 4u,
    WF_REF_EVID_CROSSWALK = 8u,
    WF_REF_EVID_NATIVE_TEST = 16u,
    WF_REF_EVID_VISUAL_TEST = 32u
};
typedef struct {
    wf_source_id source;
    const char *source_key;   /* Stable source-specific identifier, NOT move ID. */
    wf_ref_concept concept;
    uint8_t evidence;
    uint16_t native_move;    /* 0 = no verified crosswalk yet. */
} wf_reference;
enum {
    WF_REF_OK = 0, WF_REF_BAD = -1,
    WF_REF_MISSING = -2, WF_REF_NOT_CERTIFIED = -3
};
int wf_ref_validate(const wf_reference *rows, size_t count);
int wf_ref_find(const wf_reference *rows, size_t count,
                wf_source_id source, const char *key, wf_ref_concept concept,
                const wf_reference **out);
/* A caller cannot activate a source mechanic until it has independent
 * semantic mapping, real native testing, and native visual evidence. */
int wf_ref_native_ready(const wf_reference *row);
/* Reviewed source-only reference names. None are live native mechanics. */
const wf_reference *wf_ref_library(size_t *count);
#endif
