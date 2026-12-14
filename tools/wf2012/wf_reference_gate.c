#include "wf_reference_gate.h"
#include <string.h>

static const wf_reference reference_library[] = {
    {WF_SOURCE_SUPERSTARS_1989, "original Hogan 1989 RGBA crop", WF_REF_ARTWORK,
     WF_REF_EVID_ART | WF_REF_EVID_VISUAL_TEST, 0},
    {WF_SOURCE_SUPERSTARS_1989, "original Andre 1989 RGBA crop", WF_REF_ARTWORK,
     WF_REF_EVID_ART | WF_REF_EVID_VISUAL_TEST, 0},
    {WF_SOURCE_WF2012, "recovered paired backbreaker role poses", WF_REF_PAIR,
     WF_REF_EVID_ART, 0},
    {WF_SOURCE_RETROMANIA, "gml_Script_state_wrestler_kick_out", WF_REF_KICKOUT,
     WF_REF_EVID_NAME, 0},
    {WF_SOURCE_RETROMANIA, "gml_Script_state_wrestler_grapple_cobra_clutch",
     WF_REF_SUBMISSION, WF_REF_EVID_NAME, 0},
    {WF_SOURCE_RETROMANIA, "gml_Script_state_wrestler_climb_cage", WF_REF_CAGE,
     WF_REF_EVID_NAME, 0},
    {WF_SOURCE_RETROMANIA, "gml_Script_state_wrestler_performing_reversal_irish_whip",
     WF_REF_REVERSAL, WF_REF_EVID_NAME, 0}
};

static int good_source(wf_source_id src) {
    return src >= WF_SOURCE_ORIGINAL_1991 && src <= WF_SOURCE_RETROMANIA;
}
static int good_concept(wf_ref_concept concept) {
    return concept >= WF_REF_ARTWORK && concept <= WF_REF_REVERSAL;
}

int wf_ref_validate(const wf_reference *rows, size_t n) {
    if (!rows || !n) return WF_REF_BAD;
    for (size_t i = 0; i < n; ++i) {
        const wf_reference *r = &rows[i];
        if (!good_source(r->source) || !good_concept(r->concept) ||
            !r->source_key || !r->source_key[0] ||
            !(r->evidence & (WF_REF_EVID_NAME | WF_REF_EVID_ART)) ||
            (r->evidence & ~(WF_REF_EVID_NAME | WF_REF_EVID_ART |
                             WF_REF_EVID_BEHAVIOUR | WF_REF_EVID_CROSSWALK |
                             WF_REF_EVID_NATIVE_TEST | WF_REF_EVID_VISUAL_TEST)) ||
            (!!r->native_move != !!(r->evidence & WF_REF_EVID_CROSSWALK)))
            return WF_REF_BAD;
        for (size_t j = 0; j < i; ++j)
            if (rows[j].source == r->source && rows[j].concept == r->concept &&
                !strcmp(rows[j].source_key, r->source_key)) return WF_REF_BAD;
    }
    return WF_REF_OK;
}

int wf_ref_find(const wf_reference *rows, size_t n,
                wf_source_id source, const char *key, wf_ref_concept concept,
                const wf_reference **out) {
    if (!rows || !n || !key || !out || !good_source(source) ||
        !good_concept(concept)) return WF_REF_BAD;
    *out = 0;
    for (size_t i = 0; i < n; ++i)
        if (rows[i].source == source && rows[i].concept == concept &&
            rows[i].source_key && !strcmp(rows[i].source_key, key)) {
            *out = &rows[i];
            return WF_REF_OK;
        }
    return WF_REF_MISSING;
}

int wf_ref_native_ready(const wf_reference *row) {
    if (!row || !row->source_key || !row->source_key[0] ||
        !good_source(row->source) || !good_concept(row->concept) ||
        !(row->evidence & (WF_REF_EVID_NAME | WF_REF_EVID_ART)))
        return WF_REF_BAD;
    const unsigned required = WF_REF_EVID_BEHAVIOUR | WF_REF_EVID_CROSSWALK |
                              WF_REF_EVID_NATIVE_TEST | WF_REF_EVID_VISUAL_TEST;
    return row->native_move && (row->evidence & required) == required ?
           WF_REF_OK : WF_REF_NOT_CERTIFIED;
}

const wf_reference *wf_ref_library(size_t *count) {
    if (!count) return 0;
    *count = sizeof(reference_library) / sizeof(reference_library[0]);
    return reference_library;
}
