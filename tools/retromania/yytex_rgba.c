/* Read-only decoder of the GameMaker YYG-QOI variation inside BZ2 .yytex files.
 * Writes raw RGBA only. Donor pixels, binaries and atlases must never enter Git.
 * clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic yytex_rgba.c -lbz2 -o yytex_rgba
 */
#include <bzlib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INPUT_CAP (64u*1024u*1024u)
#define UNPACK_CAP (128u*1024u*1024u)
#define PIXEL_CAP (4096u*4096u)
static uint16_t le16(const unsigned char *p){return (uint16_t)((uint16_t)p[0]|((uint16_t)p[1]<<8));}
static uint32_t le32(const unsigned char *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
typedef struct {unsigned char r,g,b,a;} pixel;
static unsigned hash(pixel p){return (unsigned)(p.r^p.g^p.b^p.a)&63u;}
static int signed_bits(unsigned val,unsigned width){
    val &= (1u<<width)-1u;
    return (val&(1u<<(width-1))) ? (int)val-(int)(1u<<width) : (int)val;
}
static int decode(const unsigned char *src,size_t bytes,uint16_t w,uint16_t h,unsigned char *dst){
    pixel cache[64]={{0}},px={0,0,0,255};
    size_t pos=0,loc=0,pixels=(size_t)w*h;
    while(loc<pixels){
        if(pos>=bytes)return 1;
        unsigned op=src[pos++],run=0;
        if((op&0xc0u)==0x00u){px=cache[op&63u];}
        else if((op&0xe0u)==0x40u){run=op&31u;}
        else if((op&0xe0u)==0x60u){
            if(pos>=bytes)return 1;
            run=(((op&31u)<<8)|src[pos++])+32u;
        }
        else if((op&0xc0u)==0x80u){
            px.r=(unsigned char)(px.r+signed_bits((op>>4)&3u,2));
            px.g=(unsigned char)(px.g+signed_bits((op>>2)&3u,2));
            px.b=(unsigned char)(px.b+signed_bits(op&3u,2));
        }
        else if((op&0xe0u)==0xc0u){
            if(pos>=bytes)return 1;
            unsigned v=(op<<8)|src[pos++];
            px.r=(unsigned char)(px.r+signed_bits((v>>8)&31u,5));
            px.g=(unsigned char)(px.g+signed_bits((v>>4)&15u,4));
            px.b=(unsigned char)(px.b+signed_bits(v&15u,4));
        }
        else if((op&0xf0u)==0xe0u){
            if(pos+2>bytes)return 1;
            unsigned v=(op<<16)|(src[pos]<<8)|src[pos+1];pos+=2;
            px.r=(unsigned char)(px.r+signed_bits((v>>15)&31u,5));
            px.g=(unsigned char)(px.g+signed_bits((v>>10)&31u,5));
            px.b=(unsigned char)(px.b+signed_bits((v>>5)&31u,5));
            px.a=(unsigned char)(px.a+signed_bits(v&31u,5));
        }
        else if((op&0xf0u)==0xf0u){
            unsigned needed=((op&8u)!=0)+((op&4u)!=0)+((op&2u)!=0)+((op&1u)!=0);
            if(pos+needed>bytes)return 1;
            if(op&8u)px.r=src[pos++];
            if(op&4u)px.g=src[pos++];
            if(op&2u)px.b=src[pos++];
            if(op&1u)px.a=src[pos++];
        }else return 1;
        cache[hash(px)]=px;
        if(run>=pixels-loc)return 1;
        do{
            size_t d=loc++*4u;
            dst[d]=px.r;dst[d+1]=px.g;dst[d+2]=px.b;dst[d+3]=px.a;
        }while(run--);
    }
    return 0;
}
int main(int argc,char **argv){
    if(argc!=3){fprintf(stderr,"usage: yytex_rgba INPUT.yytex OUTPUT.rgba\n");return 2;}
    FILE *f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 1;}
    if(fseek(f,0,SEEK_END)!=0){fclose(f);return 1;}
    long n=ftell(f);
    if(n<16||(unsigned long)n>INPUT_CAP||fseek(f,0,SEEK_SET)!=0){fclose(f);return 1;}
    unsigned char *in=malloc((size_t)n);if(!in){fclose(f);return 1;}
    if(fread(in,1,(size_t)n,f)!=(size_t)n){free(in);fclose(f);return 1;}fclose(f);
    if(memcmp(in,"2zoq",4)!=0||memcmp(in+12,"BZh",3)!=0){free(in);return 1;}
    uint16_t w=le16(in+4),h=le16(in+6);uint32_t unpack=le32(in+8);
    if(!w||!h||(size_t)w*h>PIXEL_CAP||unpack<12||unpack>UNPACK_CAP){free(in);return 1;}
    unsigned char *tmp=malloc(unpack);if(!tmp){free(in);return 1;}
    unsigned int actual=unpack;
    int rc=BZ2_bzBuffToBuffDecompress((char *)tmp,&actual,(char *)(in+12),(unsigned int)((size_t)n-12),0,0);
    free(in);
    if(rc!=BZ_OK||actual!=unpack||memcmp(tmp,"fioq",4)!=0||le16(tmp+4)!=w||le16(tmp+6)!=h||le32(tmp+8)!=unpack-12){free(tmp);return 1;}
    unsigned char *image=malloc((size_t)w*h*4u);if(!image){free(tmp);return 1;}
    if(decode(tmp+12,unpack-12,w,h,image)){fprintf(stderr,"malformed pixel stream\n");free(image);free(tmp);return 1;}
    free(tmp);f=fopen(argv[2],"wb");if(!f){perror(argv[2]);free(image);return 1;}
    size_t bytes=(size_t)w*h*4u;
    int ok=fwrite(image,1,bytes,f)==bytes;
    if(fclose(f)!=0)ok=0;
    free(image);
    if(!ok){fprintf(stderr,"output error\n");return 1;}
    printf("decoded %ux%u to %s\n",(unsigned)w,(unsigned)h,argv[2]);
    return 0;
}
