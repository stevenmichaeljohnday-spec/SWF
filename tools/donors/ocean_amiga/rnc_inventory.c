/* RNC1 metadata scanner: structurally valid chunks, packed CRC16.
 * Build: clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic rnc_inventory.c -o rnc_inventory
 * This scans original disk images supplied locally; do not add game files to GitHub.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
static uint32_t be32(const unsigned char *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}
static uint16_t be16(const unsigned char *p) {
    return (uint16_t)((uint16_t)p[0] << 8 | (uint16_t)p[1]);
}
static uint16_t rnc_crc(const unsigned char *p, size_t n) {
    uint16_t crc=0;
    for(size_t i=0;i<n;++i) {
        crc=(uint16_t)(crc ^ (uint16_t)p[i]);
        for(int j=0;j<8;++j)
            crc=(uint16_t)((crc>>1) ^ ((crc & 1u) ? 0xA001u : 0u));
    }
    return crc;
}
int main(int argc,char **argv) {
    if(argc<2) {fprintf(stderr,"usage: %s Disk.1 [Disk.2 ...]\n",argv[0]);return 2;}
    printf("disk,offset,packed_size,unpacked_size,packed_crc_ok\n");
    size_t total=0,verified=0;
    for(int ai=1;ai<argc;++ai) {
        FILE *f=fopen(argv[ai],"rb");
        if(!f) {perror(argv[ai]);return 2;}
        if(fseek(f,0,SEEK_END)!=0) {fclose(f);return 2;}
        long len=ftell(f);
        if(len<0 || fseek(f,0,SEEK_SET)!=0) {fclose(f);return 2;}
        unsigned char *buf=malloc((size_t)len);
        if(!buf) {fclose(f);return 2;}
        size_t got=fread(buf,1,(size_t)len,f);fclose(f);
        if(got!=(size_t)len) {free(buf);return 2;}
        for(size_t i=0;i+18<=got;++i) {
            if(memcmp(buf+i,"RNC\x01",4)!=0) continue;
            uint32_t plain=be32(buf+i+4),packed=be32(buf+i+8);
            if(plain<32u || plain>4000000u || packed<16u ||
               (size_t)packed>got-i-18u) continue;
            ++total;
            unsigned good=rnc_crc(buf+i+18u,packed)==be16(buf+i+14u);
            verified+=good;
            printf("%s,0x%zx,%" PRIu32 ",%" PRIu32 ",%u\n",
                   argv[ai],i,packed,plain,good);
            i+=3;
        }
        free(buf);
    }
    fprintf(stderr,"structural chunks=%zu packed-CRC-valid=%zu\n",total,verified);
    return total==verified ? 0 : 1;
}
