#include "cp472_landmark_audit.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static swf468_profile profile(const char *name,unsigned inches,unsigned w,unsigned h){
 swf468_request r={0};strcpy(r.canonical_key,name);
 r.billed_inches=(uint16_t)inches;
 r.base_standing_width_41=(uint16_t)w;
 r.base_standing_height_41=(uint16_t)h;
 r.source_sha256_verified=r.reference_pose_measured=1;
 swf468_profile p={0};assert(swf468_calibrate(&r,&p)==SWF468_OK);
 return p;
}
int main(void){
 swf472_pair_request r={0};swf472_pair_result result={0};
 r.attacker.calibration=profile("randy_savage",72,54,99);
 r.victim.calibration=profile("hulk_hogan",79,54,106);
 r.attacker.source_w=54;r.attacker.source_h=99;
 r.victim.source_w=54;r.victim.source_h=106;
 r.attacker.source_foot=(swf468_point){27,98};
 r.victim.source_foot=(swf468_point){27,105};
 r.attacker.source_contact=(swf468_point){34,70};
 r.victim.source_contact=(swf468_point){20,75};
 r.attacker.native_foot_screen=(swf468_point){100,160};
 r.victim.native_foot_screen=(swf468_point){115,165};
 r.contact_tolerance_px=2;r.source_pair_identity_verified=1;
 r.native_match_frame_observed=1;
 assert(swf472_audit_pair(&r,&result)==SWF472_OK);
 assert(result.squared_distance>0&&!result.spatial_evidence_ready);
 assert(!result.native_combat_enabled&&!result.playable_wrestler_certified);
 r.attacker.source_foot_evidence=r.victim.source_foot_evidence=SWF472_MEASURED_SOURCE;
 r.attacker.source_contact_evidence=r.victim.source_contact_evidence=SWF472_MEASURED_SOURCE;
 r.attacker.native_foot_evidence=r.victim.native_foot_evidence=SWF472_MEASURED_NATIVE;
 assert(swf472_audit_pair(&r,&result)==SWF472_OK);
 assert(result.native_foot_evidence_sufficient&&result.source_foot_evidence_sufficient);
 assert(!result.spatial_threshold_met&&!result.spatial_evidence_ready);
 r.attacker.source_contact=r.attacker.source_foot;
 r.victim.source_contact=r.victim.source_foot;
 r.victim.native_foot_screen=r.attacker.native_foot_screen;
 assert(swf472_audit_pair(&r,&result)==SWF472_OK);
 assert(result.squared_distance==0&&result.spatial_evidence_ready);
 assert(!result.impact_timing_certified&&!result.playable_wrestler_certified);
 r.attacker.native_foot_evidence=SWF472_PROVISIONAL;
 assert(swf472_audit_pair(&r,&result)==SWF472_OK);
 assert(!result.spatial_evidence_ready);
 swf472_pair_result before=result;
 r.attacker.source_foot.x=999;
 assert(swf472_audit_pair(&r,&result)==SWF472_BAD);
 assert(memcmp(&before,&result,sizeof result)==0);
 swf472_timing_sample timeline[4]={{100,12,0,1,4,0,1,1},
 {102,12,0,1,4,0,1,1},{105,12,1,1,4,1,1,1},{109,12,2,2,4,2,1,1}};
 swf472_timing_result time={0};
 assert(swf472_audit_timing(timeline,4,&time)==SWF472_OK);
 assert(time.native_frame_span==9&&time.source_frame_holds==1&&time.source_frame_advances==2);
 assert(time.authentic_pair_evidence&&!time.event_alignment_certified&&!time.gameplay_certified);
 timeline[3].native_frame=99;
 assert(swf472_audit_timing(timeline,4,&time)==SWF472_RANGE);
 assert(time.native_frame_span==9);
 puts("CP472 PASS: independent contact landmarks, provenance gates, ordered timing, no combat certification");
}
