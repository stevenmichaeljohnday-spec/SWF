#include "cp471_native_capture.h"
#include <openssl/sha.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

/* SHA256 of ORIGINAL, previously-reviewed CP468 source pixels.
 * Artwork bytes remain out of GitHub source history. */
static const unsigned char savage_sha256[32]={
 0x37,0x1f,0x45,0x92,0x6b,0xa5,0x5a,0xe2,0x09,0x07,0x9f,0xc1,
 0x03,0x94,0xf0,0x08,0x68,0x81,0x7d,0x76,0xeb,0x42,0x01,0xf8,
 0x3c,0x46,0xfb,0x85,0x7f,0x5f,0xb0,0x4d};

int swf471_native_savage_capture(const char *reviewed_argb_file,
 uint32_t *native_frame,uint32_t width,uint32_t height,
 int32_t actor_x,int32_t actor_y,int32_t provisional_foot_dy,
 const char *out_ppm,swf471_preview_result *report){
 if(!reviewed_argb_file||!native_frame||!out_ppm||!report||
    width<1||height<1||width>512||height>384||
    provisional_foot_dy<0||provisional_foot_dy>200||
    !out_ppm[0])return SWF471_BAD;
 FILE *in=fopen(reviewed_argb_file,"rb");
 if(!in)return SWF471_NOT_READY;
 uint32_t art[54u*99u];
 unsigned char extra=0;
 const size_t n=fread(art,1,sizeof art,in);
 const size_t after=fread(&extra,1,1,in);
 const int failed=ferror(in);
 fclose(in);
 if(failed||n!=sizeof art||after) return SWF471_NOT_READY;
 unsigned char digest[SHA256_DIGEST_LENGTH];
 if(!SHA256((const unsigned char*)art,sizeof art,digest)||
    memcmp(digest,savage_sha256,sizeof digest))return SWF471_NOT_READY;
 swf468_request request={0};
 memcpy(request.canonical_key,"randy_savage",13);
 request.billed_inches=72; /* CP468 documented hypothesis, not approved. */
 request.base_standing_width_41=54;request.base_standing_height_41=99;
 request.source_sha256_verified=request.reference_pose_measured=1;
 swf471_preview_request pose={0};
 if(swf468_calibrate(&request,&pose.profile)!=SWF468_OK)return SWF471_BAD;
 pose.source_foot=(swf468_point){27,98};
 if((int64_t)actor_y+provisional_foot_dy>INT32_MAX||
    (int64_t)actor_y+provisional_foot_dy<INT32_MIN)return SWF471_BAD;
 pose.native_screen_foot=(swf468_point){actor_x,actor_y+provisional_foot_dy};
 pose.src_width=54;pose.src_height=99;
 pose.view_width=width;pose.view_height=height;
 pose.real_native_frame=pose.live_match_scene=pose.reviewed_source_hash=1;
 FILE *out=fopen(out_ppm,"wb");
 if(!out)return SWF471_BAD;
 uint32_t *copy=malloc((size_t)width*height*sizeof *copy);
 if(!copy){fclose(out);return SWF471_NO_MEMORY;}
 memcpy(copy,native_frame,(size_t)width*height*sizeof *copy);
 swf471_preview_result preview={0};
 int rc=swf471_preview_source_on_native_ring(&pose,art,54u*99u,copy,
    (size_t)width*height,&preview);
 if(rc!=SWF471_OK){fclose(out);remove(out_ppm);free(copy);return rc;}
 if(fprintf(out,"P6\n%u %u\n255\n",width,height)<0)rc=SWF471_BAD;
 for(size_t i=0;rc==SWF471_OK&&i<(size_t)width*height;i++){
    const uint32_t pixel=copy[i];
    unsigned char rgb[3]={(unsigned char)(pixel>>16),
      (unsigned char)(pixel>>8),(unsigned char)pixel};
    if(fwrite(rgb,1,3,out)!=3)rc=SWF471_BAD;
 }
 if(fclose(out)!=0)rc=SWF471_BAD;
 if(rc!=SWF471_OK)remove(out_ppm);
 else *report=preview;
 free(copy);
 return rc;
}
