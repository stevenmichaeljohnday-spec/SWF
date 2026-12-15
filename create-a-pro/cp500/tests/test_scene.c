#include "swf500_scene.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void word(FILE *fp,uint32_t a){uint8_t b[4]={(uint8_t)a,(uint8_t)(a>>8),(uint8_t)(a>>16),(uint8_t)(a>>24)};assert(fwrite(b,1,4,fp)==4);}
static void layer(FILE *f,int32_t depth,int32_t x,uint32_t w,uint32_t h,const uint8_t *pix,uint32_t visible){
 word(f,(uint32_t)depth);word(f,(uint32_t)x);word(f,0);word(f,w);word(f,h);word(f,w*h*4U);word(f,visible);
 assert(fwrite(pix,1,(size_t)w*h*4U,f)==(size_t)w*h*4U);
}
static void fixture(const char *path,int variant,int corrupt){
 FILE *fp=fopen(path,"wb");assert(fp);
 const uint8_t red[8]={255,0,0,255,255,0,0,255},blue[4]={0,0,255,255},white[8]={255,255,255,255,255,255,255,255};
 assert(fwrite("SWF500P1",1,8,fp)==8);word(fp,2);word(fp,1);word(fp,variant==0?2:1);
 if(variant==0){layer(fp,10,0,2,1,red,1);layer(fp,-10,0,1,1,blue,1);}
 else{layer(fp,10,0,2,1,white,1);}
 if(corrupt)assert(fputc(77,fp)!=EOF);
 assert(fclose(fp)==0);
}
int main(void){
 fixture("/tmp/swf500_scene_a.swf500",0,0);
 fixture("/tmp/swf500_scene_b.swf500",1,0);
 fixture("/tmp/swf500_scene_bad.swf500",0,1);
 swf500_runtime r;swf500_runtime_init(&r);
 uint8_t out[8]={91,91,91,91,91,91,91,91};
 assert(swf500_runtime_stage(&r,"/tmp/swf500_scene_a.swf500")==1);
 assert(swf500_runtime_render(&r,NULL,0,out,8)==0);assert(out[0]==91);
 assert(swf500_runtime_commit(&r)==1 && r.generation==1);
 assert(swf500_scene_layers(r.active)==2);
 assert(swf500_runtime_render(&r,NULL,0,out,8)==0);
 swf500_runtime_enable(&r,1);
 uint8_t green[4]={0,255,0,255};
 swf500_actor a={.id=17,.x=0,.y=0,.depth=0,.width=1,.height=1,.rgba=green,.visible=1};
 assert(swf500_runtime_render(&r,&a,1,out,8)==1);
 assert(memcmp(out,(uint8_t[]){0,0,255,255,255,0,0,255},8)==0); /* blue occludes green */
 a.x=1;assert(swf500_runtime_render(&r,&a,1,out,8)==1);
 assert(memcmp(out,(uint8_t[]){0,0,255,255,0,255,0,255},8)==0);
 a.visible=0;assert(swf500_runtime_render(&r,&a,1,out,8)==1);
 assert(memcmp(out,(uint8_t[]){0,0,255,255,255,0,0,255},8)==0);
 a.visible=1;a.width=9000;out[0]=123;
 assert(swf500_runtime_render(&r,&a,1,out,8)==-1&&out[0]==123);
 a.width=1;assert(swf500_runtime_render(&r,&a,1,out,7)==-1&&out[0]==123);
 assert(swf500_runtime_stage(&r,"/tmp/swf500_scene_bad.swf500")==-1);
 assert(r.generation==1 && swf500_scene_layers(r.active)==2);
 assert(swf500_runtime_stage(&r,"/tmp/swf500_scene_b.swf500")==1);
 assert(swf500_scene_layers(r.active)==2); /* still first scene until commit */
 swf500_runtime_abort(&r);assert(swf500_runtime_commit(&r)==-1);
 assert(swf500_runtime_stage(&r,"/tmp/swf500_scene_b.swf500")==1);
 assert(swf500_runtime_commit(&r)==1 && r.generation==2);
 assert(swf500_scene_layers(r.active)==1);
 a.x=0;assert(swf500_runtime_render(&r,&a,1,out,8)==1);
 assert(memcmp(out,(uint8_t[]){0,255,0,255,255,255,255,255},8)==0);
 swf500_runtime_clear(&r);remove("/tmp/swf500_scene_a.swf500");remove("/tmp/swf500_scene_b.swf500");remove("/tmp/swf500_scene_bad.swf500");
 puts("SWF_CP500_SCENE_CONTROLLER_PASS: actor occlusion, movement, visibility, malformed packet rollback, staged transition, disabled pass-through");return 0;
}
