/* CP499 source-frame-zero room renderer, no full gameplay state claims.
   Native source pixels, depth-ordered sprite packets, in-memory RGBA output.
   SDL2 software window path is optional (use --display to show frame).
   Defensive bounds and overflow checks make source bundles testable. */
#include <SDL.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static int get32(FILE *f,uint32_t *out){
 unsigned char b[4];if(fread(b,1,4,f)!=4)return 0;
 *out=(uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);return 1;
}
static uint8_t blend_nearest(uint32_t n,uint32_t d){return (uint8_t)((n+d/2U)/d);}
/* Pixel formula for unpremultiplied RGBA; transparent destination optimized. */
static void over(uint8_t *dst,const uint8_t *src){
 uint32_t sa=src[3],da=dst[3];
 if(sa==0U)return;
 if(sa==255U||da==0U){memcpy(dst,src,4U);return;}
 uint32_t rem=255U-sa;
 uint32_t oa_num=sa*255U+da*rem;
 uint32_t oa=(oa_num+127U)/255U;
 for(int i=0;i<3;i++){
   uint32_t num=(uint32_t)src[i]*sa*255U+(uint32_t)dst[i]*da*rem;
   dst[i]=blend_nearest(num,oa_num);
 }
 dst[3]=(uint8_t)oa;
}
static int draw(uint8_t *canvas,uint32_t width,uint32_t height,int32_t x,int32_t y,uint32_t sw,uint32_t sh,const uint8_t *pix){
 for(uint32_t row=0;row<sh;row++){
  int64_t yy=(int64_t)y+(int64_t)row;
  if(yy<0||yy>=height)continue;
  for(uint32_t col=0;col<sw;col++){
   int64_t xx=(int64_t)x+(int64_t)col;
   if(xx<0||xx>=width)continue;
   size_t dst=((size_t)yy*width+(size_t)xx)*4U;
   size_t src=((size_t)row*sw+col)*4U;
   over(canvas+dst,pix+src);
  }
 }
 return 1;
}
int main(int argc,char **argv){
 if(argc<3||argc>4){fprintf(stderr,"Usage: %s input.swf499 output.rgba [--display]\n",argv[0]);return 2;}
 int display=(argc==4&&!strcmp(argv[3],"--display"));
 if(argc==4&&!display)return 2;
 FILE *fp=fopen(argv[1],"rb");if(!fp){perror(argv[1]);return 2;}
 char magic[8];uint32_t width=0,height=0,n=0;
 if(fread(magic,1,8,fp)!=8||memcmp(magic,"SWF499P1",8)||!get32(fp,&width)||!get32(fp,&height)||!get32(fp,&n)||width==0||height==0||width>4096||height>4096||n>100000){fprintf(stderr,"invalid CP499 header\n");fclose(fp);return 2;}
 size_t pixels=(size_t)width*height*4U;
 uint8_t *canvas=calloc(pixels,1);if(!canvas){fclose(fp);return 2;}
 uint32_t done=0;int ok=1;
 for(uint32_t i=0;i<n&&ok;i++){
  uint32_t ux=0,uy=0,sw=0,sh=0,bytes=0;
  if(!get32(fp,&ux)||!get32(fp,&uy)||!get32(fp,&sw)||!get32(fp,&sh)||!get32(fp,&bytes)||sw==0||sh==0||sw>8192||sh>8192||(uint64_t)sw*sh*4U!=bytes||bytes>268435456U){ok=0;break;}
  uint8_t *sprite=malloc((size_t)bytes);if(!sprite||fread(sprite,1,bytes,fp)!=bytes){free(sprite);ok=0;break;}
  draw(canvas,width,height,(int32_t)ux,(int32_t)uy,sw,sh,sprite);
  free(sprite);done++;
 }
 if(fgetc(fp)!=EOF)ok=0;
 fclose(fp);
 if(!ok){fprintf(stderr,"packet integrity failed at record %u\n",done);free(canvas);return 1;}
 FILE *out=fopen(argv[2],"wb");
 if(!out||fwrite(canvas,1,pixels,out)!=pixels){perror("output");if(out)fclose(out);free(canvas);return 1;}
 if(fclose(out)){perror("close output");free(canvas);return 1;}
 if(display){
  if(SDL_Init(SDL_INIT_VIDEO)!=0){fprintf(stderr,"SDL init: %s\n",SDL_GetError());free(canvas);return 1;}
  SDL_Window *win=SDL_CreateWindow("SWF CP499 Native donor frame (not arcade certification)",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,(int)width,(int)height,SDL_WINDOW_SHOWN);
  if(!win){fprintf(stderr,"SDL window: %s\n",SDL_GetError());SDL_Quit();free(canvas);return 1;}
  SDL_Renderer *r=SDL_CreateRenderer(win,-1,SDL_RENDERER_SOFTWARE);
  SDL_Surface *surface=SDL_CreateRGBSurfaceWithFormatFrom(canvas,(int)width,(int)height,32,(int)width*4,SDL_PIXELFORMAT_RGBA32);
  SDL_Texture *tex=surface&&r?SDL_CreateTextureFromSurface(r,surface):NULL;
  if(!tex){fprintf(stderr,"SDL texture: %s\n",SDL_GetError());ok=0;}
  else if(SDL_RenderClear(r)!=0||SDL_RenderCopy(r,tex,NULL,NULL)!=0){ok=0;}
  else {SDL_RenderPresent(r);SDL_PumpEvents();}
  if(tex)SDL_DestroyTexture(tex);
  if(surface)SDL_FreeSurface(surface);
  if(r)SDL_DestroyRenderer(r);
  SDL_DestroyWindow(win);SDL_Quit();
 }
 free(canvas);
 if(!ok)return 1;
 printf("SWF_CP499_NATIVE_SDL_PASS records=%u dimensions=%ux%u\n",done,width,height);
 return 0;
}
