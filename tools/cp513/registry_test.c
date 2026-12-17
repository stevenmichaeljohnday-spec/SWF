#include <assert.h>
#include "video.c"
#include "registry.h"

static swf_registry registry;
int __wrap_eng_ws_base(int id) {
    fprintf(stderr,"unexpected stock lookup %d\n",id);
    abort();
}
static int lookup(int id, unsigned pose, swf_pose *out) {
    const swf_record *d=swf_find(&registry,id);
    if (!d || pose>=d->pose_count) return 0;
    *out=d->poses[pose];
    return 1;
}
int main(void) {
    static eng_state st;
    static uint32_t pixels[WF_SCREEN_HEIGHT][WF_SCREEN_WIDTH];
    static const uint16_t pens[2][16]={{0,15},{0,0xf00}};
    static const swf_cell cells[]={{0,0,0x10000},{0,0,0x10001}};
    static const swf_pose art[]={{pens[0],cells,1},{pens[1],cells+1,1}};
    static const uint16_t timing[]={4}, moves[]={0};
    swf_record d={1,1,1,1800,90000,32,12,150,4,5,3,2,art,1,timing,moves,1,1,2,3,4};
    int id=-1;
#define REJECT(field) do { swf_record bad=d; bad.field=0; \
    assert(swf_register(&registry,&bad,&id) && id==-1 && !registry.count); } while(0)
    REJECT(person); REJECT(configuration); REJECT(gimmick); REJECT(poses);
    REJECT(ai_attack); REJECT(hp); REJECT(radius); REJECT(moves); REJECT(durations);
    REJECT(entrance); REJECT(victory); REJECT(selection); REJECT(portrait);
    for(unsigned i=0;i<1024;i++) {
        d.person=100000+i;
        d.poses=art+(i&1);
        assert(!swf_register(&registry,&d,&id));
        assert(swf_find(&registry,id)->person==d.person);
        assert(!strcmp(swf_register(&registry,&d,&id),"duplicate"));
    }
    d.person++;
    assert(!strcmp(swf_register(&registry,&d,&id),"capacity"));
    assert(!swf_admit(&registry,0,&st.obj[0],0,0,0));
    assert(!swf_admit(&registry,id+1,&st.obj[0],0,0,0));
    assert(!st.obj[0].active);
    printf("PASS %zu synthetic records, duplicate, capacity and invalid record rejection\n",registry.count);
    uint8_t tiles[512];
    memset(tiles,1,sizeof tiles);
    tiles[0]=tiles[256]=0;
    wf_video_inject_sprite_tiles(0x10000,2,tiles);
    swf_set_resolver(lookup);
    st.scene=2;
    for(int i=0;i<2;i++) {
        eng_obj *o=&st.obj[i];
        assert(swf_admit(&registry,i?id:ENG_WS_EXT_MAX,o,100,100,i));
        o->role|=RF_OUTSIDE;
        o->sx=8+32*i; o->sy=224;
    }
    eng_sprite_emit(&st);
    memcpy(latch.palette,wf.palette,sizeof latch.palette);
    memcpy(latch.spriteram,wf.spriteram_buffered,sizeof latch.spriteram);
    draw_sprites(&pixels[0][0],sizeof pixels[0]);
    assert(!pixels[8][8] && !pixels[8][40]);
    assert(pixels[8][9]==0xffff0000 && pixels[8][41]==0xff0000ff);
    printf("PASS eng_sprite_emit -> draw_sprites handles %d and %d, no eng_ws_base calls\n",ENG_WS_EXT_MAX,id);
    st.obj[1].spr=1;
    eng_sprite_emit(&st);
    for(unsigned i=0;i<WF_SPRRAM_SIZE;i++) assert(!wf.spriteram_buffered[i]);
    puts("PASS unknown pose cleared buffered output");
}
