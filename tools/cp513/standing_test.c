#include <assert.h>
#include "video.c"
#include "registry.h"
#include "standing_private.h"
static swf_registry reg;
static swf_pose poses[12];
static int resolve(int id,unsigned pose,swf_pose *out){
    const swf_record *r=swf_find(&reg,id);
    if (!r || pose>=r->pose_count) return 0;
    *out=r->poses[pose]; return 1;
}
int main(void){
    static eng_state st;
    static uint32_t pixels[WF_SCREEN_HEIGHT][WF_SCREEN_WIDTH];
    static const uint16_t timing[]={1},moves[]={0};
    for(unsigned i=0;i<12;i++){
        const fixture *f=fixtures+i;
        wf_video_inject_sprite_tiles(f->base,f->count,f->tiles);
        poses[i]=(swf_pose){f->pens,f->cells,f->count};
        swf_record d={i+1,1,1,1800,90000,36,8,150,4,27,44,5,poses+i,1,timing,moves,1,1,2,3,4};
        int id; assert(!swf_register(&reg,&d,&id));
    }
    swf_set_resolver(resolve); st.scene=2;
    unsigned long checked=0;
    for(unsigned i=0;i<12;i+=2) for(unsigned flip=0;flip<2;flip++){
        memset(st.obj,0,sizeof st.obj); memset(pixels,0,sizeof pixels);
        for(unsigned j=0;j<2;j++){
            eng_obj *o=st.obj+j;
            assert(swf_admit(&reg,ENG_WS_EXT_MAX+(int)(i+j),o,100,100,0));
            o->role|=RF_OUTSIDE; o->sx=80+160*j; o->sy=32; o->spr=flip?0x8000:0;
        }
        eng_sprite_emit(&st);
        memcpy(latch.palette,wf.palette,sizeof latch.palette);
        memcpy(latch.spriteram,wf.spriteram_buffered,sizeof latch.spriteram);
        draw_sprites(&pixels[0][0],sizeof pixels[0]);
        for(unsigned y=0;y<WF_SCREEN_HEIGHT;y++) for(unsigned x=0;x<WF_SCREEN_WIDTH;x++){
            uint32_t want=0;
            for(unsigned j=0;j<2;j++){
                const fixture *f=fixtures+i+j;
                int ax=(int)x-(80+160*(int)j); if(flip) ax=-1-ax;
                int xx=ax+(int)f->w/2, yy=(int)y-(200-(int)f->h);
                if(xx>=0&&yy>=0&&(unsigned)xx<f->w&&(unsigned)yy<f->h) want=f->expected[yy*f->w+xx];
                if(want)break;
            }
            if(pixels[y][x]!=want){fprintf(stderr,"pair %u flip %u pixel %u,%u actual %08x expected %08x\n",i,flip,x,y,pixels[y][x],want);return 1;}
            checked++;
        }
        printf("PASS pair %u/%u flip=%u full-frame pixel comparison\n",i+1,i+2,flip);
    }
    printf("PASS 12 approved standing sprites, 2 orientations, %lu pixels\n",checked);
}
