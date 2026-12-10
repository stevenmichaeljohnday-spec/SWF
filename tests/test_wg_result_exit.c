#include "wg_result_exit.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    for(int team=0;team<=1;team++){
        assert(!wg_result_exit_allowed(team,89,0x40,1));
        assert(wg_result_exit_allowed(team,90,0x40,1));
        assert(wg_result_exit_allowed(team,100,0x41,1));
        assert(!wg_result_exit_allowed(team,100,0x10,1));
        assert(!wg_result_exit_allowed(team,100,0x40,0));
    }
    assert(!wg_result_exit_allowed(-1,120,0x40,1));
    assert(!wg_result_exit_allowed(2,120,0x40,1));
    assert(!wg_result_exit_allowed(0,-1,0x40,1));
    puts("CP359: genuine-winner-only, frame delay, START, opt-in result exit PASS");
    return 0;
}
