#ifndef SWF_CP393_CONTACT_AUDIT_H
#define SWF_CP393_CONTACT_AUDIT_H
#include "geometry.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    swf_geo_projection attacker;
    swf_geo_projection victim;
    int32_t tolerance_x_px;
    int32_t tolerance_y_px;
    uint32_t attacker_frame_id;
    uint32_t victim_frame_id;
    bool attacker_frame_measured;
    bool victim_frame_measured;
} swf_contact_sample;

typedef struct {
    int32_t error_x_px;
    int32_t error_y_px;
    bool within_tolerance;
    bool frames_measured;
    bool ready_for_visual_review;
} swf_contact_result;

/* Numerical audit only: never certifies gameplay, hitboxes or visual contact. */
swf_geo_status swf_contact_audit(const swf_contact_sample *sample,
                                swf_contact_result *result);
#endif
