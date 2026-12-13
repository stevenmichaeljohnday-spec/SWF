#include "contact_audit.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
int main(void) {
    swf_contact_sample sample={0};
    swf_contact_result result={0};
    sample.attacker.contact=(swf_geo_point){100,120};
    sample.victim.contact=(swf_geo_point){104,121};
    sample.tolerance_x_px=4;sample.tolerance_y_px=2;
    assert(swf_contact_audit(&sample,&result)==SWF_GEO_OK);
    assert(result.error_x_px==-4 && result.error_y_px==-1);
    assert(result.within_tolerance && !result.frames_measured);
    assert(!result.ready_for_visual_review);
    sample.attacker_frame_measured=true;sample.victim_frame_measured=true;
    sample.attacker_frame_id=10;sample.victim_frame_id=20;
    assert(swf_contact_audit(&sample,&result)==SWF_GEO_OK);
    assert(result.ready_for_visual_review);
    sample.victim.contact.x=105;
    assert(swf_contact_audit(&sample,&result)==SWF_GEO_OK);
    assert(!result.within_tolerance && !result.ready_for_visual_review);
    sample.victim.contact.x=INT32_MIN;
    sample.attacker.contact.x=INT32_MAX;
    result.error_x_px=1234;
    assert(swf_contact_audit(&sample,&result)==SWF_GEO_OVERFLOW);
    assert(result.error_x_px==1234); /* errors never partially overwrite results */
    sample.victim.contact.x=104;sample.attacker.contact.x=100;
    sample.tolerance_x_px=-1;
    assert(swf_contact_audit(&sample,&result)==SWF_GEO_RANGE);
    sample.tolerance_x_px=4;
    assert(swf_contact_audit(NULL,&result)==SWF_GEO_NULL);
    assert(swf_contact_audit(&sample,NULL)==SWF_GEO_NULL);
    puts("CP393 contact audit gate: PASS");
    return 0;
}
