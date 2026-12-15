#include "wf_native_pair_audit.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int rumble;
int eng_rumble_armed(void){return rumble;}
int main(void) {
    eng_state st = {0};
    wf_native_pair_report out;
    memset(&out,0x7c,sizeof out);
    assert(wf_native_pair_scan(NULL,&out) == -1);
    assert(((unsigned char *)&out)[0] == 0x7c);
    st.frame = 330;
    st.obj[0].active=st.obj[1].active=st.obj[2].active=st.obj[3].active=1;
    st.obj[0].wrestler=45;st.obj[0].state=ST_MOVE;st.obj[0].move_id=0x2c;
    st.obj[0].partner=2;st.obj[0].frame=3;st.obj[0].count=9;
    st.obj[2].wrestler=71;st.obj[2].state=ST_HELD;st.obj[2].partner=0;
    st.obj[1].wrestler=56;st.obj[1].state=ST_MOVE;st.obj[1].move_id=0x31;
    st.obj[1].partner=3;
    st.obj[3].wrestler=68;st.obj[3].state=ST_HELD;st.obj[3].partner=1;
    eng_state before = st;
    assert(wf_native_pair_scan(&st,&out) == 0);
    assert(out.frame == 330 && out.count == 2);
    assert(out.event[0].attacker == 0 && out.event[0].victim == 2 && out.event[0].move==0x2c);
    assert(out.event[1].attacker == 1 && out.event[1].victim == 3 && out.event[1].move==0x31);
    assert(!memcmp(&st,&before,sizeof st));
    st.obj[3].partner=2; assert(wf_native_pair_scan(&st,&out)==0 && out.count==1);
    st.obj[2].active=0;assert(wf_native_pair_scan(&st,&out)==0 && out.count==0);
    rumble=1;wf_native_pair_audit_tick(&st);rumble=0;
    puts("CP433_NATIVE_PAIR_AUDIT_PASS");
    return 0;
}
