#include "wg_identity.h"
#include "wf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static const char *const names[2]={"STING'S SQUADRON","DANGEROUS ALLIANCE"};
static const char *const files[2]={"stings_squadron.png","dangerous_alliance.png"};
static uint8_t *logo[2];
static int logo_w[2],logo_h[2],attempt[2];
const char *wg_identity_name(int team){
    if(team<0||team>1)return "";
    const char *v=getenv(team?"WF_WG_TEAM_B":"WF_WG_TEAM_A");
    return v&&*v?v:names[team];
}
const char *wg_identity_logo(int team){
    if(team<0||team>1)return NULL;
    /* Explicit user-assigned team name is a custom identity, even if it
     * happens to equal a preset's label. Do not misrepresent its logo. */
    const char *custom=getenv(team?"WF_WG_TEAM_B":"WF_WG_TEAM_A");
    if(custom&&*custom)return NULL;
    return files[team];
}
static int load(int team){
    const char *filename=wg_identity_logo(team);
    if(!filename)return 0;
    if(attempt[team])return logo[team]!=NULL;
    attempt[team]=1;
    const char *dir=getenv("WF_WG_ART_DIR");if(!dir||!*dir)dir="data/wargames";
    char path[512];
    int n=snprintf(path,sizeof(path),"%s/%s",dir,filename);
    if(n<0||(size_t)n>=sizeof(path))return 0;
    if(wf_video_load_rgba_png(path,&logo[team],&logo_w[team],&logo_h[team]))logo[team]=NULL;
    return logo[team]!=NULL;
}
int wg_identity_draw_logo(uint32_t *pixels,int pitch,int w,int h,int team,int cx,int y,int mw,int mh){
    if(!pixels||pitch<4*w||w<=0||h<=0||mw<=0||mh<=0||team<0||team>1||!load(team))return 0;
    int sw=logo_w[team],sh=logo_h[team];
    if(sw<=0||sh<=0||sw>4096||sh>4096)return 0;
    int dw=sw,dh=sh;
    if(dw>mw){dh=(int)((int64_t)dh*mw/dw);dw=mw;}
    if(dh>mh){dw=(int)((int64_t)dw*mh/dh);dh=mh;}
    if(dw<1||dh<1)return 0;
    const int startx=cx-dw/2;
    for(int yy=0;yy<dh;yy++)for(int xx=0;xx<dw;xx++){
        int px=startx+xx,py=y+yy;
        if(px<0||px>=w||py<0||py>=h)continue;
        const uint8_t *s=logo[team]+4*((size_t)(yy*sh/dh)*sw+(size_t)(xx*sw/dw));
        unsigned a=s[3];if(!a)continue;
        uint32_t *dst=&pixels[(size_t)py*(pitch/4)+px];
        if(a==255){*dst=0xff000000u|((uint32_t)s[0]<<16)|((uint32_t)s[1]<<8)|s[2];continue;}
        uint32_t old=*dst;
        unsigned r=((unsigned)s[0]*a+((old>>16)&255u)*(255u-a)+127u)/255u;
        unsigned g=((unsigned)s[1]*a+((old>>8)&255u)*(255u-a)+127u)/255u;
        unsigned b=((unsigned)s[2]*a+(old&255u)*(255u-a)+127u)/255u;
        *dst=0xff000000u|(r<<16)|(g<<8)|b;
    }
    return 1;
}
