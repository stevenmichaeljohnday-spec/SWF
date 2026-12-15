/* Ocean WWF WrestleMania (Amiga, 1991): original backward-LZ block decoder.
 * Reverse-engineered from user's original Disk.1 routine at 0x1d66.
 * Usage: wm91_unpack disk_image 0xOFFSET output.bin
 * Never commit original ROMs or recovered copyrighted graphics to GitHub.
 */
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <errno.h>
typedef struct {const unsigned char *p;size_t cursor;uint32_t d0,xor;int error;} bits;
static uint32_t be32(const unsigned char *p) {
 return ((uint32_t)p[0]<<24u)|((uint32_t)p[1]<<16u)|((uint32_t)p[2]<<8u)|p[3];
}
static uint32_t backlong(bits *s) {
 if(s->cursor<4u){s->error=1;return 0u;}
 s->cursor-=4u;
 return be32(s->p+s->cursor);
}
static unsigned bit(bits *s) {
 unsigned b=s->d0&1u;s->d0>>=1u;
 if(!s->d0){
  uint32_t v=backlong(s);if(s->error)return 0u;
  s->xor^=v;b=v&1u;s->d0=(v>>1u)|UINT32_C(0x80000000);
 }
 return b;
}
static unsigned getbits(bits *s,unsigned count){
 unsigned value=0u;
 for(unsigned i=0u;i<count&&!s->error;i++)value=(value<<1u)|bit(s);
 return value;
}
static int unpack(const unsigned char *packed,size_t packed_n,size_t plain_n,
                  uint32_t expected,unsigned char **out){
 if(!packed||!out||packed_n<4u||packed_n%4u||packed_n>8000000u||
    plain_n==0u||plain_n>8000000u)return -1;
 uint32_t checksum=0u;
 for(size_t i=0;i<packed_n;i+=4u)checksum^=be32(packed+i);
 if(checksum!=expected)return -1;
 bits s={packed,packed_n,0u,expected,0};
 s.d0=backlong(&s);s.xor^=s.d0;
 unsigned char *dst=(unsigned char*)calloc(plain_n,1u);
 if(!dst)return -1;
 size_t pos=plain_n;
 while(pos&&!s.error){
  unsigned first=bit(&s),length=0u,distance=0u;
  int literal=0;
  if(!first){
   if(!bit(&s)){length=getbits(&s,3u)+1u;literal=1;}
   else{length=2u;distance=getbits(&s,8u);}
  }else{
   unsigned category=getbits(&s,2u);
   if(category==3u){length=getbits(&s,8u)+9u;literal=1;}
   else if(category==2u){length=getbits(&s,8u)+1u;distance=getbits(&s,12u);}
   else{length=category+3u;distance=getbits(&s,9u+category);}
  }
  if(s.error||length>pos||(!literal&&!distance)){s.error=1;break;}
  if(literal){
   for(unsigned i=0;i<length&&!s.error;i++)dst[--pos]=(unsigned char)getbits(&s,8u);
  }else{
   for(unsigned i=0;i<length;i++){
    --pos;
    if((size_t)distance>=plain_n-pos){s.error=1;break;}
    dst[pos]=dst[pos+(size_t)distance];
   }
  }
 }
 if(s.error||pos||s.xor||s.cursor){free(dst);return -1;}
 *out=dst;return 0;
}
int main(int argc,char **argv){
 if(argc!=4){fprintf(stderr,"usage: %s Disk.1|Disk.2 0xOFFSET output.bin\n",argv[0]);return 2;}
 FILE *f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 2;}
 if(fseek(f,0,SEEK_END)){fclose(f);return 2;}
 long size=ftell(f);
 if(size<12||fseek(f,0,SEEK_SET)){fclose(f);return 2;}
 unsigned char *raw=(unsigned char*)malloc((size_t)size);
 if(!raw){fclose(f);return 2;}
 if(fread(raw,1u,(size_t)size,f)!=(size_t)size){free(raw);fclose(f);return 2;}
 fclose(f);
 errno=0;char *end=NULL;
 unsigned long long at=strtoull(argv[2],&end,0);
 if(errno||!end||*end!='\0'||at>(unsigned long long)((size_t)size-12u)){
  fprintf(stderr,"invalid source offset\n");free(raw);return 2;
 }
 size_t pos=(size_t)at,packed_n=(size_t)be32(raw+pos),plain_n=(size_t)be32(raw+pos+4u);
 uint32_t checksum=be32(raw+pos+8u);
 if(packed_n>(size_t)size-pos-12u){free(raw);return 2;}
 unsigned char *out=NULL;
 if(unpack(raw+pos+12u,packed_n,plain_n,checksum,&out)){
  fprintf(stderr,"invalid compressed block or decompression failed\n");free(raw);return 1;
 }
 FILE *dest=fopen(argv[3],"wb");
 if(!dest){perror(argv[3]);free(out);free(raw);return 2;}
 int bad=fwrite(out,1u,plain_n,dest)!=plain_n;
 bad|=fclose(dest)!=0;
 free(out);free(raw);
 if(bad)return 2;
 printf("SWF_WM91_BLOCK_PASS offset=0x%zx packed=%zu unpacked=%zu checksum=%08" PRIx32 "\n",
        pos,packed_n,plain_n,checksum);
 return 0;
}
