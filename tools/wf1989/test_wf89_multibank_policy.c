#include "wf89_multibank_policy.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    for (unsigned low=0;low<16;low++) {
        assert(wf89_source_bank_index((unsigned char)low)==0);
        assert(wf89_source_bank_index((unsigned char)(0x10u|low))==1);
        for (unsigned b=2;b<=15;b++)
            assert(wf89_source_bank_index((unsigned char)((b<<4)|low))==-1);
    }
    puts("CP436_WF89_ORIGINAL_BANK_SELECTOR_PASS");
    return 0;
}
