/* CP500 native host proof: two room transitions, movable actor and SDL2
 * texture presentation. Does not hook protected arcade engine loops. */
#include "swf500_scene.h"
#include <SDL.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static int parseint(const char *arg,int *out) {
    char *end=NULL;long v=strtol(arg,&end,10);
    if(end==arg||*end!='\0'||v<INT_MIN||v>INT_MAX)return 0;
    *out=(int)v;return 1;
}
static int write_file(const char *path,const uint8_t *buf,size_t n){
    FILE *fp=fopen(path,"wb");if(!fp)return 0;
    int ok=fwrite(buf,1,n,fp)==n; if(fclose(fp)!=0)ok=0;return ok;
}
static int present(SDL_Renderer *renderer,const uint8_t *buf,int w,int h) {
    SDL_Surface *sur=SDL_CreateRGBSurfaceWithFormatFrom((void *)buf,w,h,32,w*4,SDL_PIXELFORMAT_RGBA32);
    if(!sur)return 0;
    SDL_Texture *tex=SDL_CreateTextureFromSurface(renderer,sur);
    SDL_FreeSurface(sur);
    if(!tex)return 0;
    int ok=SDL_RenderClear(renderer)==0 && SDL_RenderCopy(renderer,tex,NULL,NULL)==0;
    if(ok){SDL_RenderPresent(renderer);SDL_PumpEvents();}
    SDL_DestroyTexture(tex);return ok;
}
int main(int argc,char **argv) {
    if(argc!=4&&argc!=11){
        fprintf(stderr,"Usage: %s first.swf500 second.swf500 output_prefix [actor.rgba width height x y depth dx]\n",argv[0]);return 2;
    }
    swf500_runtime rt;swf500_runtime_init(&rt);swf500_runtime_enable(&rt,1);
    if(swf500_runtime_stage(&rt,argv[1])!=1||swf500_runtime_commit(&rt)!=1){
        fprintf(stderr,"failed to load first scene\n");swf500_runtime_clear(&rt);return 2;
    }
    uint32_t w=swf500_scene_width(rt.active),h=swf500_scene_height(rt.active);
    if(w>4096||h>4096){swf500_runtime_clear(&rt);return 2;}
    size_t sz=(size_t)w*h*4U;
    uint8_t *pix=malloc(sz);if(!pix){swf500_runtime_clear(&rt);return 2;}
    swf500_actor actor={0};uint8_t *sprite=NULL;size_t count=0;
    int dx=0;
    if(argc==11){
        int aw=0,ah=0,x=0,y=0,depth=0;
        if(!parseint(argv[5],&aw)||!parseint(argv[6],&ah)||!parseint(argv[7],&x)||
           !parseint(argv[8],&y)||!parseint(argv[9],&depth)||!parseint(argv[10],&dx)||
           aw<=0||ah<=0||aw>4096||ah>4096){free(pix);swf500_runtime_clear(&rt);return 2;}
        /* One tick of movement in X for the second scene. Y is unchanged. */
        FILE *in=fopen(argv[4],"rb");size_t count_bytes=(size_t)aw*(size_t)ah*4U;
        sprite=malloc(count_bytes);if(!in||!sprite||fread(sprite,1,count_bytes,in)!=count_bytes||fgetc(in)!=EOF){
            if(in)fclose(in);free(sprite);free(pix);swf500_runtime_clear(&rt);return 2;
        }
        fclose(in);actor.id=1;actor.rgba=sprite;actor.width=(uint32_t)aw;
        actor.height=(uint32_t)ah;actor.depth=depth;actor.x=x;actor.y=y;actor.visible=1;
        count=1;
    }
    SDL_Window *win=NULL;SDL_Renderer *renderer=NULL;
    if(SDL_Init(SDL_INIT_VIDEO)!=0){fprintf(stderr,"SDL: %s\n",SDL_GetError());goto failed;}
    win=SDL_CreateWindow("SWF CP500 source scene host (no arcade claims)",0,0,(int)w,(int)h,SDL_WINDOW_HIDDEN);
    if(!win)goto failed;
    renderer=SDL_CreateRenderer(win,-1,SDL_RENDERER_SOFTWARE);
    if(!renderer)goto failed;
    for(int frame=0;frame<2;frame++){
        if(frame){
            if(swf500_runtime_stage(&rt,argv[2])!=1||swf500_runtime_commit(&rt)!=1||
                swf500_scene_width(rt.active)!=w||swf500_scene_height(rt.active)!=h)goto failed;
            /* Validate x update without signed overflow. */
            int64_t xx=(int64_t)actor.x+dx;
            if(xx<INT_MIN||xx>INT_MAX)goto failed;
            actor.x=(int32_t)xx;
        }
        if(swf500_runtime_render(&rt,&actor,count,pix,sz)!=1||
           !present(renderer,pix,(int)w,(int)h))goto failed;
        char path[1024];int k=snprintf(path,sizeof path,"%s_frame%d.rgba",argv[3],frame);
        if(k<0||(size_t)k>=sizeof path||!write_file(path,pix,sz))goto failed;
    }
    SDL_DestroyRenderer(renderer);SDL_DestroyWindow(win);SDL_Quit();
    free(sprite);free(pix);swf500_runtime_clear(&rt);
    printf("SWF_CP500_NATIVE_HOST_PASS staged-scenes=2 transitions=1 actor=%zu SDL2=1\n",count);
    return 0;
failed:
    fprintf(stderr,"CP500 SDL native host error: %s\n",SDL_GetError());
    if(renderer)SDL_DestroyRenderer(renderer);if(win)SDL_DestroyWindow(win);
    SDL_Quit();free(sprite);free(pix);swf500_runtime_clear(&rt);return 1;
}
