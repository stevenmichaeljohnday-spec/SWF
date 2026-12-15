/* Pixel-for-pixel audit of original Super Famicom sprites against Mesen source frames.
 * Reference-only AJPW donor extraction. Clang/libpng; no artwork alteration.
 * Usage: ajpw_source_pixel_verify game_frame.png transparent_sprite.png x y
 */
#include <errno.h>
#include <inttypes.h>
#include <png.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct image { png_image png; png_bytep pixels; };
static void release_image(struct image *img) {
    free(img->pixels);
    img->pixels = NULL;
    png_image_free(&img->png);
}
static int read_rgba(const char *path, struct image *img) {
    memset(img,0,sizeof(*img));
    img->png.version = PNG_IMAGE_VERSION;
    if(!png_image_begin_read_from_file(&img->png,path)) {
        fprintf(stderr,"Cannot open image %s: %s\n",path,img->png.message);
        return 0;
    }
    img->png.format = PNG_FORMAT_RGBA;
    if(img->png.width > 4096U || img->png.height > 4096U) {
        fprintf(stderr,"Invalid source image dimensions\n");
        png_image_free(&img->png);
        return 0;
    }
    img->pixels = malloc(PNG_IMAGE_SIZE(img->png));
    if(!img->pixels) { png_image_free(&img->png); return 0; }
    if(!png_image_finish_read(&img->png,NULL,img->pixels,0,NULL)) {
        fprintf(stderr,"Cannot decode image %s: %s\n",path,img->png.message);
        release_image(img);
        return 0;
    }
    return 1;
}
static int parse_pos(const char *s, unsigned long *n) {
    char *end=NULL; errno=0; *n=strtoul(s,&end,10);
    return errno==0 && end!=s && *end=='\0';
}
int main(int argc, char **argv) {
    if(argc!=5) { fprintf(stderr,"Usage: %s original_game.png sprite.png x y\n",argv[0]);return 2; }
    unsigned long left=0,top=0;
    if(!parse_pos(argv[3],&left)||!parse_pos(argv[4],&top)) {fprintf(stderr,"Invalid x/y\n");return 2;}
    struct image frame={0},sprite={0};
    if(!read_rgba(argv[1],&frame))return 3;
    if(!read_rgba(argv[2],&sprite)){release_image(&frame);return 3;}
    if(frame.png.width!=256U || frame.png.height!=224U ||
       left > frame.png.width || top > frame.png.height ||
       sprite.png.width > (unsigned long)frame.png.width-left ||
       sprite.png.height > (unsigned long)frame.png.height-top){
        fprintf(stderr,"Expected 256x224 game source; sprite bounds must fit\n");
        release_image(&sprite);release_image(&frame);return 4;
    }
    uint64_t opaque=0,transparent=0,match=0,mismatch=0,partial=0;
    for(png_uint_32 y=0;y<sprite.png.height;y++) {
        for(png_uint_32 x=0;x<sprite.png.width;x++) {
            size_t i=((size_t)y*sprite.png.width+x)*4U;
            uint8_t alpha=sprite.pixels[i+3U];
            if(alpha==0U) {transparent++;continue;}
            if(alpha!=255U) {partial++;continue;}
            opaque++;
            size_t j=(((size_t)y+top)*frame.png.width+(size_t)x+left)*4U;
            if(memcmp(&sprite.pixels[i],&frame.pixels[j],3U)==0)match++;
            else mismatch++;
        }
    }
    printf("opaque=%" PRIu64 " matched=%" PRIu64 " mismatch=%" PRIu64
           " transparent=%" PRIu64 " partial_alpha=%" PRIu64 "\n",
           opaque,match,mismatch,transparent,partial);
    release_image(&sprite);release_image(&frame);
    return opaque>0 && mismatch==0 && partial==0 ? 0 : 5;
}
