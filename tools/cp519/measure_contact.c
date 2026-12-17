/* Native silhouette measurement and stock pose reference; no private pixels embedded. */
#include <assert.h>
#include "video.c"
#include "registry.h"
#include "swf_factory_rgba.h"
#include "tbl.h"
static eng_state st;
static swf_registry reg;
static uint32_t stock[320*240], independent[320*240];
static int resolve(int id,unsigned pose,swf_pose *out) {
    const swf_record *r=swf_find(&reg,id);
    if(!r||pose>=r->pose_count)return 0;
    *out=r->poses[pose];return 1;
}
static void draw(uint32_t *dst) {
    memset(dst,0,sizeof stock);eng_sprite_emit(&st);wf_video_latch();draw_sprites(dst,320*4);
}
static int bottom(const uint32_t *p) {
    for(int y=239;y>=0;y--)for(int x=0;x<320;x++)if(p[y*320+x])return y;
    return -1;
}
static unsigned intersection(void) {
    unsigned n=0;for(unsigned i=0;i<320*240;i++)n+=!!stock[i]&&!!independent[i];return n;
}
static void reference(const char *dir,unsigned pose) {
    static uint8_t bytes[128*128*4];
    for(int y=0;y<128;y++)for(int x=0;x<128;x++) {
        uint32_t p=stock[(y+8)*320+x+64];unsigned i=(y*128+x)*4;
        bytes[i]=p>>16;bytes[i+1]=p>>8;bytes[i+2]=p;bytes[i+3]=p?255:0;
    }
    png_image im={0};im.version=PNG_IMAGE_VERSION;im.width=128;im.height=128;im.format=PNG_FORMAT_RGBA;
    char path[1024];assert(snprintf(path,sizeof path,"%s/stock_reference_%04x.png",dir,pose)<(int)sizeof path);
    assert(png_image_write_to_file(&im,path,0,bytes,0,NULL));
}
int main(int argc,char **argv) {
    assert(argc==3);assert(!eng_render_init("rom",0));assert(!tbl_load_pak("build/base.pak"));
    eng_init(&st);eng_sprite_install_body_palettes();eng_obj h=st.obj[0];
    memset(st.obj,0,sizeof st.obj);memset(st.fx,0,sizeof st.fx);memset(st.wpn,0,sizeof st.wpn);
    st.ref.active=0;st.ann.active=0;st.scene=2;st.g161=2;
    swf_factory_rgba art={0};assert(!swf_factory_rgba_load(argv[1],&art));assert(art.w==52&&art.h==94);
    swf_rgba_image image={art.w,art.h,art.rgba,26,94};swf_pose pose={.rgba=&image};
    const uint16_t timing[]={1},moves[]={0};
    swf_record r={UINT64_C(0x5357460000000001),1,1,1800,118000,36,8,150,4,27,44,5,&pose,1,timing,moves,1,1,2,3,4};int id;
    assert(!swf_register(&reg,&r,&id));swf_set_resolver(resolve);
    h.active=1;h.wrestler=0;h.partner=-1;h.apron=0;h.list=0;h.st_flags=0;h.grap44=0;h.role=RF_OUTSIDE;h.y=100*65536;
    for(unsigned flip=0;flip<2;flip++) {
        int hx=flip?160:129,sign=flip?-1:1;
        h.sx=hx;h.sy=90;h.spr=flip?0:0x8000;st.obj[2]=h;st.obj[0].active=0;draw(stock);
        st.obj[2].active=0;assert(swf_admit(&reg,id,&st.obj[0],100,101,0));eng_obj *b=st.obj;
        b->role=RF_OUTSIDE;b->sy=90;b->spr=flip?0x8000:0;b->sx=hx+sign*35;image.anchor_y=94;draw(independent);
        unsigned old=intersection();int delta=bottom(stock)-bottom(independent);
        b->sx=hx+sign*(flip?62:63);image.anchor_y=80;draw(independent);unsigned now=intersection();
        printf("facing=%u before_overlap=%u before_foot_delta=%d after_overlap=%u after_foot_delta=%d\n",flip,old,delta,now,bottom(stock)-bottom(independent));
        assert(old>now&&now<=5&&delta==14&&bottom(stock)==bottom(independent));
    }
    st.obj[0].active=0;h.sx=128;h.sy=112;st.obj[2]=h;
    const unsigned poses[]={0,1,0x92,0x93,0x94};
    for(unsigned i=0;i<sizeof poses/sizeof *poses;i++){st.obj[2].spr=poses[i];draw(stock);assert(bottom(stock)>=0);reference(argv[2],poses[i]);}
    swf_factory_rgba_free(&art);return 0;
}
