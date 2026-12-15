/* WWF WrestleMania 1991 original source 4-plane art, 32x36 candidate.
 * Input: independently verified 91032-byte Disk2 decrunched bank.
 * Pixel mapping is byte-identical to Python reference across four original banks.
 * The 24-byte initial phase is observed, not certified game header metadata.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define SOURCE_SIZE 91032u
#define PHASE 24u
#define PARTS 158u
#define W 32u
#define H 36u
static void decode(const uint8_t *input,uint8_t *out){
 for(size_t n=0;n<PARTS;n++)for(size_t y=0;y<H;y++){
  const uint8_t *row=input+PHASE+(n*H+y)*16u;
  for(size_t x=0;x<W;x++){
   unsigned value=0u;
   for(unsigned p=0;p<4u;p++)
    value|=((unsigned)((row[p*4u+x/8u]>>(7u-x%8u))&1u))<<p;
   out[(n*H+y)*W+x]=(uint8_t)value;
  }
 }
}
int main(int argc,char **argv){
 if(argc!=3){fprintf(stderr,"usage: %s recovered_91032.bin source_parts_u8.bin\n",argv[0]);return 2;}
 FILE *f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 2;}
 uint8_t *in=malloc(SOURCE_SIZE+1u),*out=malloc(PARTS*W*H);
 if(!in||!out){fclose(f);free(in);free(out);return 2;}
 const size_t n=fread(in,1u,SOURCE_SIZE+1u,f);fclose(f);
 if(n!=SOURCE_SIZE){fprintf(stderr,"invalid source block length\n");free(in);free(out);return 1;}
 decode(in,out);
 f=fopen(argv[2],"wb");if(!f){perror(argv[2]);free(in);free(out);return 2;}
 const size_t size=PARTS*W*H;
 int error=fwrite(out,1u,size,f)!=size;
 if(fclose(f)!=0)error=1;
 if(!error)printf("SWF_WM91_NATIVE_PIXEL_PARTS_PASS parts=%u w=%u h=%u bytes=%zu phase=%u\n",PARTS,W,H,size,PHASE);
 free(in);free(out);return error?1:0;
}
