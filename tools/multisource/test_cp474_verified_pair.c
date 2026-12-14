#include "cp474_verified_pair.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned nibble(char c){return c>='0'&&c<='9'?(unsigned)(c-'0'):(unsigned)(c-'a'+10);}
static void pin(swf474_asset_pin *p,const char *key,const char *hex){
 strcpy(p->asset_key,key);p->expected_width=10;p->expected_height=10;
 for(unsigned i=0;i<32;i++)p->sha256[i]=(unsigned char)((nibble(hex[2*i])<<4)|nibble(hex[2*i+1]));
}
static void build_bank(wf_sa_library *bank){
 bank->actors=2;bank->clips=2;bank->sprites_per_actor=1;
 bank->clip=calloc(2,sizeof *bank->clip);bank->actor=calloc(2,sizeof *bank->actor);
 bank->sprite=calloc(2,sizeof *bank->sprite);
 assert(bank->clip&&bank->actor&&bank->sprite);
 strcpy(bank->actor[0].name,"fixture_athlete_0");
 strcpy(bank->actor[1].name,"fixture_athlete_1");
 for(unsigned c=0;c<2;c++){
  bank->clip[c].id=c;bank->clip[c].frame_count=3;
  bank->clip[c].source_opponent_id=(int32_t)(1-c);
  for(unsigned j=0;j<3;j++)bank->clip[c].sprite_ids[j]=0;
 }
 strcpy(bank->sprite[0].key,"0123456789abcdef");
 strcpy(bank->sprite[1].key,"fedcba9876543210");
 for(unsigned i=0;i<2;i++){bank->sprite[i].width41=10;bank->sprite[i].height41=10;}
}
static void corruption(const char *dir){
 char p[1024];int len=snprintf(p,sizeof p,"%s/0123456789abcdef.png",dir);
 assert(len>0&&(size_t)len<sizeof p);
 FILE *f=fopen(p,"r+b");assert(f);
 assert(fseek(f,45,SEEK_SET)==0);
 const int byte=fgetc(f);assert(byte!=EOF);
 assert(fseek(f,45,SEEK_SET)==0);assert(fputc(byte^1,f)!=EOF);
 assert(fclose(f)==0);
}
int main(int argc,char **argv){
 assert(argc==3);
 wf_sa_library b={0};build_bank(&b);
 swf474_asset_pin pins[2]={0};
 pin(&pins[0],"0123456789abcdef","ca5c319cd535d623241e8c743e2b25ea9ed7a18feef5dafd7264de0258bcf03f");
 pin(&pins[1],"fedcba9876543210","49092d544dd4bb40e64f6038d47e557e5d2aaf17f16451a402ce14f610d16d1f");
 swf474_pair_evidence out={0};
 assert(swf474_verify_paired_source(&b,0,1,0,argv[1],pins,2,&out)==SWF474_OK);
 assert(out.source_ordinals==3&&out.asset_samples_tested==6&&out.distinct_assets_verified==2);
 assert(out.all_source_files_match_pins&&!out.native_crosswalk_verified&&!out.contact_landmarks_reviewed&&
   !out.source_cadence_measured&&!out.gameplay_certified);
 swf474_pair_evidence saved=out;
 assert(swf474_verify_paired_source(&b,0,1,0,argv[1],pins,1,&out)==SWF474_UNPINNED);
 assert(memcmp(&saved,&out,sizeof out)==0);
 pins[0].expected_width=9;
 assert(swf474_verify_paired_source(&b,0,1,0,argv[1],pins,2,&out)==SWF474_DIMENSION_MISMATCH);
 pins[0].expected_width=10;
 pins[1].sha256[2]^=1;
 assert(swf474_verify_paired_source(&b,0,1,0,argv[1],pins,2,&out)==SWF474_HASH_MISMATCH);
 pins[1].sha256[2]^=1;
 b.sprite[1].flags=1;
 assert(swf474_verify_paired_source(&b,0,1,0,argv[1],pins,2,&out)==SWF474_BAD_PAIR);
 b.sprite[1].flags=0;
 b.clip[0].source_opponent_id=1000;
 assert(swf474_verify_paired_source(&b,0,1,0,argv[1],pins,2,&out)==SWF474_BAD_PAIR);
 b.clip[0].source_opponent_id=1;
 b.clip[1].frame_count=2;
 assert(swf474_verify_paired_source(&b,0,1,0,argv[1],pins,2,&out)==SWF474_BAD_PAIR);
 b.clip[1].frame_count=3;
 assert(swf474_verify_paired_source(&b,0,0,0,argv[1],pins,2,&out)==SWF474_INVALID);
 assert(memcmp(&saved,&out,sizeof out)==0);
 corruption(argv[2]);
 assert(swf474_verify_paired_source(&b,0,1,0,argv[2],pins,2,&out)==SWF474_HASH_MISMATCH);
 assert(memcmp(&saved,&out,sizeof out)==0);
 unsigned char bad_digest[32];
 char path[1024];snprintf(path,sizeof path,"%s/0123456789abcdef.png",argv[2]);
 assert(swf474_sha256_file(path,bad_digest)==SWF474_OK);
 memcpy(pins[0].sha256,bad_digest,32);
 assert(swf474_verify_paired_source(&b,0,1,0,argv[2],pins,2,&out)==SWF474_PNG_INVALID);
 assert(memcmp(&saved,&out,sizeof out)==0);
 wf_sa_destroy(&b);
 puts("CP474 PASS: 6 sampled paired frames, 2 real PNG decodes, external SHA pins, 8 negative gates, certification OFF");
 return 0;
}
