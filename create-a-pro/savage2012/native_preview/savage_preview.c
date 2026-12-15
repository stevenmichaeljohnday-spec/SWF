/* CP403 opt-in, debug-only playback/render smoke adapter. Reads a single
 * local original SST->PAM frame. Does not replace the gameplay renderer. */
#include "savage_player.h"
#include "savage_pixels.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static swf_savage_pixels image;
static savage_player player;
static int loaded;
/* The world-space character anchoring/camera model is NOT inferred here:
   for a debug-only native-render preview we place the source pose at a
   caller-independent screen floor position. Not a native match certification. */
void swf_savage_native_debug_overlay(uint32_t *pixels, int width, int height) {
    const char *path=getenv("SWF_SAVAGE_PREVIEW_PAM");
    if(!path || !*path || !pixels || width<=0 || height<=0) return;
    if(loaded==-1) return;
    if(!loaded) {
        savage_draw_command c;
        FILE *f=fopen(path,"rb");
        if(!f) {fprintf(stderr,"CP403 preview: source PAM missing\n");loaded=-1;return;}
        if(savage_player_bind(&player,7,8502,1)!=SAVAGE_PLAYER_OK ||
           savage_player_set_track(&player,7,8502,1,0,true)!=SAVAGE_PLAYER_OK ||
           savage_player_preview_draw(&player,7,8502,1,width/2,height-45,&c)!=SAVAGE_PLAYER_OK ||
           swf_savage_pixels_load(f,&c,&image)!=SWF_SAVAGE_PIX_OK) {
            fprintf(stderr,"CP403 preview: rejected invalid source pixel data\n");
            fclose(f);loaded=-1;return;
        }
        fclose(f);loaded=1;
        fprintf(stderr,"CP403 original Savage debug pose loaded %u x %u; draw 41/100\n",
            (unsigned)image.width,(unsigned)image.height);
    }
    savage_draw_command c;
    if(savage_player_preview_draw(&player,7,8502,1,width/2,height-45,&c)!=SAVAGE_PLAYER_OK ||
       swf_savage_pixels_blit(&image,&c,pixels,(uint32_t)width,(uint32_t)height,
           (size_t)width*(size_t)height)!=SWF_SAVAGE_PIX_OK)
        fprintf(stderr,"CP403 preview: refused debug pose draw\n");
}
