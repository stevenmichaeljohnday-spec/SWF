/* Independent CP497 manifest verifier. Strict C11 / LLVM-friendly. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#define MAX_LINE 8192
#define N_COLS 12
static const char HEADER[]="sprite_id,sprite_name,source_frames,source_sprite_speed,source_sprite_speed_type,indexed_actor_count,indexed_frame_count,source_class,discovery_tags,move_name_candidates,source_evidence,runtime_verified";
static int unsigned_dec(const char *s,uint32_t *out){
 if(!*s)return 0;
 uint64_t n=0;
 for(const unsigned char *p=(const unsigned char*)s;*p;p++){
  if(*p<'0'||*p>'9')return 0;
  n=n*10u+(unsigned)(*p-'0');if(n>UINT32_MAX)return 0;
 }
 *out=(uint32_t)n;return 1;
}
static int split(char *s,char **col){
 int n=0;col[n++]=s;
 for(char *p=s;*p;p++)if(*p==','){
  *p='\0';if(n==N_COLS)return -1;col[n++]=p+1;
 }
 return n;
}
static int verify(const char *filename,uint32_t expected){
 FILE *f=fopen(filename,"rb");if(!f){perror(filename);return 1;}
 char line[MAX_LINE];
 if(!fgets(line,sizeof line,f)){fclose(f);return 2;}
 line[strcspn(line,"\r\n")]='\0';
 if(strcmp(line,HEADER)){fprintf(stderr,"CP497 wrong header\n");fclose(f);return 3;}
 uint32_t total=0,wrestlers=0,others=0;
 while(fgets(line,sizeof line,f)){
  size_t size=strlen(line);
  if(!size||line[size-1]!='\n'){fprintf(stderr,"CP497 line too long at %u\n",total);fclose(f);return 4;}
  line[strcspn(line,"\r\n")]='\0';
  char *c[N_COLS];if(split(line,c)!=N_COLS){fclose(f);return 5;}
  uint32_t id,frames,mode,actor_count,indexed;
  if(!unsigned_dec(c[0],&id)||id!=total||!c[1][0]||!unsigned_dec(c[2],&frames)||
     !unsigned_dec(c[4],&mode)||mode>1||!unsigned_dec(c[5],&actor_count)||
     !unsigned_dec(c[6],&indexed)||strcmp(c[11],"false")){fclose(f);return 6;}
  errno=0;char *end=NULL;double speed=strtod(c[3],&end);
  if(errno||!end||end==c[3]||*end||!(speed>=0.0)||speed>1000000.0){fclose(f);return 7;}
  if(actor_count){
   if(actor_count>25||indexed<frames||strcmp(c[7],"wrestler_indexed")||
      *c[8]||strcmp(c[10],"SPRT_header+native_index")){fclose(f);return 8;}
   wrestlers++;
  }else{
   if(indexed||strcmp(c[7],"nonwrestler_unassigned")||*c[9]||
      strcmp(c[10],"SPRT_header_only")){fclose(f);return 9;}
   others++;
  }
  total++;
 }
 if(ferror(f)){fclose(f);return 10;}fclose(f);
 if(total!=expected||wrestlers+others!=total)return 11;
 printf("CP497_MANIFEST_PASS sprites=%u indexed=%u unassigned=%u no_runtime_claims=true\n",total,wrestlers,others);
 return 0;
}
int main(int argc,char **argv){
 if(argc!=3){fprintf(stderr,"Usage: %s inventory.csv expected_count\n",argv[0]);return 64;}
 uint32_t n;if(!unsigned_dec(argv[2],&n)||!n)return 64;return verify(argv[1],n);
}
