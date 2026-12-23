#include "wf89_sprite_bounds.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
  unsigned char im[24*24*4];memset(im,0,sizeof im);
  wf89_rect out,hogan={1,1,10,15},andre={10,1,23,23};
  for(unsigned y=4;y<14;y++)for(unsigned x=3;x<9;x++)im[(y*24+x)*4+3]=255;
  for(unsigned y=2;y<20;y++)for(unsigned x=13;x<22;x++)im[(y*24+x)*4+3]=255;
  assert(wf89_visible_bounds(im,24,24,hogan,&out)==0);
  assert(out.x0==3&&out.x1==9&&out.y0==4&&out.y1==14);
  assert(wf89_visible_bounds(im,24,24,andre,&out)==0);
  assert(out.x0==13&&out.x1==22&&out.y0==2&&out.y1==20);
  assert(wf89_visible_bounds(im,24,24,(wf89_rect){0,0,0,5},&out)==-1);
  assert(wf89_visible_bounds(im,24,24,(wf89_rect){0,20,10,24},&out)==-2);
  assert(wf89_visible_bounds(im,24,24,hogan,NULL)==-1);
  puts("CP426_SOURCE_ACTOR_BOUNDS_CLANG_PASS");
  return 0;
}
