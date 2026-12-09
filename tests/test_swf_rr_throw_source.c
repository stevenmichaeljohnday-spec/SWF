#include "swf_rr_throw_source.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    for (unsigned move = 0x19; move <= 0x30; move++) {
        int eligible = move == 0x19 || move == 0x24 || move == 0x30;
        assert(swf_rr_throw_source_valid(move, 4, 8, 8, 4, 1, 1) == eligible);
    }
    assert(!swf_rr_throw_source_valid(0x30, 4, 8, 8, -1, 1, 1));
    assert(!swf_rr_throw_source_valid(0x30, 4, 8, -1, 4, 1, 1));
    assert(!swf_rr_throw_source_valid(0x30, 4, 8, 8, 4, 0, 1));
    assert(!swf_rr_throw_source_valid(0x30, 4, 8, 8, 4, 1, 0));
    assert(!swf_rr_throw_source_valid(0x30, 4, 4, 4, 4, 1, 1));
    assert(!swf_rr_throw_source_valid(0x30, -1, 8, 8, -1, 1, 1));
    puts("CP352 paired-throw source provenance PASS");
    return 0;
}
