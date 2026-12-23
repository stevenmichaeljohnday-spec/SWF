#ifndef SWF_CP472_LANDMARK_AUDIT_H
#define SWF_CP472_LANDMARK_AUDIT_H
#include "cp468_universal_geometry.h"
#include <stddef.h>
#include <stdint.h>
/* Review categories are independent; none authorises an attack, a hit, or
 * native gameplay. A real engine screen hotpoint is NOT a measured foot. */
typedef enum {
 SWF472_UNKNOWN=0, SWF472_PROVISIONAL=1, SWF472_MEASURED_SOURCE=2,
 SWF472_MEASURED_NATIVE=3
} swf472_evidence;
typedef struct {
 swf468_profile calibration;
 uint32_t source_w,source_h;
 swf468_point source_foot,source_contact;
 swf468_point native_foot_screen;
 swf472_evidence source_foot_evidence,source_contact_evidence;
 swf472_evidence native_foot_evidence;
} swf472_actor_pose;
typedef struct {
 swf472_actor_pose attacker,victim;
 uint16_t contact_tolerance_px; /* Explicit review threshold, not damage range. */
 uint8_t source_pair_identity_verified;
 uint8_t native_match_frame_observed;
} swf472_pair_request;
typedef struct {
 swf468_point attacker_contact,victim_contact;
 int32_t delta_x,delta_y;
 uint64_t squared_distance;
 uint8_t source_pair_identity_verified;
 uint8_t source_foot_evidence_sufficient;
 uint8_t native_foot_evidence_sufficient;
 uint8_t spatial_threshold_met;
 uint8_t spatial_evidence_ready;
 uint8_t impact_timing_certified;
 uint8_t native_combat_enabled;
 uint8_t playable_wrestler_certified;
} swf472_pair_result;
enum {SWF472_OK=0,SWF472_BAD=-1,SWF472_UNMEASURED=-2,SWF472_RANGE=-3};
/* No inferred feet, no inferred animation IDs. Result atomic on error. */
int swf472_audit_pair(const swf472_pair_request *request,swf472_pair_result *result);
/* Observed source-ordinal and native-frame ordering, NOT a time crosswalk. */
typedef struct {
 uint64_t native_frame;
 uint32_t original_animation,source_ordinal;
 uint16_t native_state,native_move,native_anim_frame;
 uint8_t authentic_source_pair,actual_native_match;
} swf472_timing_sample;
typedef struct {
 uint32_t sample_count,source_frame_advances,source_frame_holds;
 uint64_t native_frame_span;
 uint8_t source_order_consistent;
 uint8_t native_order_consistent;
 uint8_t authentic_pair_evidence;
 uint8_t event_alignment_certified;
 uint8_t gameplay_certified;
} swf472_timing_result;
int swf472_audit_timing(const swf472_timing_sample *samples,size_t count,
 swf472_timing_result *out);
#endif
