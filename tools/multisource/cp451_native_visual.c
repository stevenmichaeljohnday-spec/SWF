#include "wf1989_treatment_d.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define W 1056
#define H 520
static uint8_t canvas[W*H*4];
static void fill(int x,int y,int w,int h,uint8_t r,uint8_t g,uint8_t b){
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   if((unsigned)(x+i)>=W||(unsigned)(y+j)>=H)continue;
   uint8_t *p=&canvas[((size_t)(y+j)*W+x+i)*4];p[0]=r;p[1]=g;p[2]=b;p[3]=255;
 }
}
static int load(const char *path,uint8_t *out,size_t n){
 FILE *f=fopen(path,"rb");if(!f)return -1;
 size_t len=fread(out,1,n,f);int c=fgetc(f);fclose(f);
 return len==n&&c==EOF?0:-1;
}
static void blit(const uint8_t *pix,int w,int h,int dx,int dy,int zoom){
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  const uint8_t *src=&pix[((size_t)y*w+x)*4];if(!src[3])continue;
  for(int by=0;by<zoom;by++)for(int bx=0;bx<zoom;bx++){
   int xx=dx+x*zoom+bx,yy=dy+y*zoom+by;
   if((unsigned)xx>=W||(unsigned)yy>=H)continue;
   uint8_t *dst=&canvas[((size_t)yy*W+xx)*4];memcpy(dst,src,4);
  }
 }
}
int main(int argc,char **argv){
 if(argc!=4){fputs("usage: cp451_native_visual Hogan_A.rgba Andre_A.rgba output.png\n",stderr);return 2;}
 fill(0,0,W,H,25,27,36);
 const char *name[2]={"Hogan","Andre"};const int pos[2][2]={{28,273},{540,779}};
 for(int actor=0;actor<2;actor++){
  const wf1989_recipe *r=wf1989_treatment_d_recipe(name[actor]);
  size_t n=(size_t)r->width*r->height*4;
  uint8_t *a=malloc(n),*d=malloc(n);
  if(!a||!d||load(argv[actor+1],a,n))return 3;
  wf1989_conversion_audit audit;
  if(wf1989_convert(r,a,r->width,r->height,WF1989_REFERENCE_EXACT,d,n,&audit))return 4;
  for(int pass=0;pass<2;pass++)blit(pass?d:a,r->width,r->height,pos[actor][pass],25,4);
  printf("%s Treatment D native C render: pixels=%u refined=%u approvedHash=%016llx\n",name[actor],audit.palette_pixels,audit.refined_pixels,(unsigned long long)wf1989_hash_rgba(d,n));
  free(a);free(d);
 }
 FILE *fp=fopen(argv[3],"wb");if(!fp)return 5;
 png_structp png=png_create_write_struct(PNG_LIBPNG_VER_STRING,NULL,NULL,NULL);
 png_infop info=png_create_info_struct(png);if(!png||!info)return 6;
 if(setjmp(png_jmpbuf(png)))return 7;
 png_init_io(png,fp);png_set_IHDR(png,info,W,H,8,PNG_COLOR_TYPE_RGBA,PNG_INTERLACE_NONE,PNG_COMPRESSION_TYPE_BASE,PNG_FILTER_TYPE_BASE);
 png_write_info(png,info);
 for(unsigned y=0;y<H;y++)png_write_row(png,canvas+(size_t)y*W*4);
 png_write_end(png,NULL);png_destroy_write_struct(&png,&info);fclose(fp);return 0;
}
