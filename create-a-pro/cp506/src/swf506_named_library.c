#include "swf506_named_library.h"
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_RECORDS 100000U
#define MAX_LINE 512U
#define MAX_NAME 96U
struct Entry {char actor[MAX_NAME];char stem[MAX_NAME];swf506_pair pair;};
struct swf506_library{swf505_bank *bank;struct Entry *entries;uint32_t count;};
static int parse32(const char *s,uint32_t *out){
 char *end=NULL;unsigned long x;
 if(!s || !s[0] || !isdigit((unsigned char)s[0]))return 0;
 x=strtoul(s,&end,10);
 if(!end || *end || x>UINT32_MAX)return 0;
 *out=(uint32_t)x;return 1;
}
static int token_ok(const char *str){
 size_t n=strlen(str);if(n==0 || n>=MAX_NAME)return 0;
 for(size_t i=0;i<n;i++)if(str[i]=='\t'||str[i]=='\r'||str[i]=='\n'||str[i]<32)return 0;
 return 1;
}
static int compare(const void *pa,const void *pb){
 const struct Entry *a=(const struct Entry *)pa,*b=(const struct Entry *)pb;
 int c=strcmp(a->actor,b->actor);return c?c:strcmp(a->stem,b->stem);
}
static int load_index(swf506_library *l,const char *path){
 FILE *f=fopen(path,"rb");if(!f)return 0;
 char line[MAX_LINE];uint32_t declared=0;
 if(!fgets(line,sizeof(line),f)||strncmp(line,"SWF506I1\t",9)!=0 || !parse32(line+9,&declared)){
  /* header ends with newline: parse below using token boundaries */
  rewind(f);
  if(!fgets(line,sizeof(line),f)){fclose(f);return 0;}
  char *nl=strpbrk(line,"\r\n");if(nl)*nl='\0';
  if(strncmp(line,"SWF506I1\t",9)!=0||!parse32(line+9,&declared)){fclose(f);return 0;}
 }
 if(declared==0||declared>MAX_RECORDS){fclose(f);return 0;}
 l->entries=calloc(declared,sizeof(*l->entries));if(!l->entries){fclose(f);return 0;}
 for(uint32_t i=0;i<declared;i++){
  if(!fgets(line,sizeof(line),f)){fclose(f);return 0;}
  char *end=strpbrk(line,"\r\n");if(!end){fclose(f);return 0;}*end='\0';
  const char *parts[7];size_t field=0;parts[0]=line;
  for(char *q=line;*q;q++)if(*q=='\t'){
    if(field>=6){fclose(f);return 0;}
    *q='\0';parts[++field]=q+1;
  }
  if(field!=6||!token_ok(parts[0])||!token_ok(parts[1])){fclose(f);return 0;}
  struct Entry *e=&l->entries[i];
  memcpy(e->actor,parts[0],strlen(parts[0])+1);memcpy(e->stem,parts[1],strlen(parts[1])+1);
  uint32_t vals[5];for(size_t j=0;j<5;j++)if(!parse32(parts[j+2],&vals[j])){fclose(f);return 0;}
  e->pair=(swf506_pair){vals[0],vals[1],vals[2],vals[3],vals[4]};
  uint32_t id=0,n=0;
  if(!swf505_asset_query(l->bank,vals[0],0,&id,&n)||id!=vals[1]||n!=vals[3]
   ||!swf505_asset_query(l->bank,vals[0],1,&id,&n)||id!=vals[2]||n!=vals[4]){fclose(f);return 0;}
 }
 if(fgetc(f)!=EOF){fclose(f);return 0;}fclose(f);
 qsort(l->entries,declared,sizeof(*l->entries),compare);
 for(uint32_t i=1;i<declared;i++)if(compare(&l->entries[i-1],&l->entries[i])==0)return 0;
 l->count=declared;return 1;
}
swf506_library *swf506_open(const char *bank_path,const char *name_index_path){
 if(!bank_path||!name_index_path)return NULL;
 swf506_library *l=calloc(1,sizeof(*l));if(!l)return NULL;
 l->bank=swf505_asset_open(bank_path);
 if(!l->bank||!load_index(l,name_index_path)){swf506_close(l);return NULL;}
 return l;
}
int swf506_find(const swf506_library *l,const char *actor_group,const char *source_stem,swf506_pair *out){
 if(!l||!actor_group||!source_stem||!out||!token_ok(actor_group)||!token_ok(source_stem))return 0;
 struct Entry key={0};strcpy(key.actor,actor_group);strcpy(key.stem,source_stem);
 const struct Entry *e=bsearch(&key,l->entries,l->count,sizeof(*l->entries),compare);
 if(!e)return 0;*out=e->pair;return 1;
}
int swf506_frame(const swf506_library *l,const swf506_pair *pair,uint32_t lane,uint32_t ordinal,unsigned char *rgba,uint32_t capacity){
 if(!l||!pair||lane>1)return 0;
 uint32_t id=0,count=0;
 if(!swf505_asset_query(l->bank,pair->candidate,lane,&id,&count))return 0;
 const uint32_t want_id=lane?pair->source_counterpart_sprite:pair->source_in_sprite;
 const uint32_t want_count=lane?pair->source_counterpart_frames:pair->source_in_frames;
 if(id!=want_id||count!=want_count)return 0;
 return swf505_asset_frame(l->bank,pair->candidate,lane,ordinal,rgba,capacity);
}
uint32_t swf506_count(const swf506_library *l){return l?l->count:0U;}
void swf506_close(swf506_library *l){if(l){swf505_asset_close(l->bank);free(l->entries);free(l);}}
