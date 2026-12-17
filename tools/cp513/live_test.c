#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wf.h"
#include "tbl.h"
#include "live.h"
#include "geometry.h"

static eng_state st;
static swf_registry reg;
static unsigned resolved[2];
/* Deliberately collide in the low 32 bits. */
static const uint64_t people[2]={UINT64_C(1),UINT64_C(0x100000001)};

static int lookup(int id,unsigned pose,swf_pose *out)
{
    const swf_record *d=swf_find(&reg,id);
    if (!d || (d->person!=people[0] && d->person!=people[1])) return 0;
    switch (pose) {
    case 0: case 1: case 0xf: case 0x10: case 0x11: case 0x12: case 0x14:
    case 0x1f: case 0x68: case 0x92: case 0x93: case 0x94: case 0x1cd: case 0x1ce:
        *out=d->poses[0]; /* synthetic identity markers only */
        resolved[d->person==people[1]]++;
        return 1;
    default:
        fprintf(stderr,"missing pose %x frame %u\n",pose,(unsigned)st.frame);
        return 0;
    }
}

int main(int argc,char **argv)
{
    assert(swf_geometry_valid(36,8,1800));
    assert(!swf_geometry_valid(65,8,1800));
    assert(!swf_geometry_valid(36,33,1800));
    assert(!swf_geometry_valid(36,8,2501));
    for (int x=-128;x<=127;x++) {
        assert(swf_scale_offset(x,36,36)==x);
        assert(swf_scale_offset(x,8,8)==x);
        assert(swf_scale_offset(x,1800,1800)==x);
        assert(swf_scale_offset(-x,64,36)==-swf_scale_offset(x,64,36));
    }
    assert(swf_scale_offset(18,48,36)==24);
    assert(swf_scale_offset(-8,12,8)==-12);
    assert(swf_scale_offset(36,2000,1800)==40);
    int slow=argc==3;
    int reverse=argc>=2 && !strcmp(argv[1],"reverse");
    assert(!eng_render_init("rom",0));
    assert(!tbl_load_pak("build/base.pak"));
    static const uint16_t pens[2][16]={{0,15},{0,0xf00}};
    static const swf_cell cells[]={{0,0,0x10000},{0,0,0x10001}};
    static const swf_pose art[]={{pens[0],cells,1},{pens[1],cells+1,1}};
    static const uint16_t timing[]={4}, moves[]={0};
    swf_record d={1,1,1,1800,90000,36,8,150,4,27,44,5,art,1,timing,moves,1,1,2,3,4};
    swf_lineup l={.format=SWF_TEAMS,.count=2,.first_team=1};
    for (int i=0;i<2;i++) {
        int id;
        d.person=people[i]; d.poses=art+i;
        d.speed=27-2*i; d.reach=36-i; d.ai_attack=i?54:(slow?64:44);
        assert(!swf_register(&reg,&d,&id));
        assert(swf_find(&reg,id)->person==people[i]);
        l.picks[i]=(swf_pick){people[i^reverse],1,-1,600+64*i,336};
    }
    swf_policy policy[]={{people[0],1,32,300,0,0x72},{people[1],1,33,280,0x72,0}};
    swf_match match;
    st.cam_x=123;
    assert(swf_live_singles(&match,&st,&reg,&l,policy,1) && st.cam_x==123);
    assert(!swf_live_singles(&match,&st,&reg,&l,policy,2));
    assert(match.actors[0].height_mm==1800 && match.actors[0].weight_g==90000);
    swf_match invalid=match;
    invalid.actors[0].height_mm=0;
    assert(!swf_step(&st,&invalid) && st.frame==0);
    swf_match stale=match;
    stale.actors[0].handle=st.obj[2].wrestler;
    assert(!swf_step(&st,&stale) && st.frame==0);
    static uint32_t pixels[512*384];
    unsigned visible=0;
    swf_set_resolver(lookup);
    uint8_t tiles[512];
    memset(tiles,1,sizeof tiles);
    wf_video_inject_sprite_tiles(0x10000,2,tiles);
    unsigned strikes[2]={0}, reactions[2]={0}, damage[2]={0};
    for (int i=0;i<1200;i++) {
        int hp[]={st.obj[0].hp,st.obj[2].hp};
        assert(swf_step(&st,&match));
        assert(st.frame==(unsigned)i+1);
        eng_render_frame(&st,pixels,0);
        unsigned seen=0;
        for (unsigned k=0;k<WF_SPRRAM_SIZE;k+=16) {
            const uint8_t *cmd=wf.spriteram_buffered+k;
            if (cmd[12]!=0xe7 || cmd[14]!=0x5c || cmd[13]!=1 || cmd[7] || cmd[5]>1)
                continue;
            unsigned person=cmd[5];
            int x=cmd[11]+((cmd[3]&4)<<6);
            int y=232-(cmd[1]+((cmd[3]&2)<<7));
            assert(x+8<320 && y+8>=0 && y+8<240);
            for (int dy=0;dy<16;dy++) for (int dx=0;dx<16;dx++)
                if (x+dx<320 && (unsigned)(y+dy)<240 &&
                    pixels[(y+dy)*320+x+dx]==(person?0xff0000ff:0xffff0000))
                    seen|=1u<<person;
        }
        if (seen!=3 && i<10) fprintf(stderr,"frame %d mask %u\n",i,seen);
        visible+=seen==3;
        for (int j=0;j<2;j++) {
            const eng_obj *o=&st.obj[j*2];
            int person=j^reverse;
            assert(o->active && o->wrestler==ENG_WS_EXT_MAX+person);
            assert(match.actors[j*2].handle==o->wrestler && o->partner<0);
            if (!i) assert(o->speed==27-person*2 && (o->x>>16)!=600+j*64);
            if ((o->state&255)==ST_MOVE) {
                assert(o->move_id==policy[person].primary);
                strikes[person]++;
            }
            if ((o->state&255)==ST_REACT) reactions[person]++;
            if (hp[j]>o->hp) damage[person]+=hp[j]-o->hp;
        }
    }
    assert(strikes[0] && strikes[1] && reactions[0]+reactions[1] && damage[0]+damage[1]);
    assert(resolved[0]==1200 && resolved[1]==1200);
    assert(damage[slow?0:1]>0);
    for(int i=0;i<2;i++)
        printf("seat=%d person=%d strike_frames=%u reaction_frames=%u damage_taken=%u poses=%u hp=%u\n",
            (i^reverse)*2,i+1,strikes[i],reactions[i],damage[i],resolved[i],st.obj[(i^reverse)*2].hp);
    fprintf(stderr,"both visible %u\n",visible);
    assert(visible==1200);
    printf("PASS 1200 native updates, both colors on %u frames\n",visible);
}
