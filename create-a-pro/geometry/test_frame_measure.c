#include "frame_measure.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    uint8_t a[24] = {0}, b[24] = {0};
    swf_frame_mask fa = {a,sizeof a,6,4,6,17,true};
    swf_frame_mask fb = {b,sizeof b,6,4,6,19,true};
    swf_frame_bounds ab = {0}, prior = {99,99,99,99,99};
    assert(swf_measure_frame(&fa,&ab) == SWF_GEO_INVALID);
    a[1*6+1] = a[1*6+2] = a[2*6+2] = 255;
    b[1*6+3] = b[2*6+3] = 255;
    assert(swf_measure_frame(&fa,&ab) == SWF_GEO_OK);
    assert(ab.x0==1 && ab.y0==1 && ab.x1==3 && ab.y1==3 && ab.occupied_pixels==3);
    swf_geo_point p = {0};
    assert(swf_frame_edge(&fa,1,true,&p)==SWF_GEO_OK && p.x==2 && p.y==1);
    assert(swf_frame_edge(&fa,1,false,&p)==SWF_GEO_OK && p.x==1);
    assert(swf_frame_edge(&fa,3,false,&p)==SWF_GEO_INVALID);
    swf_contact_result r = {0}, unchanged = {55,66,true,true,true};
    assert(swf_contact_from_frame_masks(&fa,&fb,1,1,0,&r)==SWF_GEO_OK);
    assert(r.error_x_px==-1 && r.error_y_px==0 && r.within_tolerance && r.frames_measured && r.ready_for_visual_review);
    assert(swf_contact_from_frame_masks(&fa,&fb,1,0,0,&r)==SWF_GEO_OK && !r.within_tolerance);
    fa.source_verified=false;r=unchanged;
    assert(swf_contact_from_frame_masks(&fa,&fb,1,1,0,&r)==SWF_GEO_INVALID && r.error_x_px==55);
    fa.source_verified=true;
    fa.image_bytes=1;r=unchanged;
    assert(swf_contact_from_frame_masks(&fa,&fb,1,1,0,&r)==SWF_GEO_RANGE && r.error_x_px==55);
    fa.image_bytes=sizeof a;
    assert(swf_contact_from_frame_masks(&fa,&fb,3,1,0,&r)==SWF_GEO_INVALID);
    assert(swf_contact_from_frame_masks(&fa,&fb,4,1,0,&r)==SWF_GEO_RANGE);
    assert(swf_contact_from_frame_masks(&fa,&fb,1,-1,0,&r)==SWF_GEO_RANGE);
    fa.stride=0;
    assert(swf_measure_frame(&fa,&prior)==SWF_GEO_RANGE && prior.x0==99);
    puts("CP394 mask geometry and CP393 bridge: PASS");
    return 0;
}
