#include "wf_source_unity.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const unsigned p91[]={10,11,12};
static const unsigned p12[]={640,641,642};
static const unsigned p89[]={100,101,102};
static const unsigned pbf[]={17,18,19};
static const unsigned prm[]={204,205,206};
static void test_one(const wf_unity_binding *b,const unsigned *poses,size_t n,int expected_x){
    wf_pair_actor_clip raw={b->wrestler,b->role,poses,n,0,0,0,0},norm;
    const uint16_t ticks[]={9,9,13,21,13,20};
    wf_pair_timeline t={ticks,6};wf_pair_sample sample;
    assert(wf_unity_prepare_clip(b,&raw,&norm)==WF_UNITY_OK);
    assert(norm.scale_percent==b->scale_percent);
    assert(wf_pair_sample_native(&t,&norm,0,9,&sample)==WF_PAIR_OK);
    assert(sample.pose==poses[0]);assert(sample.offset_x==expected_x);
    assert(wf_pair_sample_native(&t,&norm,5,0,&sample)==WF_PAIR_OK);
    assert(sample.pose==poses[n-1]);
}
int main(void){
    /* Non-WF2012 secondary scales and poses below are hypothetical test
     * fixtures, NOT measured geometry or claims about donor animations. */
    wf_unity_binding b[]={
      {1,0x2c,1,WF_SOURCE_ORIGINAL_1991,100,20,10,12,7},
      {45,0x2c,1,WF_SOURCE_WF2012,41,60,640,642,WF_UNITY_POSES_VERIFIED},
      {71,0x2c,2,WF_SOURCE_WF2012,41,-60,640,642,WF_UNITY_POSES_VERIFIED},
      {2,0x2c,1,WF_SOURCE_SUPERSTARS_1989,75,40,100,102,0},
      {3,0x2c,1,WF_SOURCE_BASIC_FUN,50,40,17,19,0},
      {4,0x2c,1,WF_SOURCE_RETROMANIA,80,20,204,206,0}
    };
    assert(wf_unity_validate(b,6)==WF_UNITY_OK);
    const wf_unity_binding *found=NULL;
    assert(wf_unity_lookup(b,6,45,0x2c,1,&found)==WF_UNITY_OK&&found==&b[1]);
    assert(wf_unity_lookup(b,6,45,0x2c,2,&found)==WF_UNITY_MISSING&&!found);
    assert(wf_unity_lookup(b,6,45,0x31,1,&found)==WF_UNITY_MISSING);
    test_one(&b[0],p91,3,20);test_one(&b[1],p12,3,25);
    test_one(&b[2],p12,3,-25);
    test_one(&b[3],p89,3,30);test_one(&b[4],pbf,3,20);test_one(&b[5],prm,3,16);
    assert(wf_unity_certified(&b[0])==WF_UNITY_OK);
    assert(wf_unity_certified(&b[1])==WF_UNITY_UNCERTIFIED);
    wf_pair_actor_clip un={45,1,p12,3,0,0,0,0},out;
    unsigned invalid_pose[]={640,642,999};un.pose=invalid_pose;
    assert(wf_unity_prepare_clip(&b[1],&un,&out)==WF_UNITY_BAD);
    un.pose=p12;un.role=2;assert(wf_unity_prepare_clip(&b[1],&un,&out)==WF_UNITY_BAD);
    un.role=1;un.wrestler=44;assert(wf_unity_prepare_clip(&b[1],&un,&out)==WF_UNITY_BAD);
    un.wrestler=45;un.scale_percent=41;
    assert(wf_unity_prepare_clip(&b[1],&un,&out)==WF_UNITY_BAD);
    b[5].wrestler=45;b[5].role=1;
    assert(wf_unity_validate(b,6)==WF_UNITY_BAD);
    assert(wf_unity_lookup(b,6,45,0x2c,1,&found)==WF_UNITY_BAD&&!found);
    b[5].wrestler=4;
    b[1].scale_percent=42;assert(wf_unity_validate(b,6)==WF_UNITY_BAD);
    b[1].scale_percent=41;b[0].scale_percent=101;
    assert(wf_unity_validate(b,6)==WF_UNITY_BAD);
    b[0].scale_percent=100;
    b[3].scale_percent=0;assert(wf_unity_validate(b,6)==WF_UNITY_BAD);
    b[3].scale_percent=75;
    assert(wf_unity_validate(b,6)==WF_UNITY_OK);
    puts("CP421_FIVE_SOURCE_UNITY_REGISTRY_PASS");
    return 0;
}
