/* WWF Rage in the Cage Sega CD: native CHR dictionary decompression.
 * Build: clang -std=c11 -O2 -Wall -Wextra -Werror -o rage_chr_decode rage_chr_decode.c
 * Usage: ./rage_chr_decode BRET.CHR BRET.4bpp
 * All 21 character assets verified 2026-12-15.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t be32(const unsigned char *p) {
    return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];
}
static unsigned popcount32(uint32_t x) {
    unsigned n=0;
    while(x) { x&=x-1; ++n; }
    return n;
}
int main(int argc, char **argv) {
    if(argc!=3) { fprintf(stderr,"Usage: %s INPUT.CHR OUTPUT.4bpp\n",argv[0]); return 2; }
    FILE *input=fopen(argv[1],"rb");
    if(!input) { perror(argv[1]); return 1; }
    if(fseek(input,0,SEEK_END)!=0) { perror("seek"); fclose(input); return 1; }
    long n=ftell(input);
    if(n<256 || fseek(input,0,SEEK_SET)!=0) { fprintf(stderr,"Invalid CHR size\n"); fclose(input); return 1; }
    size_t sz=(size_t)n;
    unsigned char *data=malloc(sz);
    if(!data) { fclose(input); return 1; }
    if(fread(data,1,sz,input)!=sz) { perror("read");free(data);fclose(input);return 1; }
    fclose(input);
    uint32_t count[28],offset[28];
    for(unsigned i=0;i<28;++i) {
        count[i]=be32(data+i*4);
        offset[i]=be32(data+0x80+i*4);
    }
    if(count[0]!=0 || offset[0]!=256 || offset[27]>sz || ((sz-offset[27])%32)!=0) {
        fprintf(stderr,"Malformed CHR header/raw tile region\n");free(data);return 1;
    }
    uint32_t raw_tiles=(uint32_t)((sz-offset[27])/32);
    size_t tile_total=(size_t)count[27]+raw_tiles;
    if(tile_total>1000000 || tile_total>SIZE_MAX/32) {free(data);return 1;}
    size_t outsize=tile_total*32;
    unsigned char *out=malloc(outsize);
    if(!out) {free(data);return 1;}
    for(unsigned group=0;group<27;++group) {
        uint32_t start=count[group], end=count[group+1];
        if(end<start || offset[group+1]<offset[group] || offset[group+1]>sz) {
            fprintf(stderr,"Bad group %u\n",group);free(out);free(data);return 1;
        }
        size_t record_size=group+5, bytes=(size_t)(end-start)*record_size;
        if(offset[group+1]-offset[group] != ((bytes+3)&~(size_t)3)) {
            fprintf(stderr,"Bad packed group length %u\n",group);free(out);free(data);return 1;
        }
        for(uint32_t t=0;t<end-start;++t) {
            const unsigned char *record=data+offset[group]+t*record_size;
            uint32_t mask=be32(record);
            if(popcount32(mask)!=group) {
                fprintf(stderr,"Bad occupancy mask %u/%u\n",group,t);free(out);free(data);return 1;
            }
            unsigned char def=record[4], *tile=out+((size_t)start+t)*32;
            unsigned k=0;
            for(unsigned p=0;p<32;++p) {
                tile[p]=(mask & ((uint32_t)1<<(31-p)))?record[5+k++]:def;
            }
            if(k!=group) {free(out);free(data);return 1;}
        }
    }
    memcpy(out+(size_t)count[27]*32,data+offset[27],(size_t)raw_tiles*32);
    FILE *output=fopen(argv[2],"wb");
    if(!output) {perror(argv[2]);free(out);free(data);return 1;}
    int result=0;
    if(fwrite(out,1,outsize,output)!=outsize) {perror("write");result=1;}
    if(fclose(output)!=0) {perror("close");result=1;}
    if(!result) printf("%zu tiles decoded to %s\n",tile_total,argv[2]);
    free(out);free(data);return result;
}