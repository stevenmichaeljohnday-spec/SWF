#include "frame_measure.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>

static swf_geo_status validate(const swf_frame_mask *f) {
    if (!f || !f->pixels) return SWF_GEO_NULL;
    if (!f->width || !f->height || f->width > 320 || f->height > 240 ||
        f->stride < f->width || f->stride > 320) return SWF_GEO_RANGE;
    if (f->image_bytes < (size_t)(f->height - 1u) * f->stride + f->width)
        return SWF_GEO_RANGE;
    return SWF_GEO_OK;
}
swf_geo_status swf_measure_frame(const swf_frame_mask *f, swf_frame_bounds *out) {
    if (!out) return SWF_GEO_NULL;
    swf_geo_status status = validate(f);
    if (status != SWF_GEO_OK) return status;
    swf_frame_bounds found = {f->width, f->height, 0, 0, 0};
    for (uint16_t y = 0; y < f->height; ++y) {
        for (uint16_t x = 0; x < f->width; ++x) {
            if (f->pixels[(size_t)y * f->stride + x] == 0) continue;
            if (x < found.x0) found.x0 = x;
            if (y < found.y0) found.y0 = y;
            if (x + 1u > found.x1) found.x1 = (uint16_t)(x + 1u);
            if (y + 1u > found.y1) found.y1 = (uint16_t)(y + 1u);
            ++found.occupied_pixels;
        }
    }
    if (!found.occupied_pixels) return SWF_GEO_INVALID;
    *out = found;
    return SWF_GEO_OK;
}
swf_geo_status swf_frame_edge(const swf_frame_mask *f, uint16_t row,
                              bool rightmost, swf_geo_point *out) {
    if (!out) return SWF_GEO_NULL;
    swf_geo_status status = validate(f);
    if (status != SWF_GEO_OK) return status;
    if (row >= f->height) return SWF_GEO_RANGE;
    int32_t selected = -1;
    for (uint16_t x = 0; x < f->width; x++) {
        if (!f->pixels[(size_t)row * f->stride + x]) continue;
        if (selected < 0 || rightmost) selected = x;
    }
    if (selected < 0) return SWF_GEO_INVALID;
    swf_geo_point point = {selected, row};
    *out = point;
    return SWF_GEO_OK;
}
swf_geo_status swf_contact_from_frame_masks(const swf_frame_mask *attacker,
    const swf_frame_mask *victim, uint16_t scanline, int32_t tolerance_x,
    int32_t tolerance_y, swf_contact_result *result) {
    if (!result) return SWF_GEO_NULL;
    swf_geo_status status = validate(attacker);
    if (status != SWF_GEO_OK) return status;
    status = validate(victim);
    if (status != SWF_GEO_OK) return status;
    if (attacker->width != victim->width || attacker->height != victim->height ||
        scanline >= attacker->height) return SWF_GEO_RANGE;
    if (!attacker->source_verified || !victim->source_verified) return SWF_GEO_INVALID;
    swf_frame_bounds ab, vb;
    status = swf_measure_frame(attacker, &ab);
    if (status != SWF_GEO_OK) return status;
    status = swf_measure_frame(victim, &vb);
    if (status != SWF_GEO_OK) return status;
    swf_geo_point a, v;
    status = swf_frame_edge(attacker, scanline, true, &a);
    if (status != SWF_GEO_OK) return status;
    status = swf_frame_edge(victim, scanline, false, &v);
    if (status != SWF_GEO_OK) return status;
    swf_contact_sample sample;
    memset(&sample, 0, sizeof sample);
    sample.attacker.contact = a;
    sample.victim.contact = v;
    sample.attacker.rendered_width_px = ab.x1 - ab.x0;
    sample.attacker.rendered_height_px = ab.y1 - ab.y0;
    sample.victim.rendered_width_px = vb.x1 - vb.x0;
    sample.victim.rendered_height_px = vb.y1 - vb.y0;
    sample.tolerance_x_px = tolerance_x;
    sample.tolerance_y_px = tolerance_y;
    sample.attacker_frame_id = attacker->frame_id;
    sample.victim_frame_id = victim->frame_id;
    sample.attacker_frame_measured = true;
    sample.victim_frame_measured = true;
    return swf_contact_audit(&sample, result);
}
