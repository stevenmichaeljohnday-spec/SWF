/* CP452 pixel-exact Superstars Treatment D actor geometry review at 320x240.
 * Diagnostic sprite staging only; this is NOT native-match gameplay footage.
 * No generative artwork, interpolation or changes to original sprite pixels. */
#include "wf1989_treatment_d.h"
#include <png.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 320
#define H 240
static uint8_t pixels[W*H*4];
static void dot(unsigned x,unsigned y,uint8_t r,uint8_t g,uint8_t b){
 if(x>=W||y>=H)return;
 uint8_t *p=pixels+((size_t)y*W+x)*4;
 p[0]=r;p[1]=g;p[2]=b;p[3]=255;
}
static int load_rgba(const char *file,uint8_t *buffer,size_t n){
 FILE *f=fopen(file,"rb");if(!f)return -1;
 size_t num=fread(buffer,1,n,f);int extra=fgetc(f);fclose(f);
 return num==n&&extra==EOF?0:-1;
}
static void blit(const uint8_t *src,int w,int h,int x0,int y0){
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  const uint8_t *p=src+((size_t)y*w+x)*4;
  if(!p[3])continue;
  int xx=x0+x,yy=y0+y;
  if((unsigned)xx>=W||(unsigned)yy>=H)continue;
  memcpy(pixels+((size_t)yy*W+xx)*4,p,4);
 }
}
static int save_png(const char *file){
 FILE *f=fopen(file,"wb");if(!f)return -1;
 png_structp p=png_create_write_struct(PNG_LIBPNG_VER_STRING,NULL,NULL,NULL);
 png_infop i=png_create_info_struct(p);if(!p||!i)return -1;
 if(setjmp(png_jmpbuf(p)))return -1;
 png_init_io(p,f);
 png_set_IHDR(p,i,W,H,8,PNG_COLOR_TYPE_RGBA,PNG_INTERLACE_NONE,
              PNG_COMPRESSION_TYPE_BASE,PNG_FILTER_TYPE_BASE);
 png_write_info(p,i);
 for(unsigned y=0;y<H;y++)png_write_row(p,pixels+(size_t)y*W*4);
 png_write_end(p,NULL);png_destroy_write_struct(&p,&i);
 fclose(f);return 0;
}
int main(int argc,char **argv){
 if(argc!=4){fputs("usage: cp452_pose hogan_A.rgba andre_A.rgba output.png\n",stderr);return 2;}
 for(unsigned y=0;y<H;y++)for(unsigned x=0;x<W;x++)dot(x,y,25,27,36);
 for(unsigned y=207;y<240;y++)for(unsigned x=0;x<W;x++)dot(x,y,34,38,50);
 for(unsigned x=0;x<W;x++){dot(x,207,91,97,126);dot(x,206,48,52,70);}
 const char *name[2]={"Hogan","Andre"};
 const int center[2]={87,228},ground=207;
 for(int actor=0;actor<2;actor++){
  const wf1989_recipe *r=wf1989_treatment_d_recipe(name[actor]);
  if(!r)return 3;
  size_t count=(size_t)r->width*r->height*4;
  uint8_t *a=malloc(count),*d=malloc(count);
  if(!a||!d||load_rgba(argv[actor+1],a,count))return 4;
  wf1989_conversion_audit audit={0};
  if(wf1989_convert(r,a,r->width,r->height,WF1989_REFERENCE_EXACT,d,count,&audit))return 5;
  int left=center[actor]-r->width/2,top=ground-r->height;
  blit(d,r->width,r->height,left,top);
  printf("%s independent frame: %dx%d, foot baseline=%d, refined=%u, exact=%016llx\n",
         name[actor],r->width,r->height,ground,audit.refined_pixels,
         (unsigned long long)wf1989_hash_rgba(d,count));
  free(a);free(d);
 }
 return save_png(argv[3])?6:0;
}
