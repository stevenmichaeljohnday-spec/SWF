#include "cp472_landmark_audit.h"
#include <limits.h>
#include <string.h>
static int in_sprite(swf468_point p,uint32_t w,uint32_t h){
 return p.x>=0&&p.y>=0&&(uint32_t)p.x<w&&(uint32_t)p.y<h;
}
static int valid_pose(const swf472_actor_pose *a){
 if(!a||!a->source_w||!a->source_h||a->source_w>2048||a->source_h>2048||
    !in_sprite(a->source_foot,a->source_w,a->source_h)||
    !in_sprite(a->source_contact,a->source_w,a->source_h)||
    a->native_foot_screen.x<0||a->native_foot_screen.x>=512||
    a->native_foot_screen.y<0||a->native_foot_screen.y>=384||
    a->source_foot_evidence>SWF472_MEASURED_NATIVE||
    a->source_contact_evidence>SWF472_MEASURED_NATIVE||
    a->native_foot_evidence>SWF472_MEASURED_NATIVE)return 0;
 return a->calibration.source_scale_percent==41 &&
   !a->calibration.native_combat_authorized &&
   !a->calibration.source_timing_certified &&
   a->calibration.target_standing_height>0;
}
int swf472_audit_pair(const swf472_pair_request *r,swf472_pair_result *out){
 swf468_point a,b;
 if(!r||!out||r->contact_tolerance_px>64||
    r->source_pair_identity_verified>1||r->native_match_frame_observed>1||
    !valid_pose(&r->attacker)||!valid_pose(&r->victim))return SWF472_BAD;
 if(swf468_map_point(&r->attacker.calibration,r->attacker.source_contact,
       r->attacker.source_foot,r->attacker.native_foot_screen,&a)!=SWF468_OK||
    swf468_map_point(&r->victim.calibration,r->victim.source_contact,
       r->victim.source_foot,r->victim.native_foot_screen,&b)!=SWF468_OK)
    return SWF472_RANGE;
 int64_t dx=(int64_t)a.x-b.x,dy=(int64_t)a.y-b.y;
 if(dx<INT32_MIN||dx>INT32_MAX||dy<INT32_MIN||dy>INT32_MAX)
    return SWF472_RANGE;
 uint64_t sq=(uint64_t)(dx*dx+dy*dy);
 swf472_pair_result next={0};
 next.attacker_contact=a;next.victim_contact=b;
 next.delta_x=(int32_t)dx;next.delta_y=(int32_t)dy;
 next.squared_distance=sq;
 next.source_pair_identity_verified=r->source_pair_identity_verified;
 next.source_foot_evidence_sufficient=(uint8_t)(
   r->attacker.source_foot_evidence>=SWF472_MEASURED_SOURCE&&
   r->victim.source_foot_evidence>=SWF472_MEASURED_SOURCE&&
   r->attacker.source_contact_evidence>=SWF472_MEASURED_SOURCE&&
   r->victim.source_contact_evidence>=SWF472_MEASURED_SOURCE);
 next.native_foot_evidence_sufficient=(uint8_t)(
   r->attacker.native_foot_evidence==SWF472_MEASURED_NATIVE&&
   r->victim.native_foot_evidence==SWF472_MEASURED_NATIVE&&
   r->native_match_frame_observed);
 next.spatial_threshold_met=(uint8_t)(sq<=(uint64_t)r->contact_tolerance_px*r->contact_tolerance_px);
 next.spatial_evidence_ready=(uint8_t)(next.source_foot_evidence_sufficient&&
   next.native_foot_evidence_sufficient&&next.source_pair_identity_verified&&
   next.spatial_threshold_met);
 /* Even a genuine geometric alignment does not verify an impact event. */
 *out=next;return SWF472_OK;
}
int swf472_audit_timing(const swf472_timing_sample *s,size_t n,
 swf472_timing_result *out){
 if(!s||!out||n<2||n>4096)return SWF472_BAD;
 swf472_timing_result next={0};
 next.sample_count=(uint32_t)n;
 next.source_order_consistent=1;next.native_order_consistent=1;
 next.authentic_pair_evidence=1;
 for(size_t i=0;i<n;i++){
  if(s[i].source_ordinal>=24||s[i].authentic_source_pair>1||
     s[i].actual_native_match>1)return SWF472_BAD;
  if(!s[i].authentic_source_pair||!s[i].actual_native_match)
    next.authentic_pair_evidence=0;
  if(i){
   if(s[i].native_frame<=s[i-1].native_frame)next.native_order_consistent=0;
   if(s[i].original_animation!=s[i-1].original_animation||
      s[i].source_ordinal<s[i-1].source_ordinal)next.source_order_consistent=0;
   if(s[i].source_ordinal==s[i-1].source_ordinal)next.source_frame_holds++;
   else if(s[i].source_ordinal>s[i-1].source_ordinal)next.source_frame_advances++;
  }
 }
 if(!next.native_order_consistent||!next.source_order_consistent)return SWF472_RANGE;
 next.native_frame_span=s[n-1].native_frame-s[0].native_frame;
 /* No timing certification until manually measured event ↔ original animation mapping. */
 *out=next;return SWF472_OK;
}
