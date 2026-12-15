#include "swfrm_authored_speed.h"
#include "swfrm_code_evidence.h"
#include <openssl/evp.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"CP488 regression failed line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 swfrm_frame frames[18]={0};
 for(int i=0;i<9;i++){
  frames[i]=(swfrm_frame){.actor_id=0,.sprite_id=11,.ordinal=(uint16_t)i};
  frames[i+9]=(swfrm_frame){.actor_id=1,.sprite_id=22,.ordinal=(uint16_t)i};
 }
 swfrm_bank bank={.frames=frames,.count=18,.actors=2};
 swfrm_pair pair={.source_name_correspondence=1,
  .attacker={.actor_id=0,.sprite_id=11,.frame_count=9},
  .receiver={.actor_id=1,.sprite_id=22,.frame_count=9}};
 swfrm_authored_rate a={.source_sprite_id=11,.original_frame_count=9,
  .original_resource_speed=30,.resource_speed_type=0};
 swfrm_authored_rate b={.source_sprite_id=22,.original_frame_count=9,
  .original_resource_speed=1,.resource_speed_type=1};
 swfrm_authored_pose pose={0};
 for(uint32_t i=0;i<9;i++){
  CHECK(swfrm_authored_pair_at_step(&bank,&pair,&a,&b,60,i,&pose)==0);
  CHECK(pose.attacker_source_ordinal==i/2&&pose.receiver_source_ordinal==i);
  CHECK(!pose.wrestler_state_timing_verified&&!pose.attacker_receiver_sync_verified);
  CHECK(!pose.gameplay_authorized);
 }
 swfrm_authored_pose saved=pose;
 CHECK(swfrm_authored_pair_at_step(&bank,&pair,&a,&b,60,9,&pose)!=0);
 CHECK(memcmp(&saved,&pose,sizeof pose)==0);
 CHECK(swfrm_authored_pair_at_step(&bank,&pair,&a,&b,0,1,&pose)!=0);
 a.resource_speed_type=2;
 CHECK(swfrm_authored_pair_at_step(&bank,&pair,&a,&b,60,1,&pose)!=0);
 a.resource_speed_type=0;
 const char *file="cp488_source_neutral_test.bin";
 const unsigned char original[]={1,2,3,4,5,6,7,8};
 FILE *fp=fopen(file,"wb");CHECK(fp!=NULL);
 CHECK(fwrite(original,1,sizeof original,fp)==sizeof original);
 CHECK(fclose(fp)==0);
 swfrm_code_reference ref={.source_code_offset=0x1200,.code_bytes=sizeof original};
 unsigned int n=0;
 CHECK(EVP_Digest(original,sizeof original,ref.expected_sha256,&n,EVP_sha256(),NULL)==1&&n==32);
 CHECK(swfrm_code_reference_verify_file(file,&ref)==0);
 swfrm_source_code_evidence ev={0};
 CHECK(swfrm_pair_validate_source_code(&bank,&pair,file,&ref,&ev)==0);
 CHECK(ev.original_bytecode_integrity_verified&&ev.original_pair_source_order_verified);
 CHECK(ev.pair_source_frames==9&&!ev.timing_verified&&!ev.original_contact_verified&&!ev.gameplay_authorized);
 ref.expected_sha256[2]^=1;
 CHECK(swfrm_code_reference_verify_file(file,&ref)!=0);
 ref.expected_sha256[2]^=1;
 fp=fopen(file,"wb");CHECK(fp!=NULL);
 const unsigned char damage[]={1,2,3,4,5,6,7,9};
 CHECK(fwrite(damage,1,sizeof damage,fp)==sizeof damage);
 CHECK(fclose(fp)==0);
 CHECK(swfrm_code_reference_verify_file(file,&ref)!=0);
 fp=fopen(file,"wb");CHECK(fp!=NULL);
 CHECK(fwrite(original,1,sizeof original-1,fp)==sizeof original-1);
 CHECK(fclose(fp)==0);
 CHECK(swfrm_code_reference_verify_file(file,&ref)!=0);
 remove(file);
 pair.source_name_correspondence=0;
 CHECK(swfrm_pair_validate_source_code(&bank,&pair,file,&ref,&ev)!=0);
 puts("CP488 PASS original-authoring rate unit model, original CODE SHA256 identity, malformed-source denial, no gameplay authorization");
 return 0;
}
