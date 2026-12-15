/* WM91 four-plane source strip decoder.
 * Input: exactly one 91,032-byte ORIGINAL unpacked Disk.2 bank.
 * Output: 182,064 original palette indices in native 16-pixel-wide order.
 * There is NO 24-byte header or source-offset skip.
 * This is source recovery, NOT a completed wrestler/frame renderer.
 * Usage: clang -std=c11 -O2 -Wall -Wextra -Werror wm91_planar16.c -o wm91_planar16
 *        ./wm91_planar16 BANK.bin BANK.idx
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv) {
    if (argc != 3) {fprintf(stderr,"usage: %s source.bin output.idx\n",argv[0]);return 2;}
    FILE *in=fopen(argv[1],"rb");if(!in){perror(argv[1]);return 2;}
    if(fseek(in,0,SEEK_END)){perror("seek");return 2;}
    long n=ftell(in);rewind(in);
    if(n<=0 || n%8){fprintf(stderr,"invalid length %ld\n",n);fclose(in);return 2;}
    uint8_t *src=malloc((size_t)n), *dst=malloc((size_t)n*2);
    if(!src||!dst){fprintf(stderr,"allocation error\n");return 2;}
    if(fread(src,1,(size_t)n,in)!=(size_t)n){fprintf(stderr,"read error\n");return 2;}
    fclose(in);
    for(long p=0;p<n;p+=8){
        uint16_t plane[4];
        for(int k=0;k<4;k++) plane[k]=((uint16_t)src[p+2*k]<<8)|src[p+2*k+1];
        for(int bit=0;bit<16;bit++){
            uint8_t index=0;
            for(int k=0;k<4;k++) index|=((plane[k]>>(15-bit))&1)<<k;
            dst[(p/8)*16+bit]=index;
        }
    }
    FILE *out=fopen(argv[2],"wb");if(!out){perror(argv[2]);return 2;}
    if(fwrite(dst,1,(size_t)n*2,out)!=(size_t)n*2){fprintf(stderr,"write error\n");return 2;}
    fclose(out);fprintf(stderr,"%ld input bytes -> %ld original indexed pixels\n",n,n*2);
    free(src);free(dst);return 0;
}
