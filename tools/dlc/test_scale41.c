#include "scale41.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    assert(swf_scale41(0)==0);
    assert(swf_scale41(1)==0);
    assert(swf_scale41(2)==1);
    assert(swf_scale41(-1)==0);
    assert(swf_scale41(-2)==-1);
    assert(swf_scale41(100)==41);
    assert(swf_scale41(-100)==-41);
    assert(swf_scale41(240)==98);
    assert(swf_scale41(77)==32);
    assert(swf_scale41(8192)==3359);
    assert(swf_scale41(-8192)==-3359);
    for(int i=-8192;i<8192;i++) {
        assert(swf_scale41(i)<=swf_scale41(i+1));
        assert(swf_scale41(i)==-swf_scale41(-i));
    }
    puts("PASS: exact signed 41 percent conversion");
    return 0;
}
