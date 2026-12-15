/* Original WWF WrestleMania Amiga compressed-bank bitmap reader.
 * Interpret rows as four contiguous 32-bit planes: 16 source bytes / row,
 * 32 palette-index pixels / row. No arbitrary 24-byte skip and no compositing.
 * Input: EXACTLY one original verified 91032-byte decompressed Disk.2 bank.
 * Export: user-selected contiguous rectangle, 32xHEIGHT indexed bytes.
 * Usage: wm91_planar32 BANK.bin START_ROW HEIGHT OUT.idx
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#define BANK_BYTES 91032L
#define LINE_BYTES 16L
#define WIDTH 32
static long number(const char *s) {
    char *end = NULL;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno || !s[0] || !end || *end) { fprintf(stderr,"invalid integer: %s\n",s);exit(2); }
    return v;
}
int main(int argc, char **argv) {
    if(argc!=5){fprintf(stderr,"Usage: %s BANK.bin START_ROW HEIGHT OUT.idx\n",argv[0]);return 2;}
    long row=number(argv[2]),height=number(argv[3]);
    FILE *input=fopen(argv[1],"rb");
    if(!input){perror(argv[1]);return 2;}
    if(fseek(input,0,SEEK_END)!=0){perror("fseek");fclose(input);return 2;}
    long n=ftell(input);
    if(n!=BANK_BYTES || row<0 || height<=0 || row>BANK_BYTES/LINE_BYTES ||
        height>BANK_BYTES/LINE_BYTES-row || height>10000) {
        fprintf(stderr,"expected %ld-byte bank and valid crop; got n=%ld row=%ld h=%ld\n",BANK_BYTES,n,row,height);
        fclose(input);return 2;
    }
    if(fseek(input,row*LINE_BYTES,SEEK_SET)!=0){perror("fseek row");fclose(input);return 2;}
    uint8_t *planes=malloc((size_t)height*LINE_BYTES);
    uint8_t *indices=malloc((size_t)height*WIDTH);
    if(!planes || !indices){fprintf(stderr,"memory error\n");free(planes);free(indices);fclose(input);return 2;}
    if(fread(planes,LINE_BYTES,(size_t)height,input)!=(size_t)height){fprintf(stderr,"short read\n");free(planes);free(indices);fclose(input);return 2;}
    fclose(input);
    for(long y=0;y<height;y++){
        const uint8_t *src=planes+y*LINE_BYTES;
        for(int x=0;x<WIDTH;x++){
            uint8_t index=0;
            for(int plane=0;plane<4;plane++){
                index |= ((src[plane*4+x/8]>>(7-(x%8)))&1U)<<plane;
            }
            indices[y*WIDTH+x]=index;
        }
    }
    FILE *output=fopen(argv[4],"wb");
    if(!output){perror(argv[4]);free(planes);free(indices);return 2;}
    if(fwrite(indices,WIDTH,(size_t)height,output)!=(size_t)height){fprintf(stderr,"short write\n");fclose(output);free(planes);free(indices);return 2;}
    fclose(output);free(planes);free(indices);
    printf("Extracted original indexed pixels %ld rows x %d columns (row offset %ld)\n",height,WIDTH,row);
    return 0;
}
