/* 1992 Ocean Amiga original 320x528 4-contiguous-bitplane ACBM decoder.
 * Input: exact 84,480-byte CRC16-verified decompressed graphics bank.
 * Output: original-colour RGB P6 PPM. No source graphics redrawn.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define WIDTH 320u
#define HEIGHT 528u
#define STRIDE (WIDTH / 8u)
#define PLANE_BYTES (HEIGHT * STRIDE)
#define INPUT_BYTES (4u * PLANE_BYTES)
static const uint8_t palette[16][3]={
 {255,0,255},{17,51,119},{34,68,170},{51,136,255},
 {170,0,0},{221,34,34},{221,153,119},{255,170,0},
 {204,119,0},{0,68,0},{255,102,221},{85,119,204},
 {204,204,204},{255,255,255},{0,0,0},{85,51,51}
};
static unsigned decode_index(const uint8_t *raw,unsigned x,unsigned y) {
 unsigned index=0u;
 for(unsigned plane=0u;plane<4u;++plane) {
  const size_t pos=(size_t)plane*PLANE_BYTES+(size_t)y*STRIDE+(size_t)x/8u;
  const unsigned bit=((unsigned)raw[pos]>>(7u-(x%8u)))&1u;
  index|=bit<<plane;
 }
 return index;
}
int main(int argc,char **argv) {
 if(argc!=3){fprintf(stderr,"usage: %s bank.bin output.ppm\n",argv[0]);return 2;}
 FILE *in=fopen(argv[1],"rb");
 if(!in){perror("input");return 2;}
 if(fseek(in,0L,SEEK_END)!=0){fclose(in);return 2;}
 long length=ftell(in);
 if(length!=(long)INPUT_BYTES || fseek(in,0L,SEEK_SET)!=0) {
  fprintf(stderr,"expected an exact original 84480-byte bank\n");fclose(in);return 2;
 }
 uint8_t *raw=(uint8_t *)malloc(INPUT_BYTES);
 if(!raw){fclose(in);return 2;}
 if(fread(raw,1,INPUT_BYTES,in)!=INPUT_BYTES){perror("read");free(raw);fclose(in);return 2;}
 fclose(in);
 FILE *out=fopen(argv[2],"wb");
 if(!out){perror("output");free(raw);return 2;}
 if(fprintf(out,"P6\n320 528\n255\n")<0){perror("header");fclose(out);free(raw);return 2;}
 for(unsigned y=0u;y<HEIGHT;++y)
  for(unsigned x=0u;x<WIDTH;++x) {
   unsigned index=decode_index(raw,x,y);
   if(fwrite(palette[index],1,3,out)!=3){perror("pixels");fclose(out);free(raw);return 2;}
  }
 if(fclose(out)!=0){perror("close");free(raw);return 2;}
 free(raw);return 0;
}
