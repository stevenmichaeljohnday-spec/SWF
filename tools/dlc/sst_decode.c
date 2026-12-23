/* CP399: source-faithful 2012 RGBA4444/palette SST decoder.\n * Both recovered subtype words (0x4b6d and 0x0068) are accepted.
 * Header: 20 bytes; palette: 128 little-endian RGBA4444 words; pixels: W*H
 * bytes. Palette lookup uses index modulo 128 (original palette GL_REPEAT).
 * Output: RGBA PAM P7, no resampling. Original source files are unmodified.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FIXED 276U
static uint16_t u16(const unsigned char *p){return (uint16_t)p[0]|((uint16_t)p[1]<<8);}
static uint32_t u32(const unsigned char *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static int error(const char *reason){fprintf(stderr,"SST: %s\n",reason);return 1;}
int main(int argc,char **argv){
    if(argc!=3)return error("usage: sst_decode input.sst output.pam");
    FILE *f=fopen(argv[1],"rb");
    if(!f)return error("open source");
    if(fseek(f,0,SEEK_END)){fclose(f);return error("seek");}
    long length=ftell(f);
    if(length<(long)FIXED){fclose(f);return error("truncated");}
    if(fseek(f,0,SEEK_SET)){fclose(f);return error("rewind");}
    unsigned char *data=malloc((size_t)length);
    if(!data){fclose(f);return error("alloc input");}
    if(fread(data,1,(size_t)length,f)!=(size_t)length){free(data);fclose(f);return error("read");}
    fclose(f);
    if(memcmp(data,"\0tss\1\0",6)!=0 || (u16(data+6)!=0x4b6d && u16(data+6)!=0x0068)){
        free(data);return error("unsupported SST signature/subtype");
    }
    uint32_t w=u32(data+8),h=u32(data+12);
    if(!w||!h||w>8192||h>8192||u16(data+16)!=0x0043){
        free(data);return error("unsupported geometry/colour format");
    }
    uint64_t count=(uint64_t)w*h;
    if((uint64_t)length!=FIXED+count || count>SIZE_MAX/4U){
        free(data);return error("payload length");
    }
    unsigned char *rgba=malloc((size_t)count*4U);
    if(!rgba){free(data);return error("alloc rgba");}
    for(uint64_t i=0;i<count;i++){
        unsigned index=data[FIXED+i]&127U;
        uint16_t color=u16(data+20U+index*2U);
        rgba[4U*i]=((color>>12)&15U)*17U;
        rgba[4U*i+1U]=((color>>8)&15U)*17U;
        rgba[4U*i+2U]=((color>>4)&15U)*17U;
        rgba[4U*i+3U]=(color&15U)*17U;
    }
    free(data);
    f=fopen(argv[2],"wb");
    if(!f){free(rgba);return error("open destination");}
    int ok=fprintf(f,"P7\nWIDTH %u\nHEIGHT %u\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n",w,h)>0;
    if(ok)ok=fwrite(rgba,4U,(size_t)count,f)==(size_t)count;
    if(fclose(f)!=0)ok=0;
    free(rgba);
    if(!ok)return error("write");
    printf("DECODED,%u,%u,%s\n",w,h,argv[2]);
    return 0;
}
