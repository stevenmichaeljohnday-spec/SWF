#include "swfrm_code_evidence.h"
#include <openssl/evp.h>
#include <stdio.h>
#include <string.h>
int swfrm_code_reference_verify_file(const char *path,const swfrm_code_reference *ref){
 if(!path||!ref||!ref->code_bytes||ref->code_bytes>16*1024*1024U||
    !ref->source_code_offset)return -1;
 FILE *fp=fopen(path,"rb");if(!fp)return -2;
 EVP_MD_CTX *ctx=EVP_MD_CTX_new();if(!ctx){fclose(fp);return -3;}
 int rc=-4;unsigned char buffer[16384],sha[32];unsigned int nsha=0;
 if(EVP_DigestInit_ex(ctx,EVP_sha256(),NULL)!=1)goto done;
 size_t left=ref->code_bytes;
 while(left){
  size_t n=left>sizeof(buffer)?sizeof(buffer):left;
  if(fread(buffer,1,n,fp)!=n)goto done;
  if(EVP_DigestUpdate(ctx,buffer,n)!=1)goto done;
  left-=n;
 }
 if(fgetc(fp)!=EOF||ferror(fp))goto done;
 if(EVP_DigestFinal_ex(ctx,sha,&nsha)!=1||nsha!=32)goto done;
 if(memcmp(sha,ref->expected_sha256,32)!=0){rc=-5;goto done;}
 rc=0;
done:
 EVP_MD_CTX_free(ctx);fclose(fp);return rc;
}
int swfrm_pair_validate_source_code(const swfrm_bank *bank,
 const swfrm_pair *pair,const char *path,
 const swfrm_code_reference *ref,swfrm_source_code_evidence *out){
 if(!bank||!pair||!path||!ref||!out)return -1;
 if(swfrm_pair_preview_validate(bank,pair))return -2;
 if(swfrm_code_reference_verify_file(path,ref))return -3;
 swfrm_source_code_evidence e={0};
 e.original_bytecode_integrity_verified=1;
 e.original_pair_source_order_verified=1;
 e.pair_source_frames=pair->attacker.frame_count;
 e.source_script_offset=ref->source_code_offset;
 /* No timing/collision/move authorization can be derived from code bytes. */
 *out=e;return 0;
}
