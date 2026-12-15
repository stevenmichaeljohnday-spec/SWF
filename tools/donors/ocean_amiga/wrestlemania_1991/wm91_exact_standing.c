/* Exact original source-pixel 32x64 standing candidates from Ocean's
 * WWF WrestleMania (Amiga, 1991). Original Amiga Disk.2 compressed asset
 * bank must first be decompressed by wm91_unpack.c.
 * No pixels are regenerated, filtered, rescaled or painted.
 * Crucial: source part pairing and game runtime palette still provisional.
 */
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#define SOURCE_SIZE 91032u
#define PIXELS 2048u
#define START 24u
#define UPPER 2521u
#define LOWER 720u
static uint8_t pixel(const uint8_t *buf,size_t row,size_t col){
    const uint8_t *p=buf+START+16u*row;
    uint8_t result=0;
    for(unsigned plane=0;plane<4u;plane++){
        const unsigned byte=p[plane*4u+col/8u];
        result=(uint8_t)(result|((byte>>(7u-col%8u)&1u)<<plane));
    }
    return result;
}
int main(int argc,char **argv){
    if(argc!=3){fprintf(stderr,"Usage: wm91_exact_standing bank_91032.bin out_2048.bin\n");return 2;}
    FILE *f=fopen(argv[1],"rb");
    if(!f){perror(argv[1]);return 2;}
    uint8_t src[SOURCE_SIZE+1u],dst[PIXELS];
    size_t count=fread(src,1,sizeof(src),f);
    fclose(f);
    if(count!=SOURCE_SIZE){fprintf(stderr,"Wrong input length: %zu\n",count);return 1;}
    for(size_t y=0;y<64u;y++){
        size_t row=y<32u?UPPER+y:LOWER+(y-32u);
        for(size_t x=0;x<32u;x++)dst[y*32u+x]=pixel(src,row,x);
    }
    f=fopen(argv[2],"wb");
    if(!f){perror(argv[2]);return 2;}
    int failure=fwrite(dst,1u,PIXELS,f)!=PIXELS;
    if(fclose(f)!=0)failure=1;
    if(failure)return 1;
    printf("SWF_WM91_STANDING_SOURCE_PIXELS_PASS size=%u upper_row=%u lower_row=%u\n",PIXELS,UPPER,LOWER);
    return 0;
}
