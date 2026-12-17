#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <png.h>
#include "wf.h"
#include "tbl.h"
#include "live.h"
#include "swf_factory_rgba.h"
extern int swf_step_mixed_singles(eng_state *,const swf_match *);
static eng_state st;
static swf_registry reg;
static unsigned poses[32768];
static int resolve(int id,unsigned pose,swf_pose *out) {
    const swf_record *d=swf_find(&reg,id);
    if(!d || pose!=0)return 0;
    *out=d->poses[0];return 1;
}
static void save_frame(const char *path,const uint32_t *pixels) {
    static uint8_t bytes[320*240*4];
    for(unsigned i=0;i<320*240;i++) {
        bytes[4*i]=pixels[i]>>16;bytes[4*i+1]=pixels[i]>>8;bytes[4*i+2]=pixels[i];bytes[4*i+3]=255;
    }
    png_image im={0};im.version=PNG_IMAGE_VERSION;im.width=320;im.height=240;im.format=PNG_FORMAT_RGBA;
    assert(png_image_write_to_file(&im,path,0,bytes,0,NULL));
}
int main(int argc,char **argv) {
    assert(argc==5 || argc==6);
    const int reverse=argc==6 && !strcmp(argv[5],"reverse");
    assert(!eng_render_init("rom",0)); assert(!tbl_load_pak("build/base.pak"));
    eng_init(&st);
    eng_obj hogan=st.obj[0]; assert(hogan.wrestler==0);
    swf_factory_rgba art={0}; assert(!swf_factory_rgba_load(argv[1],&art));
    swf_rgba_image im={art.w,art.h,art.rgba,26,80}; swf_pose pose={.rgba=&im};
    const uint16_t timing[]={1},moves[]={0};
    swf_record d={UINT64_C(0x5357460000000001),1,1,1800,118000,36,8,150,4,27,44,5,&pose,1,timing,moves,1,1,2,3,4};
    int id; assert(!swf_register(&reg,&d,&id));
    memset(st.obj,0,sizeof st.obj); memset(st.fx,0,sizeof st.fx); memset(st.wpn,0,sizeof st.wpn); st.ref.active=0; st.ann.active=0;
    assert(swf_admit(&reg,id,st.obj+2,640,336,1));
    st.obj[0]=hogan; eng_obj *h=st.obj,*b=st.obj+2;
    h->cpu=0;h->input=0;h->role=RF_LEGAL|RF_PAD;h->driver=0;h->partner=h->teammate=-1;h->opp=2;h->x=600*65536;h->y=336*65536;h->state=ST_STAND;
    b->role|=RF_LEGAL;b->cpu=1;b->opp=0;
    swf_match match={0};match.actors[2]=(swf_actor){id,27,32,36,8,44,5,300,0,0x72,1800,118000,0};
    match.actors[2].approach_gap=(unsigned)atoi(argv[3]);
    assert(match.actors[2].approach_gap<=64);
    match.actors[2].reach=(unsigned)atoi(argv[4]);
    b->x=(reverse?520:680)*65536;
    assert(!swf_step(&st,&match));
    swf_set_resolver(resolve);
    static uint32_t pixels[512*384];
    unsigned dmg=0, strikes=0, real_idle=0, rendered=0;
    swf_match bad=match;bad.actors[2].handle++;
    assert(!swf_step_mixed_singles(&st,&bad)&&st.frame==0);
    bad=match;bad.actors[2].approach_gap=65;
    assert(!swf_step_mixed_singles(&st,&bad)&&st.frame==0);
    st.inputs[0]=16;assert(!swf_step_mixed_singles(&st,&match)&&st.frame==0);st.inputs[0]=0;
    for(unsigned f=0;f<1200;f++) {
        unsigned hp=h->hp;
        assert(swf_step_mixed_singles(&st,&match));
        assert(b->active && b->wrestler==id && h->wrestler==0 && h->partner<0 && b->partner<0);
        unsigned p=b->spr&0x7fff; poses[p]++;
        if(p==0) {
            real_idle++;
            eng_render_frame(&st,pixels,0);
            unsigned commands=0;
            for(unsigned k=0;k<WF_SPRRAM_SIZE;k+=16) {
                const uint8_t *cmd=wf.spriteram_buffered+k;
                if(cmd[12]==0xb6&&cmd[14]==0x19&&cmd[15]==0x4a)commands++;
            }
            assert(commands==1);
            if(!rendered){printf("initial h x=%d sx=%d sy=%d spr=%x off=%x,%x; b x=%d sx=%d sy=%d spr=%x off=%x,%x\n",h->x>>16,h->sx,h->sy,h->spr,h->off_x,h->off_y,b->x>>16,b->sx,b->sy,b->spr,b->off_x,b->off_y);assert(wf_view_w()==320&&wf_view_h()==240);save_frame(argv[2],pixels);}
            rendered++;
        }
        if((b->state&255)==ST_MOVE)strikes++;
        if(hp>h->hp){dmg+=hp-h->hp;printf("damage frame %u separation %d pose %04x amount %u\n",f,abs((h->x>>16)-(b->x>>16)),p,hp-h->hp);}
    }
    printf("mixed Hogan + independent Bulldog: frames=%lld strike_frames=%u stock_damage=%u approved_idle_requests=%u rendered=%u\n",(long long)st.frame,strikes,dmg,real_idle,rendered);
    for(unsigned p=0;p<32768;p++)if(poses[p])printf("requested pose 0x%04x frames=%u %s\n",p,poses[p],p==0?"approved standing":"authored art required");
    assert(strikes&&dmg&&rendered==real_idle&&rendered);swf_factory_rgba_free(&art);return 0;
}
