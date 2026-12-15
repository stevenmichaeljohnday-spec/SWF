#include "cp450_contact_lab.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
static void fill(uint8_t *im,unsigned w,unsigned h,unsigned x,unsigned y){
 assert(x<w&&y<h);im[4u*(y*w+x)+3]=255;
}
int main(void){
 uint8_t a[4*8*8]={0},b[4*8*8]={0};
 swf_contact_image atk={a,8,8,8*4,10,20,1};
 swf_contact_image vic={b,8,8,8*4,20,20,1};
 swf_contact_measurement m={0};
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_UNAVAILABLE);
 fill(a,8,8,7,3);fill(b,8,8,0,3);
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_OK);
 assert(m.nearest_manhattan_px==3&&m.overlap_opaque==0);
 assert(m.attacker_nearest_x==17&&m.victim_nearest_x==20);
 assert(m.attacker_opaque==1&&m.victim_opaque==1&&m.source_only);
 vic.left=17;
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_OK);
 assert(m.nearest_manhattan_px==0&&m.overlap_opaque==1);
 fill(a,8,8,4,3);
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_OK);
 assert(m.overlap_opaque==1&&m.attacker_opaque==2);
 vic.left=18;vic.top=22;
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_OK);
 assert(m.nearest_manhattan_px==3&&m.overlap_opaque==0);
 swf_contact_landmarks anchors={{7,3},{0,3},0};
 swf_contact_translation shift={0};
 assert(swf_contact_propose_translation(&atk,&vic,&anchors,8,&shift)==SWF_CONTACT_INVALID);
 anchors.reviewed_landmarks=1;
 assert(swf_contact_propose_translation(&atk,&vic,&anchors,8,&shift)==SWF_CONTACT_OK);
 assert(shift.victim_dx==-1&&shift.victim_dy==-2&&shift.review_required);
 assert(swf_contact_propose_translation(&atk,&vic,&anchors,0,&shift)==SWF_CONTACT_RANGE);
 anchors.victim_local.x=7;
 assert(swf_contact_propose_translation(&atk,&vic,&anchors,8,&shift)==SWF_CONTACT_UNAVAILABLE);
 anchors.victim_local.x=0;anchors.attacker_local.x=8;
 assert(swf_contact_propose_translation(&atk,&vic,&anchors,8,&shift)==SWF_CONTACT_INVALID);
 atk.left=INT32_MAX;
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_INVALID);
 atk.left=0;vic.left=1000;
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_RANGE);
 vic.left=20;atk.alpha_threshold=255;
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_OK);
 atk.alpha_threshold=0;
 assert(swf_contact_measure(&atk,&vic,&m)==SWF_CONTACT_INVALID);
 puts("CP450 contact lab PASS: pixel separation, overlap, reviewed landmark proposal, fail-closed range/alpha checks");
 return 0;
}
