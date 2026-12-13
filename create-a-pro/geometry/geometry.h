#ifndef SWF_CP392_GEOMETRY_H
#define SWF_CP392_GEOMETRY_H
#include <stdbool.h>
#include <stdint.h>
#define SWF_GEO_UNIT 1000
#define SWF_GEO_STOCK_COUNT 12
typedef struct {int32_t x; int32_t y;} swf_geo_point;
typedef struct {
    swf_geo_point foot_l, foot_r, head, hand_l, hand_r, hip, contact;
    int32_t rendered_width_px, rendered_height_px;
} swf_geo_pose;
typedef struct {
    int32_t authored_height_mm;
    int32_t scale_height_permille;
    int32_t scale_width_permille;
    int32_t ring_depth_permille;
    bool preserve_stock_pixels;
} swf_geo_profile;
typedef struct {
    swf_geo_point foot_l, foot_r, head, hand_l, hand_r, hip, contact;
    int32_t rendered_width_px, rendered_height_px;
    int32_t baseline_y;
} swf_geo_projection;
typedef enum {SWF_GEO_OK=0, SWF_GEO_NULL, SWF_GEO_RANGE,
              SWF_GEO_INVALID, SWF_GEO_OVERFLOW} swf_geo_status;
swf_geo_status swf_geo_profile_from_height(int32_t billed_height_mm,
    int32_t reference_height_mm, uint16_t contrast_permille,
    bool stock, swf_geo_profile *result);
swf_geo_status swf_geo_project_pose(const swf_geo_pose *source,
    const swf_geo_profile *profile, swf_geo_point floor_position,
    swf_geo_projection *result);
swf_geo_status swf_geo_contact_error(const swf_geo_projection *attacker,
    const swf_geo_projection *victim, int32_t *x_error, int32_t *y_error);
#endif
