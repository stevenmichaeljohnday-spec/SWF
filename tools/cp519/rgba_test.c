/* Native CP519 renderer fixture. Test-only identity/geometry; not a playable roster entry. */
#include <assert.h>
#include "video.c"
#include "registry.h"
#include "swf_factory_rgba.h"
#include "tbl.h"
static swf_registry reg;
static eng_state st;
static uint32_t stock[512*384],out[512*384];
static int resolve(int id,unsigned pose,swf_pose *out) {
    const swf_record *r=swf_find(&reg,id);
    if(!r||pose>=r->pose_count)return 0;
    *out=r->poses[pose];return 1;
}
static void draw(uint32_t *dst) {
    memset(dst,0,sizeof stock); eng_sprite_emit(&st); wf_video_latch();
    draw_sprites(dst,320*4);
}
static void png(const char *path,const uint32_t *p) {
    static uint8_t pixels[320*240*4];
    for(unsigned i=0;i<320*240;i++) {
        pixels[4*i]=p[i]>>16;pixels[4*i+1]=p[i]>>8;pixels[4*i+2]=p[i];pixels[4*i+3]=255;
    }
    png_image im={0};im.version=PNG_IMAGE_VERSION;im.width=320;im.height=240;im.format=PNG_FORMAT_RGBA;
    assert(png_image_write_to_file(&im,path,0,pixels,0,NULL));
}
int main(int argc,char **argv) {
    assert(argc==3);
    assert(!eng_render_init("rom",0));assert(!tbl_load_pak("build/base.pak"));
    eng_init(&st);eng_sprite_install_body_palettes();
    eng_obj stock_actor=st.obj[0];
    memset(st.obj,0,sizeof st.obj);memset(st.fx,0,sizeof st.fx);memset(st.wpn,0,sizeof st.wpn);
    st.ref.active=0;st.ann.active=0;st.scene=2;st.g161=2;
    swf_factory_rgba art={0};assert(!swf_factory_rgba_load(argv[1],&art));
    assert(art.w==52&&art.h==94);
    swf_rgba_image image={art.w,art.h,art.rgba,26,94};
    swf_pose pose={.rgba=&image};
    const uint16_t timing[]={1},moves[]={0};
    swf_record r={.person=UINT64_C(0x5357460000000001),.configuration=1,.gimmick=1,.height_mm=1800,.weight_g=118000,.reach=36,.radius=8,.hp=150,.power=4,.speed=27,.ai_attack=44,.ai_defend=5,.poses=&pose,.pose_count=1,.durations=timing,.moves=moves,.move_count=1,.portrait=1,.selection=2,.entrance=3,.victory=4};
    int id=-1;assert(!swf_register(&reg,&r,&id));assert(swf_find(&reg,id)->person==r.person);
    assert(swf_register(&reg,&r,&id));
    swf_rgba_image invalid=image;invalid.anchor_x=53;swf_pose invalid_pose={.rgba=&invalid};
    swf_record invalid_r=r;invalid_r.person++;invalid_r.poses=&invalid_pose;
    assert(swf_register(&reg,&invalid_r,&id));assert(reg.count==1);
    swf_set_resolver(resolve);
    stock_actor.active=1;stock_actor.wrestler=0;stock_actor.partner=-1;stock_actor.apron=0;stock_actor.list=0;stock_actor.st_flags=0;stock_actor.grap44=0;stock_actor.role=RF_OUTSIDE;stock_actor.sx=230;stock_actor.sy=44;stock_actor.spr=0;stock_actor.y=100*65536;
    st.obj[2]=stock_actor;draw(stock);
    unsigned stock_pixels=0;for(unsigned i=0;i<320*240;i++)stock_pixels+=stock[i]!=0;assert(stock_pixels>100);
    printf("stock native ID 0 pixels=%u\n",stock_pixels);
    unsigned long checked=0;
    for(unsigned variant=0;variant<4;variant++) {
        int cx=variant==3?5:80+(variant==2?20:0),sy=variant==2?45:32,flip=variant&1;
        assert(swf_admit(&reg,id,&st.obj[0],100,101,0));
        eng_obj *o=st.obj;o->role=RF_OUTSIDE;o->sx=cx;o->sy=sy;o->spr=flip?0x8000:0;
        draw(out);
        unsigned opaque=0;
        for(int y=0;y<240;y++) for(int x=0;x<320;x++) {
            uint32_t want=stock[y*320+x];int xx=x-(cx-26),yy=y-(232-sy-94);
            if(xx>=0&&xx<52&&yy>=0&&yy<94) {
                const uint8_t *p=art.rgba+4*(yy*52+(flip?51-xx:xx));
                assert(p[3]==0||p[3]==255);
                if(p[3]){want=0xff000000u|((unsigned)p[0]<<16)|((unsigned)p[1]<<8)|p[2];opaque++;}
            }
            if(out[y*320+x]!=want){fprintf(stderr,"variant %u pixel %d,%d %08x expected %08x\n",variant,x,y,out[y*320+x],want);return 1;}
            checked++;
        }
        assert(variant==3?opaque>0&&opaque<2503:opaque==2503);
        printf("PASS native actor position=%d,%d facing=%d opaque=%u\n",cx,sy,flip,opaque);
        if(variant<2){char path[1024];snprintf(path,sizeof path,"%s/standing_%u.png",argv[2],variant);png(path,out);}
    }
    st.obj[0].spr=1;draw(out);for(unsigned i=0;i<320*240;i++)assert(out[i]==0); /* existing fail-closed whole sprite frame */
    st.obj[0].active=0;draw(out);assert(!memcmp(stock,out,320*240*4));
    printf("PASS missing pose rejected, no stale art; %lu full-frame pixels\n",checked);
    /* Actual native arena frame, fixture standing placement only. */
    st.scene=0;st.g161=0;st.obj[2].role=0;st.obj[2].sx=230;st.obj[2].sy=77;
    assert(swf_admit(&reg,id,&st.obj[0],100,101,0));st.obj[0].sx=80;st.obj[0].sy=65;st.obj[0].spr=0;
    eng_render_frame(&st,out,0);assert(wf_view_w()==320&&wf_view_h()==240);
    char path[1024];snprintf(path,sizeof path,"%s/arena_standing.png",argv[2]);png(path,out);
    swf_factory_rgba_free(&art);return 0;
}
