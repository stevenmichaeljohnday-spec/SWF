#include <assert.h>
#include "video.c"
#include "registry.h"
#include "lineup.h"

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
    swf_lineup l={.format=SWF_TEAMS,.count=2,.first_team=1};
    swf_staging staged;
    for (unsigned i=0;i<ENG_MAX_OBJS;i++)
        l.picks[i]=(swf_pick){100000+i,1,i==0 ? 0 : -1,100,100};
    for (unsigned a=1;a<=3;a++) for(unsigned b=1;b<=3;b++) {
        l.first_team=a; l.count=a+b;
        assert(!swf_stage(&registry,&l,&staged));
        assert(staged.objects[0].input==0 && staged.objects[2].cpu);
        assert(staged.objects[2].wrestler==ENG_WS_EXT_MAX+(int)a);
        for(unsigned side=0;side<2;side++) {
            int leader=side?2:0, slot=leader;
            unsigned size=side?b:a;
            for(unsigned k=0;k<size;k++) {
                assert(slot>=0 && slot<ENG_MAX_OBJS);
                eng_obj *o=&staged.objects[slot];
                assert(o->active && !!(o->role&RF_LEGAL)==(k==0));
                assert(o->wrestler==ENG_WS_EXT_MAX+(int)((side?a:0)+k));
                slot=o->teammate;
            }
            assert(slot==(size==1?-1:leader));
        }
    }
    l.format=SWF_FREE_FOR_ALL; l.first_team=0;
    for(l.count=2;l.count<=ENG_MAX_OBJS;l.count++) {
        assert(!swf_stage(&registry,&l,&staged));
        for(unsigned i=0;i<l.count;i++) {
            eng_obj *o=&staged.objects[i];
            assert(o->active && o->teammate==-1 && (o->role&RF_LEGAL));
            assert(o->wrestler==ENG_WS_EXT_MAX+(int)i);
        }
    }
    l.count=ENG_MAX_OBJS;
    unsigned char snapshot[sizeof staged];
    memcpy(snapshot,&staged,sizeof staged);
    l.picks[11].configuration=2;
    assert(swf_stage(&registry,&l,&staged) && !memcmp(snapshot,&staged,sizeof staged));
    l.picks[11].configuration=1; l.picks[11].port=0;
    assert(swf_stage(&registry,&l,&staged) && !memcmp(snapshot,&staged,sizeof staged));
    puts("PASS 9 team layouts, 11 free-for-all sizes, transactional rejection");
    int badpicks[]={ENG_WS_EXT_MAX,2,1,3};
    st.cam_x=123;
    eng_init_picks(&st,badpicks);
    assert(st.cam_x==123 && !st.obj[0].active);
    eng_rumble_init(&st,badpicks,1);
    assert(!st.obj[0].active && !st.g161);
    puts("PASS native team and Rumble entry reject independent handles before substitution");
    l.count=2; l.picks[1].person=101023;
    assert(!swf_stage(&registry,&l,&staged));
    static swf_registry reordered;
    int mapped;
    for (int i=1023;i>=0;i--)
        assert(!swf_register(&reordered,&registry.records[i],&mapped));
    swf_staging restored;
    assert(!swf_stage(&reordered,&l,&restored));
    for(int i=0;i<2;i++) {
        int old_id=staged.objects[i].wrestler;
        int new_id=restored.objects[i].wrestler;
        assert(old_id!=new_id);
        const swf_record *a=swf_find(&registry,old_id);
        const swf_record *b=swf_find(&reordered,new_id);
        assert(a && b && a->person==b->person && a->configuration==b->configuration);
    }
    puts("PASS stable roster keys after reversing registry order");
    memcpy(st.obj,staged.objects,sizeof st.obj);
    memset(tiles,1,sizeof tiles);
    tiles[0]=tiles[256]=0;
    wf_video_inject_sprite_tiles(0x10000,2,tiles);
    swf_set_resolver(lookup);
    st.scene=2;
    for(int i=0;i<2;i++) {
        eng_obj *o=&st.obj[i];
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
