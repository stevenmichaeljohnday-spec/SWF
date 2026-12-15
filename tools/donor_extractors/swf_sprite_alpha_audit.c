/* Clang/libpng quality gate for original-resolution RGBA donor sprites.
 * Build: clang -O2 -Wall -Wextra -Werror swf_sprite_alpha_audit.c -o swf_sprite_alpha_audit $(pkg-config --cflags --libs libpng)
 */
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <setjmp.h>

static int check(const char *name) {
    FILE *f=fopen(name,"rb");
    if(!f) { perror(name); return 1; }
    png_byte sig[8];
    if(fread(sig,1,8,f)!=8 || png_sig_cmp(sig,0,8)) {
        fprintf(stderr,"FAIL invalid PNG %s\n",name);fclose(f);return 1;
    }
    png_structp p=png_create_read_struct(PNG_LIBPNG_VER_STRING,NULL,NULL,NULL);
    if(!p){fclose(f);return 1;}
    png_infop info=png_create_info_struct(p);
    if(!info){png_destroy_read_struct(&p,NULL,NULL);fclose(f);return 1;}
    if(setjmp(png_jmpbuf(p))) {
        fprintf(stderr,"FAIL decode %s\n",name);
        png_destroy_read_struct(&p,&info,NULL);fclose(f);return 1;
    }
    png_init_io(p,f);png_set_sig_bytes(p,8);png_read_info(p,info);
    png_uint_32 w=png_get_image_width(p,info),h=png_get_image_height(p,info);
    int col=png_get_color_type(p,info),bits=png_get_bit_depth(p,info);
    if(col!=PNG_COLOR_TYPE_RGBA||bits!=8||w==0||h==0||w>256||h>256) {
        fprintf(stderr,"FAIL native RGBA format %s\n",name);
        png_destroy_read_struct(&p,&info,NULL);fclose(f);return 1;
    }
    png_read_update_info(p,info);
    png_size_t stride=png_get_rowbytes(p,info);
    png_bytep bytes=malloc(stride*h);
    png_bytep *rows=malloc(sizeof(png_bytep)*h);
    if(!bytes||!rows) {
        free(bytes);free(rows);png_destroy_read_struct(&p,&info,NULL);fclose(f);return 1;
    }
    for(png_uint_32 y=0;y<h;y++)rows[y]=bytes+y*stride;
    png_read_image(p,rows);
    uint64_t opaque=0,transparent=0,partial=0,grey=0;
    for(png_uint_32 y=0;y<h;y++)for(png_uint_32 x=0;x<w;x++) {
        png_bytep px=rows[y]+4*x;
        if(px[3]==255){opaque++;if(px[0]==102&&px[1]==102&&px[2]==102)grey++;}
        else if(px[3]==0)transparent++;
        else partial++;
    }
    int fail=(opaque==0||transparent==0||partial!=0||grey!=0);
    printf("%s %s: %ux%u opaque=%llu transparent=%llu partial=%llu viewer_grey=%llu\n",
        fail?"REVIEW":"PASS",name,w,h,
        (unsigned long long)opaque,(unsigned long long)transparent,
        (unsigned long long)partial,(unsigned long long)grey);
    free(bytes);free(rows);png_destroy_read_struct(&p,&info,NULL);fclose(f);
    return fail;
}
int main(int argc,char **argv) {
    if(argc<2){fprintf(stderr,"Usage: %s sprite.png [sprite2.png ...]\n",argv[0]);return 2;}
    int failures=0;for(int i=1;i<argc;i++)failures+=check(argv[i]);
    return failures?1:0;
}
