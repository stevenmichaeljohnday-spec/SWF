#include "wf_native_pair_observer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { wf_native_pair_event events[32]; size_t used; } journal;
static void store(const wf_native_pair_event *e, void *context) {
    journal *j = context;
    assert(j->used < 32);
    j->events[j->used++] = *e;
}
static void pair(wf_native_pair_actor *a, int x, int y) {
    a[x] = (wf_native_pair_actor){(uint16_t)(20+x), 0x52, (int16_t)y, 1,0,1,0,1,0,0};
    a[y] = (wf_native_pair_actor){(uint16_t)(20+y), 0x60, (int16_t)x, 1,0,0,1,0,1,0};
}
int main(void) {
    wf_native_pair_actor a[12] = {0};
    wf_native_pair_frame f = {a,12,0,0};
    wf_native_pair_observer o = {0};
    journal j = {0};
    wf_native_pair_reset(&o);
    pair(a,0,1); pair(a,2,3);
    assert(wf_native_pair_observe(&o,&f,store,&j) == 2);
    assert(wf_native_pair_active(&o) == 2 && j.used == 2);
    assert(j.events[0].kind == WF_NATIVE_PAIR_BEGIN && j.events[1].attacker == 2);
    f.frame=1;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 0);
    a[1].identity = 77;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 2);
    assert(j.events[2].kind == WF_NATIVE_PAIR_END && j.events[3].kind == WF_NATIVE_PAIR_BEGIN);
    assert(j.events[3].victim_identity == 77);
    a[1].pin_cue = 1;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 1);
    assert(wf_native_pair_active(&o) == 1);
    a[0].partner = 99;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 0);
    a[0].partner = 1; a[1].pin_cue = 0;
    a[1].partner = 2;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 0);
    a[1].partner = 0;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 1);
    assert(wf_native_pair_active(&o) == 2);
    f.rumble=1;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 0);
    assert(wf_native_pair_active(&o) == 0);
    f.rumble=0; f.frame=2;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 2);
    f.frame=0;
    assert(wf_native_pair_observe(&o,&f,store,&j) == 0);
    assert(wf_native_pair_active(&o) == 0);
    assert(wf_native_pair_observe(NULL,&f,store,&j) == -1);
    assert(wf_native_pair_observe(&o,NULL,store,&j) == -1);
    f.count=17;
    assert(wf_native_pair_observe(&o,&f,store,&j) == -1);
    assert(wf_native_pair_active(NULL) == 0);
    puts("PASS CP441 native submission-holder/victim event extraction without mechanic overrides");
    return 0;
}
