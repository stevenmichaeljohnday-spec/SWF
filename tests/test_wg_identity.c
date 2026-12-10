#define _POSIX_C_SOURCE 200809L
#include "wg_identity.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
static uint8_t fixture[]={255,0,0,0,0,255,0,255};
int wf_video_load_rgba_png(const char *filename,uint8_t **pixels,int *w,int *h){
    if(!strstr(filename,".png"))return 1;
    *pixels=fixture;*w=2;*h=1;return 0;
}
int main(void){
    assert(!strcmp(wg_identity_name(0),"STING'S SQUADRON"));
    assert(!strcmp(wg_identity_name(1),"DANGEROUS ALLIANCE"));
    assert(wg_identity_logo(0)&&wg_identity_logo(1));
    uint32_t pixels[400];for(int i=0;i<400;i++)pixels[i]=0xff202020u;
    assert(wg_identity_draw_logo(pixels,20*4,20,20,0,10,3,2,1)==1);
    assert(pixels[3*20+9]==0xff202020u);
    assert(pixels[3*20+10]==0xff00ff00u);
    setenv("WF_WG_TEAM_A","CUSTOM FIVE",1);
    assert(!strcmp(wg_identity_name(0),"CUSTOM FIVE"));
    assert(wg_identity_logo(0)==NULL);
    assert(wg_identity_draw_logo(pixels,20*4,20,20,0,10,3,2,1)==0);
    assert(wg_identity_draw_logo(pixels,20*4,20,20,-1,10,3,2,1)==0);
    assert(wg_identity_draw_logo(pixels,20*4,20,20,1,10,3,2,1)==1);
    puts("CP356 team identity policy and transparent overlay: PASS");return 0;
}
