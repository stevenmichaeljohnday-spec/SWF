#include "geometry.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
static bool within(int32_t v, int32_t low, int32_t high) {return v>=low && v<=high;}
static bool mul_div(int64_t n, int64_t m, int64_t d, int32_t *out) {
    if (d<=0 || (n!=0 && (m>INT64_MAX/(n>0?n:-n)))) return false;
    int64_t v=n*m/d;
    if(v>INT32_MAX || v<INT32_MIN)return false;
    *out=(int32_t)v;
    return true;
}
swf_geo_status swf_geo_profile_from_height(int32_t billed_height_mm,
    int32_t reference_height_mm, uint16_t contrast_permille,
    bool stock, swf_geo_profile *result) {
    if(!result)return SWF_GEO_NULL;
    if(!within(billed_height_mm,1200,2600) || !within(reference_height_mm,1200,2600)
       || contrast_permille>1000)return SWF_GEO_RANGE;
    int64_t diff=((int64_t)billed_height_mm-reference_height_mm)*1000;
    int64_t scaled=1000+(diff*contrast_permille)/(1000*reference_height_mm);
    if(scaled<750 || scaled>1350)return SWF_GEO_RANGE;
    swf_geo_profile next={billed_height_mm,stock?1000:(int32_t)scaled,1000,1000,stock};
    *result=next;return SWF_GEO_OK;
}
swf_geo_status swf_geo_project_pose(const swf_geo_pose *source,
    const swf_geo_profile *profile, swf_geo_point floor_position,
    swf_geo_projection *result) {
    if(!source||!profile||!result)return SWF_GEO_NULL;
    if(source->rendered_height_px<=0||source->rendered_width_px<=0)return SWF_GEO_INVALID;
    if(!within(profile->scale_height_permille,750,1350)||
       !within(profile->scale_width_permille,750,1350)||
       !within(profile->ring_depth_permille,750,1250))return SWF_GEO_RANGE;
    if(profile->preserve_stock_pixels &&
       (profile->scale_height_permille!=1000||profile->scale_width_permille!=1000))
       return SWF_GEO_INVALID;
    int32_t sx=(int32_t)((int64_t)profile->scale_width_permille*profile->ring_depth_permille/1000);
    int32_t sy=(int32_t)((int64_t)profile->scale_height_permille*profile->ring_depth_permille/1000);
    int32_t foot_y=source->foot_l.y>source->foot_r.y?source->foot_l.y:source->foot_r.y;
    swf_geo_point src_anchor={source->foot_l.x+(source->foot_r.x-source->foot_l.x)/2,foot_y};
    swf_geo_projection out={0};
    const swf_geo_point pts[7]={source->foot_l,source->foot_r,source->head,
                 source->hand_l,source->hand_r,source->hip,source->contact};
    swf_geo_point *dst[7]={&out.foot_l,&out.foot_r,&out.head,
                             &out.hand_l,&out.hand_r,&out.hip,&out.contact};
    for(unsigned i=0;i<7;i++){
        int64_t x=(int64_t)floor_position.x+((int64_t)pts[i].x-src_anchor.x)*sx/1000;
        int64_t y=(int64_t)floor_position.y+((int64_t)pts[i].y-foot_y)*sy/1000;
        if(x>INT32_MAX||x<INT32_MIN||y>INT32_MAX||y<INT32_MIN)return SWF_GEO_OVERFLOW;
        dst[i]->x=(int32_t)x;dst[i]->y=(int32_t)y;
    }
    if(!mul_div(source->rendered_height_px,sy,1000,&out.rendered_height_px)||
       !mul_div(source->rendered_width_px,sx,1000,&out.rendered_width_px))return SWF_GEO_OVERFLOW;
    out.baseline_y=floor_position.y;
    *result=out;return SWF_GEO_OK;
}
swf_geo_status swf_geo_contact_error(const swf_geo_projection *attacker,
    const swf_geo_projection *victim, int32_t *x_error, int32_t *y_error) {
    if(!attacker||!victim||!x_error||!y_error)return SWF_GEO_NULL;
    int64_t dx=(int64_t)attacker->contact.x-victim->contact.x;
    int64_t dy=(int64_t)attacker->contact.y-victim->contact.y;
    if(dx>INT32_MAX||dx<INT32_MIN||dy>INT32_MAX||dy<INT32_MIN)return SWF_GEO_OVERFLOW;
    *x_error=(int32_t)dx;*y_error=(int32_t)dy;return SWF_GEO_OK;
}
