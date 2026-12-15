#include "cp474_verified_pair.h"
#include <png.h>
#include <openssl/evp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

#define SWF474_MAX_PNG (8u*1024u*1024u)
#define SWF474_MAX_BANK (32u*1024u*1024u)
static int lowercase_key(const char *key){
 if(!key || !memchr(key,0,17) || strlen(key)!=16)return 0;
 for(unsigned i=0;i<16;i++)if(!((key[i]>='0'&&key[i]<='9')||
                          (key[i]>='a'&&key[i]<='f')))return 0;
 return 1;
}
int swf474_sha256_file(const char *path,unsigned char digest[32]){
 if(!path||!digest||!*path)return SWF474_INVALID;
 FILE *f=fopen(path,"rb");if(!f)return SWF474_FILE_MISSING;
 unsigned char buffer[8192];size_t n,total=0;
 EVP_MD_CTX *ctx=EVP_MD_CTX_new();
 if(!ctx){fclose(f);return SWF474_MEMORY;}
 int status=EVP_DigestInit_ex(ctx,EVP_sha256(),NULL)==1?SWF474_OK:SWF474_INVALID;
 while(status==SWF474_OK && (n=fread(buffer,1,sizeof buffer,f))>0){
  if(total>SWF474_MAX_BANK-n){status=SWF474_INVALID;break;}
  total+=n;
  if(EVP_DigestUpdate(ctx,buffer,n)!=1){status=SWF474_INVALID;break;}
 }
 if(ferror(f))status=SWF474_INVALID;
 if(fclose(f)!=0)status=SWF474_INVALID;
 unsigned char temporary[32];unsigned digest_len=0;
 if(status==SWF474_OK && total && EVP_DigestFinal_ex(ctx,temporary,&digest_len)!=1)
   status=SWF474_INVALID;
 EVP_MD_CTX_free(ctx);
 if(status!=SWF474_OK||!total||digest_len!=32)return SWF474_INVALID;
 memcpy(digest,temporary,32);
 return SWF474_OK;
}
static int check_png(const char *path,uint16_t want_w,uint16_t want_h){
 png_image img={0};img.version=PNG_IMAGE_VERSION;
 if(!png_image_begin_read_from_file(&img,path))return SWF474_PNG_INVALID;
 if(img.width!=want_w||img.height!=want_h){png_image_free(&img);return SWF474_DIMENSION_MISMATCH;}
 if(!img.width||!img.height||img.width>4096||img.height>4096){
  png_image_free(&img);return SWF474_PNG_INVALID;
 }
 img.format=PNG_FORMAT_RGBA;
 png_alloc_size_t bytes=PNG_IMAGE_SIZE(img);
 if(bytes>64u*1024u*1024u){png_image_free(&img);return SWF474_PNG_INVALID;}
 unsigned char *pixels=malloc((size_t)bytes);
 if(!pixels){png_image_free(&img);return SWF474_MEMORY;}
 int ok=png_image_finish_read(&img,NULL,pixels,0,NULL);
 free(pixels);png_image_free(&img);
 return ok?SWF474_OK:SWF474_PNG_INVALID;
}
static int validate_pins(const swf474_asset_pin *pins,size_t count){
 for(size_t i=0;i<count;i++){
  if(!lowercase_key(pins[i].asset_key)||!pins[i].expected_width||
     !pins[i].expected_height)return SWF474_INVALID;
  for(size_t j=0;j<i;j++)if(!strcmp(pins[i].asset_key,pins[j].asset_key))
    return SWF474_INVALID; /* ambiguous duplicate pins are unacceptable */
 }
 return SWF474_OK;
}
static int find_pin(const swf474_asset_pin *pins,size_t count,const char *key,
                    const swf474_asset_pin **out){
 for(size_t i=0;i<count;i++)if(!strcmp(pins[i].asset_key,key)){
  *out=&pins[i];return SWF474_OK;
 }
 return SWF474_UNPINNED;
}
int swf474_verify_paired_source(const wf_sa_library *bank,
 uint32_t attacker,uint32_t victim,uint32_t animation,const char *root,
 const swf474_asset_pin *pins,size_t pin_count,swf474_pair_evidence *out){
 if(!bank||!out||!root||!*root||!pins||!pin_count||pin_count>8192||
    !bank->clip||!bank->sprite||!bank->actor||!bank->sprites_per_actor||
    attacker==victim||attacker>=bank->actors||victim>=bank->actors||
    animation>=bank->clips||strlen(root)>2048)return SWF474_INVALID;
 if(validate_pins(pins,pin_count)!=SWF474_OK)return SWF474_INVALID;
 const wf_sa_clip *clip=&bank->clip[animation];
 if(clip->id!=animation || !clip->frame_count ||clip->frame_count>WF_SA_MAX_FRAME ||
    clip->source_opponent_id<0 || (uint32_t)clip->source_opponent_id>=bank->clips)
    return SWF474_BAD_PAIR;
 uint32_t vic_animation=(uint32_t)clip->source_opponent_id;
 if(bank->clip[vic_animation].id!=vic_animation||
    bank->clip[vic_animation].frame_count!=clip->frame_count)return SWF474_BAD_PAIR;
 swf474_pair_evidence next={0};
 next.attacker_index=attacker;next.victim_index=victim;
 next.animation_id=animation;next.linked_victim_animation=vic_animation;
 next.source_ordinals=clip->frame_count;
 char seen[WF_SA_MAX_FRAME*2][17]={{0}};
 size_t seen_count=0;
 for(uint32_t i=0;i<clip->frame_count;i++){
  wf_sa_sample a={0},v={0};
  if(wf_sa_pair_at(bank,attacker,animation,victim,i,&a,&v)!=WF_SA_OK ||
     a.original_animation_id!=animation||v.original_animation_id!=vic_animation||
     a.sample_ordinal!=i||v.sample_ordinal!=i)return SWF474_BAD_PAIR;
  const wf_sa_sample *pair[2]={&a,&v};
  for(unsigned p=0;p<2;p++){
   const wf_sa_sample *s=pair[p];
   if(!lowercase_key(s->asset_key)||!s->width41||!s->height41||s->source_flags)
     return SWF474_BAD_PAIR;
   const swf474_asset_pin *pin=NULL;
   int rc=find_pin(pins,pin_count,s->asset_key,&pin);
   if(rc!=SWF474_OK)return rc;
   if(pin->expected_width!=s->width41||pin->expected_height!=s->height41)
     return SWF474_DIMENSION_MISMATCH;
   char path[2200];
   int len=snprintf(path,sizeof path,"%s/%s.png",root,s->asset_key);
   if(len<0||(size_t)len>=sizeof path)return SWF474_INVALID;
   FILE *sizecheck=fopen(path,"rb");
   if(!sizecheck)return SWF474_FILE_MISSING;
   if(fseek(sizecheck,0,SEEK_END)!=0){fclose(sizecheck);return SWF474_INVALID;}
   long length=ftell(sizecheck);fclose(sizecheck);
   if(length<=0||(unsigned long)length>SWF474_MAX_PNG)return SWF474_INVALID;
   unsigned char digest[32];
   rc=swf474_sha256_file(path,digest);if(rc!=SWF474_OK)return rc;
   if(memcmp(digest,pin->sha256,32))return SWF474_HASH_MISMATCH;
   rc=check_png(path,s->width41,s->height41);if(rc!=SWF474_OK)return rc;
   int previously_seen=0;
   for(size_t j=0;j<seen_count;j++)if(!strcmp(seen[j],s->asset_key))previously_seen=1;
   if(!previously_seen){memcpy(seen[seen_count++],s->asset_key,17);}
   next.asset_samples_tested++;
  }
 }
 next.distinct_assets_verified=(uint32_t)seen_count;
 next.all_source_files_match_pins=1;
 /* Deliberately leave cadence, contacts, crosswalk and gameplay false. */
 *out=next;return SWF474_OK;
}
