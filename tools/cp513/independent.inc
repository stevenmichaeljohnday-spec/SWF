#include "independent.h"
static swf_resolver resolve_pose;
static swf_pose poses[ENG_MAX_OBJS];
static int banks[ENG_MAX_OBJS];

void swf_set_resolver(swf_resolver resolve) { resolve_pose = resolve; }

/* Called after marking legacy banks, before emitting any records. */
static const char *prepare_independent(const eng_state *st)
{
    for (int i = 0; i < ENG_MAX_OBJS; ++i) {
        const eng_obj *o = &st->obj[i];
        if (!o->active || o->wrestler < ENG_WS_EXT_MAX) continue;
        if (o->partner >= 0 || (o->grap44 & 0x8000) || (o->st_flags & SF_QUEUED))
            return "unsupported paired or queued pose";
        swf_pose p = {0};
        if (!resolve_pose || !resolve_pose(o->wrestler, o->spr & 0x7fff, &p))
            return "missing independent pose";
        if (!p.pens || !p.cells || !p.count || p.count > WF_SPRRAM_SIZE / 16)
            return "invalid independent art or palette";
        for (unsigned k = 0; k < p.count; k++)
            if (p.cells[k].tile < 0x10000 || p.cells[k].tile >= 0xe8000)
                return "tile outside extended arena";
        int b = ENG_WS_MAX - 1;
        while (b >= 0 && bank_taken(b)) --b;
        if (b < 0) return "no independent palette bank";
        rows_busy |= 1u << b;
        banks[i] = b;
        poses[i] = p;
    }
    for (int i = 0; i < ENG_MAX_OBJS; ++i) {
        if (!st->obj[i].active || st->obj[i].wrestler < ENG_WS_EXT_MAX) continue;
        for (unsigned k = 0; k < 16; ++k)
            m68k_write_memory_16(PAL_SPRITE + banks[i]*0x80u + k*2, poses[i].pens[k]);
    }
    return NULL;
}

static void emit_independent(int i, unsigned *slot)
{
    const eng_obj *o = &cur_objs[i];
    const swf_pose *p = &poses[i];
    int flip = !!(o->spr & 0x8000);
    if (p->count > (WF_SPRRAM_SIZE - *slot)/16) {
        fprintf(stderr, "independent sprite overflow for %d\n", o->wrestler);
        return;
    }
    for (unsigned k = 0; k < p->count; ++k) {
        swf_cell c = p->cells[k];
        int x = o->sx + (flip ? -16-c.dx : c.dx), y = o->sy + c.dy;
        unsigned cy = (unsigned)y & 511u;
        uint8_t *r = wf.spriteram + *slot;
        r[1] = cy;
        r[3] = 1 | ((cy & 256) >> 7) | (((unsigned)x & 256) >> 6) | (flip << 4);
        r[5] = c.tile; r[7] = c.tile >> 8; r[9] = banks[i]; r[11] = x;
        r[12] = 0xe7; r[13] = c.tile >> 16; r[14] = 0x5c;
        *slot += 16;
        if (y+16 > emit_top) emit_top = y+16;
        if (x < emit_x0) emit_x0 = x;
        if (x+16 > emit_x1) emit_x1 = x+16;
    }
}
