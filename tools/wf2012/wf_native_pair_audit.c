#include "wf_native_pair_audit.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int wf_native_pair_scan(const eng_state *st, wf_native_pair_report *out) {
    if (!st || !out || ENG_MAX_OBJS < 2) return -1;
    wf_native_pair_report staged = {0};
    staged.frame = st->frame;
    unsigned char occupied[ENG_MAX_OBJS] = {0};
    for (int i = 0; i < ENG_MAX_OBJS; ++i) {
        const eng_obj *a = &st->obj[i];
        if (occupied[i] || !a->active || a->result || (a->state & 255u) != ST_MOVE) continue;
        const int v = a->partner;
        if (v < 0 || v >= ENG_MAX_OBJS || v == i || occupied[v]) continue;
        const eng_obj *victim = &st->obj[v];
        if (!victim->active || victim->result || victim->partner != i) continue;
        if (staged.count >= ENG_MAX_OBJS / 2) return -1;
        wf_native_pair_event *e = &staged.event[staged.count++];
        e->attacker = i;
        e->victim = v;
        e->attacker_wrestler = a->wrestler;
        e->victim_wrestler = victim->wrestler;
        e->move = (uint16_t)(a->move_id & 255u);
        e->native_phase = (uint16_t)(a->frame & 255u);
        e->native_count = a->count;
        occupied[i] = occupied[v] = 1;
    }
    *out = staged;
    return 0;
}

void wf_native_pair_audit_tick(const eng_state *st) {
    const char *flag = getenv("WF_NATIVE_PAIR_AUDIT");
    if (!flag || strcmp(flag,"1") || !st || eng_rumble_armed()) return;
    wf_native_pair_report report;
    if (wf_native_pair_scan(st,&report) || report.count < 2) return;
    fprintf(stderr,"SWF_NATIVE_PAIR_CONCURRENT frame=%lld count=%u",
            (long long)report.frame,report.count);
    for (unsigned k=0;k<report.count;k++) {
        const wf_native_pair_event *e=&report.event[k];
        fprintf(stderr," pair%d=%d/%d:0x%02x:%d/%d",
                (int)k,e->attacker,e->victim,e->move,
                e->attacker_wrestler,e->victim_wrestler);
    }
    fputc('\n',stderr);
}
