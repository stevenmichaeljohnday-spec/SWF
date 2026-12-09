#include "swf_rr_ticker_model.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    swf_rr_ticker_member people[] = {
        {12, 0, "RANDY SAVAGE"}, {7, -1, "MR PERFECT"},
        {0, 1, "HULK HOGAN"}
    };
    char text[256];
    assert(swf_rr_ticker_text(text, sizeof text, people, 3) > 10);
    assert(strstr(text, "RANDY SAVAGE P1"));
    assert(strstr(text, "MR PERFECT"));
    assert(strstr(text, "HULK HOGAN P2"));
    people[1] = people[2];
    swf_rr_ticker_text(text, sizeof text, people, 2);
    assert(!strstr(text, "PERFECT"));
    assert(!swf_rr_ticker_text(text, 0, people, 2));
    assert(swf_rr_ticker_text(text, 9, people, 2) == 0);
    assert(swf_rr_ticker_scroll_px(0, 100, 4) == 0);
    assert(swf_rr_ticker_scroll_px(16, 100, 4) == 4);
    assert(swf_rr_ticker_scroll_px(2400, 100, 4) == 0);
    assert(swf_rr_ticker_scroll_px(50, 0, 4) == 0);
    puts("swf-rr-ticker: PASS dynamic names, P1/P2, removal, bounds, scroll");
    return 0;
}
