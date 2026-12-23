#include "cp474_verified_pair.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
static int nibble(char c){
 if(c>='0'&&c<='9')return c-'0';
 if(c>='a'&&c<='f')return 10+c-'a';
 return -1;
}
static int hex_sha(const char *s,unsigned char *out){
 if(!s||strlen(s)!=64)return 0;
 for(unsigned i=0;i<32;i++){
  int a=nibble(s[2*i]),b=nibble(s[2*i+1]);
  if(a<0||b<0)return 0;
  out[i]=(unsigned char)((a<<4)|b);
 }
 return 1;
}
static int u32_arg(const char *s,uint32_t *out){
 if(!s||!*s||*s=='-')return 0;
 errno=0;char *end=NULL;unsigned long n=strtoul(s,&end,10);
 if(errno||!end||*end||n>UINT32_MAX)return 0;
 *out=(uint32_t)n;return 1;
}
static int parse_manifest(const char *path,swf474_asset_pin **result,size_t *count){
 FILE *f=fopen(path,"rb");if(!f)return 0;
 size_t capacity=8,n=0;swf474_asset_pin *pins=calloc(capacity,sizeof *pins);
 if(!pins){fclose(f);return 0;}
 char line[512];int okay=1;
 while(fgets(line,sizeof line,f)){
  size_t length=strlen(line);
  if(!length||(!strchr(line,'\n')&&!feof(f))){okay=0;break;}
  if(line[0]=='#'||line[0]=='\n')continue;
  char key[17]={0},hash[65]={0},extra=0;unsigned w=0,h=0;
  if(sscanf(line," %16s %u %u %64s %c",key,&w,&h,hash,&extra)!=4 ||
     strlen(key)!=16||!w||!h||w>UINT16_MAX||h>UINT16_MAX){okay=0;break;}
  for(size_t i=0;i<n;i++)if(!strcmp(pins[i].asset_key,key))okay=0;
  if(!okay||n>=8192){okay=0;break;}
  if(n==capacity){
   size_t newcap=capacity*2;
   swf474_asset_pin *next=realloc(pins,newcap*sizeof *pins);
   if(!next){okay=0;break;}
   pins=next;capacity=newcap;
  }
  swf474_asset_pin *p=&pins[n];strcpy(p->asset_key,key);
  p->expected_width=(uint16_t)w;p->expected_height=(uint16_t)h;
  if(!hex_sha(hash,p->sha256)){okay=0;break;}
  n++;
 }
 if(ferror(f)||fclose(f)!=0)okay=0;
 if(!okay||!n){free(pins);return 0;}
 *result=pins;*count=n;return 1;
}
int main(int argc,char **argv){
 if(argc!=8){
  fprintf(stderr,"usage: cp474-bank <SWF43ANI file> <PNG root> <approved pins TSV> <attacker index> <victim index> <animation ID> <externally reviewed bank SHA256>\n");
  return 2;
 }
 uint32_t attacker=0,victim=0,animation=0;
 if(!u32_arg(argv[4],&attacker)||!u32_arg(argv[5],&victim)||
    !u32_arg(argv[6],&animation))return 2;
 unsigned char expected[32],actual[32];
 if(!hex_sha(argv[7],expected))return 2;
 int hash_status=swf474_sha256_file(argv[1],actual);
 if(hash_status!=SWF474_OK||memcmp(expected,actual,32)){
  fprintf(stderr,"CP474 source bank hash unverified or does not match independently supplied digest\n");
  return 3;
 }
 wf_sa_library bank={0};
 if(wf_sa_load(argv[1],&bank)!=WF_SA_OK){
  fprintf(stderr,"CP474 source bank rejected by genuine CP443 reader\n");return 4;
 }
 swf474_asset_pin *pins=NULL;size_t n=0;
 if(!parse_manifest(argv[3],&pins,&n)){
  wf_sa_destroy(&bank);fprintf(stderr,"CP474 pin manifest invalid\n");return 5;
 }
 swf474_pair_evidence report={0};
 int rc=swf474_verify_paired_source(&bank,attacker,victim,animation,
                                    argv[2],pins,n,&report);
 free(pins);wf_sa_destroy(&bank);
 if(rc!=SWF474_OK){fprintf(stderr,"CP474 failed source pair/byte verification: %d\n",rc);return 6;}
 printf("{\"bank_matches_review_pin\":true,\"pair_pngs_match_review_pins\":true,"
        "\"attacker\":%u,\"victim\":%u,\"animation\":%u,"
        "\"source_ordinals\":%u,\"asset_samples_checked\":%u,"
        "\"distinct_assets_checked\":%u,\"source_cadence_verified\":false,"
        "\"native_crosswalk_verified\":false,\"contact_landmarks_reviewed\":false,"
        "\"gameplay_certified\":false}\n",
        report.attacker_index,report.victim_index,report.animation_id,
        report.source_ordinals,report.asset_samples_tested,report.distinct_assets_verified);
 return 0;
}
