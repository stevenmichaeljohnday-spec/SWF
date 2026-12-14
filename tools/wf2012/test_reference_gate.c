#include "wf_reference_gate.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    size_t count = 0;
    const wf_reference *catalogue = wf_ref_library(&count);
    assert(catalogue && count >= 7);
    assert(wf_ref_validate(catalogue, count) == WF_REF_OK);
    const wf_reference *r = NULL;
    assert(wf_ref_find(catalogue,count,WF_SOURCE_SUPERSTARS_1989,
        "original Hogan 1989 RGBA crop",WF_REF_ARTWORK,&r) == WF_REF_OK);
    assert(r->native_move == 0 && wf_ref_native_ready(r) == WF_REF_NOT_CERTIFIED);
    assert(wf_ref_find(catalogue,count,WF_SOURCE_WF2012,
        "recovered paired backbreaker role poses",WF_REF_PAIR,&r) == WF_REF_OK);
    assert(wf_ref_native_ready(r) == WF_REF_NOT_CERTIFIED);
    assert(wf_ref_find(catalogue,count,WF_SOURCE_RETROMANIA,
        "gml_Script_state_wrestler_kick_out",WF_REF_KICKOUT,&r) == WF_REF_OK);
    assert(wf_ref_native_ready(r) == WF_REF_NOT_CERTIFIED);
    assert(wf_ref_find(catalogue,count,WF_SOURCE_RETROMANIA,
        "gml_Script_state_wrestler_climb_cage",WF_REF_CAGE,&r) == WF_REF_OK);
    assert(wf_ref_find(catalogue,count,WF_SOURCE_RETROMANIA,
        "Sharpshooter",WF_REF_SUBMISSION,&r) == WF_REF_MISSING && r == NULL);
    wf_reference synthetic = {WF_SOURCE_RETROMANIA,"synthetic:test",WF_REF_SUBMISSION,
        WF_REF_EVID_NAME,0};
    assert(wf_ref_validate(&synthetic, 1) == WF_REF_OK);
    assert(wf_ref_native_ready(&synthetic) == WF_REF_NOT_CERTIFIED);
    synthetic.native_move = 88;
    assert(wf_ref_validate(&synthetic,1) == WF_REF_BAD);
    synthetic.evidence |= WF_REF_EVID_CROSSWALK;
    assert(wf_ref_validate(&synthetic,1) == WF_REF_OK);
    assert(wf_ref_native_ready(&synthetic) == WF_REF_NOT_CERTIFIED);
    synthetic.evidence |= WF_REF_EVID_BEHAVIOUR | WF_REF_EVID_NATIVE_TEST;
    assert(wf_ref_native_ready(&synthetic) == WF_REF_NOT_CERTIFIED);
    synthetic.evidence |= WF_REF_EVID_VISUAL_TEST;
    assert(wf_ref_validate(&synthetic,1) == WF_REF_OK);
    assert(wf_ref_native_ready(&synthetic) == WF_REF_OK);
    wf_reference dupe[2] = {synthetic, synthetic};
    assert(wf_ref_validate(dupe,2) == WF_REF_BAD);
    dupe[1].source = WF_SOURCE_WF2012;
    assert(wf_ref_validate(dupe,2) == WF_REF_OK);
    dupe[1].source = WF_SOURCE_RETROMANIA;
    dupe[1].concept = WF_REF_KICKOUT;
    assert(wf_ref_validate(dupe,2) == WF_REF_OK);
    synthetic.source = 99;
    assert(wf_ref_validate(&synthetic,1) == WF_REF_BAD);
    assert(wf_ref_native_ready(&synthetic) == WF_REF_BAD);
    assert(wf_ref_validate(NULL,0) == WF_REF_BAD);
    assert(wf_ref_find(catalogue,count,WF_SOURCE_WF2012,"missing",WF_REF_PAIR,&r) == WF_REF_MISSING);
    puts("PASS CP440 three-library provenance and native-certification gate");
    return 0;
}
