#include "wf1989_treatment_d.h"
#include "wf1989_registry.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main(void){
 const wf1989_recipe *h=wf1989_treatment_d_recipe("Hogan");
 const wf1989_recipe *a=wf1989_treatment_d_recipe("Andre");
 assert(h&&a&&!wf1989_treatment_d_recipe("Unknown"));
 assert(h->refine_count==5&&a->refine_count==33);
 assert(h->width==54&&h->height==106&&a->width==56&&a->height==118);
 assert(wf1989_roster[0].era_config_id==19890020u);
 for(unsigned i=0;i<8;i++){
   assert(wf1989_find_config(wf1989_roster[i].era_config_id)==&wf1989_roster[i]);
   assert(!wf1989_releasable(&wf1989_roster[i]));
   assert(wf1989_stage_for(&wf1989_roster[i])==(i<2?WF1989_STAGE_POSE_ONLY:WF1989_STAGE_MISSING));
   for(unsigned j=0;j<i;j++)assert(wf1989_roster[i].performer_id!=wf1989_roster[j].performer_id);
 }
 assert(!wf1989_find_config(0));
 uint8_t sample[]={255,1,2,255}; uint8_t output[]={9,9,9,9};
 wf1989_conversion_audit audit={0};
 assert(wf1989_convert(h,sample,1,1,WF1989_REFERENCE_EXACT,output,sizeof(output),&audit)==WF1989_BAD_REFERENCE);
 assert(!memcmp(output,(uint8_t[]){9,9,9,9},4));
 assert(wf1989_convert(h,sample,1,1,WF1989_PALETTE_ONLY,output,sizeof(output),&audit)==WF1989_UNKNOWN_COLOR);
 assert(!memcmp(output,(uint8_t[]){9,9,9,9},4));
 uint32_t known=h->palette[1].from;
 sample[0]=(uint8_t)(known>>24);sample[1]=(uint8_t)(known>>16);
 sample[2]=(uint8_t)(known>>8);sample[3]=(uint8_t)known;
 assert(wf1989_convert(h,sample,1,1,WF1989_PALETTE_ONLY,output,sizeof(output),&audit)==WF1989_OK);
 uint32_t mapped=h->palette[1].to;
 assert(output[0]==(uint8_t)(mapped>>24)&&output[3]==(uint8_t)mapped);
 assert(audit.approval_is_pose_only==1);
 sample[3]=100;
 assert(wf1989_convert(h,sample,1,1,WF1989_PALETTE_ONLY,output,sizeof(output),&audit)==WF1989_BAD_INPUT);
 printf("CP451 synthetic PASS: 2 exact reference recipes, 8 independent candidate slots, release gates, unknown colors rejected\n");
}
