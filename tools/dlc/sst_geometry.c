/* CP399: header geometry probe, not a pixel decoder. */
#include "scale41.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t le32(const unsigned char *b) {
    return (uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);
}
static int inspect(const char *path) {
    unsigned char h[20];
    FILE *f=fopen(path,"rb");
    if(!f){fprintf(stderr,"cannot open %s\n",path);return 1;}
    if(fseek(f,0,SEEK_END)!=0){fclose(f);return 1;}
    long length=ftell(f);
    if(length<20 || fseek(f,0,SEEK_SET)!=0 || fread(h,1,20,f)!=20){
        fclose(f);fprintf(stderr,"truncated %s\n",path);return 1;
    }
    fclose(f);
    if(memcmp(h,"\0tss\1\0",6)!=0){fprintf(stderr,"bad signature %s\n",path);return 1;}
    uint32_t width=le32(h+8), height=le32(h+12);
    if(!width||!height||width>8192||height>8192){
        fprintf(stderr,"invalid dimensions %s\n",path);return 1;
    }
    printf("%u,%u,%d,%d,%ld,%s\n",width,height,
           swf_scale41((int32_t)width),swf_scale41((int32_t)height),length,path);
    return 0;
}
int main(int argc,char **argv){
    if(argc<2){fprintf(stderr,"usage: sst_geometry file.sst [...]\n");return 2;}
    int failed=0;
    for(int i=1;i<argc;i++)failed+=inspect(argv[i]);
    return failed?1:0;
}
