#!/usr/bin/env python3
"""Apply CP519 full-colour pose dispatch to a scratch native tree after CP513 sprite.patch.
Registry directory must be a scratch copy of the CP518 source. No private art embedded.
"""
from pathlib import Path
import sys
native, registry = map(Path, sys.argv[1:])
src = native/'src'
def replace(path, changes):
    s = path.read_text()
    for old,new in changes:
        if s.count(old)!=1: raise RuntimeError(f'{path}: expected one anchor: {old[:80]}')
        s=s.replace(old,new,1)
    path.write_text(s)
replace(src/'independent.h', [('typedef struct {\n    const uint16_t *pens;', '''/* RGBA image is immutable and lives through the last latched frame. */
typedef struct {
    unsigned w,h;
    const uint8_t *pixels;
    unsigned anchor_x,anchor_y;
} swf_rgba_image;
static inline int swf_rgba_valid(const swf_rgba_image *p) {
    return p && p->pixels && p->w && p->h && p->w<=512 && p->h<=512 &&
           p->anchor_x<=p->w && p->anchor_y<=p->h;
}
void swf_rgba_begin(void);
int swf_rgba_emit(unsigned *slot,const swf_rgba_image *p,int left,int top,int flip);
typedef struct {
    const uint16_t *pens;'''),('    unsigned count;\n} swf_pose;', '    unsigned count;\n    const swf_rgba_image *rgba; /* mutually exclusive with indexed tile art */\n} swf_pose;')])
replace(registry/'registry.c', [('        if (!d->durations[i] || !p->pens || !p->cells || !p->count ||','''        if (!d->durations[i]) return "duration";
        if (p->rgba) {
            if (p->pens || p->cells || p->count || !swf_rgba_valid(p->rgba)) return "RGBA pose";
            continue;
        }
        if (!p->pens || !p->cells || !p->count ||''')])
replace(src/'independent.inc', [('        if (!p.pens || !p.cells || !p.count || p.count > WF_SPRRAM_SIZE / 16)', '''        if (p.rgba) {
            if (p.pens || p.cells || p.count || !swf_rgba_valid(p.rgba))
                return "invalid RGBA pose";
            poses[i]=p; banks[i]=-1; continue;
        }
        if (!p.pens || !p.cells || !p.count || p.count > WF_SPRRAM_SIZE / 16)'''),('        for (unsigned k = 0; k < 16; ++k)','        if (poses[i].rgba) continue;\n        for (unsigned k = 0; k < 16; ++k)'),('    int flip = !!(o->spr & 0x8000);','''    int flip = !!(o->spr & 0x8000);
    if (p->rgba) {
        const swf_rgba_image *im=p->rgba;
        int x=o->sx-(int)(flip ? im->w-im->anchor_x : im->anchor_x);
        int y=232-o->sy-(int)im->anchor_y;
        if (swf_rgba_emit(slot,im,x,y,flip)) {
            emit_top=o->sy+(int)im->anchor_y; emit_x0=x; emit_x1=x+(int)im->w;
        }
        return;
    }''')])
replace(src/'sprite.c',[('    cur_objs = st->obj;\n    const char *error', '    cur_objs = st->obj;\n    swf_rgba_begin();\n    const char *error')])
replace(src/'video.c',[('#include "profile.h"','#include "profile.h"\n#include "independent.h"'),('static uint8_t spr_skip_latch[WF_SPRRAM_SIZE / 16];','''static uint8_t spr_skip_latch[WF_SPRRAM_SIZE / 16];
/* Slot-indexed commands share the native sprite sort and layer order. */
typedef struct { const swf_rgba_image *p; int x,y,flip; } rgba_command;
static rgba_command rgba_buffer[WF_SPRRAM_SIZE/16], rgba_latch[WF_SPRRAM_SIZE/16];
void swf_rgba_begin(void) { memset(rgba_buffer,0,sizeof rgba_buffer); }
int swf_rgba_emit(unsigned *slot,const swf_rgba_image *p,int left,int top,int flip) {
    if (!slot || *slot%16 || *slot>WF_SPRRAM_SIZE-16 || !swf_rgba_valid(p)) return 0;
    uint8_t *r=wf.spriteram+*slot;
    memset(r,0,16); r[3]=1; r[12]=0xb6; r[14]=0x19; r[15]=0x4a;
    rgba_buffer[*slot/16]=(rgba_command){p,left,top,!!flip};
    *slot+=16; return 1;
}'''),('    memcpy(spr_skip_latch, spr_skip_buf, sizeof spr_skip_latch);','    memcpy(spr_skip_latch, spr_skip_buf, sizeof spr_skip_latch);\n    memcpy(rgba_latch,rgba_buffer,sizeof rgba_latch);'),('static void draw_sprites(uint32_t *pix, int pitch)\n{','''static void draw_rgba_command(uint32_t *pix,int pitch,const rgba_command *c) {
    const swf_rgba_image *p=c->p;
    if (!swf_rgba_valid(p)) return;
    for (unsigned y=0;y<p->h;y++) for (unsigned x=0;x<p->w;x++) {
        int dx=c->x+(int)x,dy=c->y+(int)y;
        if ((unsigned)dx>=(unsigned)view_w || (unsigned)dy>=(unsigned)view_h) continue;
        const uint8_t *s=p->pixels+4*((size_t)y*p->w+(c->flip?p->w-1-x:x));
        unsigned a=s[3]; if (!a) continue;
        uint32_t old=pix[dy*(pitch/4)+dx];
        unsigned r=(s[0]*a+((old>>16)&255)*(255-a)+127)/255;
        unsigned g=(s[1]*a+((old>>8)&255)*(255-a)+127)/255;
        unsigned b=(s[2]*a+(old&255)*(255-a)+127)/255;
        put_px(pix,pitch,dx,dy,0xff000000u|(r<<16)|(g<<8)|b);
    }
}
static void draw_sprites(uint32_t *pix, int pitch)
{'''),('        draw_native_sprite_command(pix, pitch, xpos, ypos, number, w1, bank);','''        if (ram[s+12]==0xb6 && ram[s+14]==0x19 && ram[s+15]==0x4a) {
            draw_rgba_command(pix,pitch,&rgba_latch[s/16]);
            continue;
        }
        draw_native_sprite_command(pix, pitch, xpos, ypos, number, w1, bank);''')])

# Header is also present beside registry.c, so synchronize the scratch copy.
(registry/'independent.h').write_bytes((src/'independent.h').read_bytes())
