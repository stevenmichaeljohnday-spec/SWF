#include <assert.h>
#include "sprite.c"
#include "video.c"
wf_machine wf;
#include "stubs.c"
int eng_ws_base(int id) { assert(id >= 0 && id < 12); return id; }
static int resolve(int id, unsigned pose, swf_pose *out) {
    static const uint16_t red[16] = {0,15}, blue[16] = {0,0xf00};
    static const swf_cell cells[] = {{0,0,0x10000},{0,0,0x10001}};
    if (pose || id < 44 || id > 45) return 0;
    *out = (swf_pose){id == 44 ? red : blue,cells+(id-44),1};
    return 1;
}
int main(void) {
    static eng_state st;
    static uint32_t pix[64*32];
    uint8_t tiles[512];
    memset(tiles,1,sizeof tiles);
    tiles[0] = tiles[256] = 0;
    wf_video_inject_sprite_tiles(0x10000,2,tiles);
    clone_banks_reset();
    cur_objs = st.obj;
    for (int i=0;i<2;i++) {
        eng_obj *o=&st.obj[i];
        o->active=1; o->wrestler=44+i; o->partner=-1;
        o->sx=8+32*i; o->sy=224;
    }
    assert(prepare_independent(&st) && !wf.palette[0x2503]);
    swf_set_resolver(resolve);
    rows_busy=0xfff;
    assert(prepare_independent(&st) && !wf.palette[0x2503]);
    rows_busy=1<<11;
    assert(!prepare_independent(&st));
    assert(banks[0]==10 && banks[1]==9);
    unsigned slot=0;
    for(int i=0;i<2;i++) emit_independent(i,&slot);
    assert(slot==32);
    memcpy(latch.palette,wf.palette,sizeof latch.palette);
    memcpy(latch.spriteram,wf.spriteram,sizeof latch.spriteram);
    draw_sprites(pix,256);
    assert(!pix[520] && !pix[552]);
    assert(pix[521]==0xffff0000 && pix[553]==0xff0000ff);
    FILE *f=fopen("probe.ppm","wb"); assert(f);
    fprintf(f,"P6\n64 32\n255\n");
    for(unsigned i=0;i<64*32;i++) for(int j=16;j>=0;j-=8) fputc(pix[i]>>j,f);
    fclose(f);
    puts("PASS two synthetic native tiles, distinct banks, transparency, exhaustion and missing resolver");
}
void tbl_register(const tbl_def *defs, int n) { (void)defs; (void)n; }
