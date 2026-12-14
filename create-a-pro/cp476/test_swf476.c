#include "swf476_geometry.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char **argv){
 if(argc!=2)return 2;
 FILE *f=fopen(argv[1],"rb");if(!f)return 2;
 char line[2048];assert(fgets(line,sizeof line,f));int count=0;
 while(fgets(line,sizeof line,f)){
  char *v[13];int n=0;char *t=strtok(line,",");
  while(t&&n<13){v[n++]=t;t=strtok(NULL,",");}
  assert(n>=8);
  swf476_profile p={(uint32_t)strtoul(v[4],0,10),(uint32_t)strtoul(v[5],0,10),
      (uint32_t)strtoul(v[6],0,10),(uint32_t)strtoul(v[7],0,10)};
  assert(swf476_validate_profile(&p)==0);
  swf476_frame in={p.base_w,p.base_h,{25,70},{19,45},{29,40},{-1,0,30,70}},out={0};
  assert(swf476_transform(&p,&in,&out)==0);
  assert(out.width==p.target_w&&out.height==p.target_h);
  in.width=p.base_w*2;in.height=p.base_h/2;
  assert(swf476_transform(&p,&in,&out)==0);
  assert(out.width==p.target_w*2);
  assert(out.height!=p.target_h || p.base_h==1);
  count++;
 }
 fclose(f);assert(count==38);
 swf476_profile p={52,99,48,103};
 swf476_frame in={52,99,{0,0},{0,0},{0,0},{0,0,10,10}},o={.width=777};
 assert(swf476_transform(&p,&in,&o)==0);
 assert(o.width==48 && o.height==103);
 p.base_w=0;in.width=52;assert(swf476_transform(&p,&in,&o)!=0);assert(o.width==48);
 p.base_w=52;in.collision.w=-1;assert(swf476_transform(&p,&in,&o)!=0);
 puts("CP476: 38 geometry profiles + variable-frame anchor/collision transforms PASS");
 return 0;
}
