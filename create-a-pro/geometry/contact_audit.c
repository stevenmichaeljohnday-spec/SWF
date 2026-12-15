#include "contact_audit.h"
#include <stdint.h>
#include <limits.h>
#include <stddef.h>

static bool abs_le(int32_t value, int32_t limit) {
    int64_t magnitude = value < 0 ? -(int64_t)value : (int64_t)value;
    return magnitude <= limit;
}

swf_geo_status swf_contact_audit(const swf_contact_sample *sample,
                                swf_contact_result *result) {
    if (!sample || !result) return SWF_GEO_NULL;
    if (sample->tolerance_x_px < 0 || sample->tolerance_y_px < 0 ||
        sample->tolerance_x_px > 320 || sample->tolerance_y_px > 240)
        return SWF_GEO_RANGE;
    swf_contact_result next = {0};
    swf_geo_status status = swf_geo_contact_error(&sample->attacker,
        &sample->victim, &next.error_x_px, &next.error_y_px);
    if (status != SWF_GEO_OK) return status;
    next.within_tolerance = abs_le(next.error_x_px, sample->tolerance_x_px) &&
                            abs_le(next.error_y_px, sample->tolerance_y_px);
    next.frames_measured = sample->attacker_frame_measured &&
                           sample->victim_frame_measured;
    next.ready_for_visual_review = next.within_tolerance && next.frames_measured;
    *result = next;
    return SWF_GEO_OK;
}
