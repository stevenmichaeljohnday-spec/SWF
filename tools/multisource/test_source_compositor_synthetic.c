#include "wf_source_compositor.h"
#include <png.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/stat.h>
#include <errno.h>
#define W 320u
#define H 240u
static uint32_t screen[W*H];
static int write_png(const char *filename,unsigned w,unsigned h) {
 png_image img={0};img.version=PNG_IMAGE_VERSION;
 img.width=w;img.height=h;img.format=PNG_FORMAT_RGBA;
 if(w==0||h==0||w>2048||h>2048)return 0;
 size_t bytes=(size_t)w*h*4u;
 unsigned char *p=malloc(bytes);
 if(!p)return 0;
 for(size_t i=0;i<bytes;i+=4) {p[i]=200;p[i+1]=50;p[i+2]=100;p[i+3]=128;}
 int ok=png_image_write_to_file(&img,filename,0,p,0,NULL);
 free(p);return ok;
}
int main(int argc,char **argv) {
 if(argc!=3)return 2;
 wf_sa_library l={0};assert(wf_sa_load(argv[1],&l)==WF_SA_OK);
 assert(l.actors==2&&l.clips==4);
 const char *root=argv[2];
 assert(mkdir(root,0700)==0 || errno==EEXIST);
 for(unsigned a=0;a<l.actors;a++)for(unsigned s=0;s<l.sprites_per_actor;s++) {
  const wf_sa_sprite *sprite=&l.sprite[(size_t)a*l.sprites_per_actor+s];
  if(sprite->flags&1u)continue;
  char path[1024];
  assert(snprintf(path,sizeof path,"%s/%s.png",root,sprite->key)<(int)sizeof path);
  assert(write_png(path,sprite->width41,sprite->height41));
 }
 for(size_t i=0;i<W*H;i++)screen[i]=0x112233;
 wf_sc_draw_result result={0};
 wf_sc_draw_request req={0,0,0,100,100,0};
 assert(wf_sc_probe(&l,root,&req,W,H)==WF_SC_OK);
 assert(wf_sc_draw(&l,root,&req,screen,W,H,W,&result)==WF_SC_OK);
 assert(result.drawn_pixels>0&&result.width==41&&result.height==50);
 assert(screen[(size_t)result.y*W+result.x]==0x6d2a4c); /* alpha rounded */
 assert(wf_sc_draw(&l,root,&(wf_sc_draw_request){0,1,1,100,100,0},screen,W,H,W,&result)==WF_SC_PLACEHOLDER);
 req.flip_x=1;
 assert(wf_sc_draw(&l,root,&req,screen,W,H,W,&result)==WF_SC_OK);
 req.screen_x=-1000;req.screen_y=-1000;
 assert(wf_sc_probe(&l,root,&req,W,H)==WF_SC_UNAVAILABLE);
 assert(wf_sc_draw(&l,root,&req,screen,W,H,W,&result)==WF_SC_OK);
 assert(result.drawn_pixels==0);
 req.screen_x=100;req.screen_y=100;
 assert(wf_sc_probe(&l,"/nonexistent/fixtures",&req,W,H)==WF_SC_UNAVAILABLE);
 assert(wf_sc_draw(&l,"/nonexistent/fixtures",&req,screen,W,H,W,&result)==WF_SC_UNAVAILABLE);
 wf_sc_cache_reset();wf_sa_destroy(&l);
 puts("PASS CP444 original-source PNG fallback, clipping, alpha, 2-actor independent playback, placeholder veto");
 return 0;
}
