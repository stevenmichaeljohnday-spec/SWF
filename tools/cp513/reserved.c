#include "wrestler_factory.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    eng_obj obj;
    memset(&obj, 0x55, sizeof obj);
    unsigned char original[sizeof obj];
    memcpy(original, &obj, sizeof obj);
    for (int i = -1; i <= ENG_WS_EXT_MAX; ++i) {
        if (i >= ENG_WS_MAX && i < ENG_CLASS_SLOT0) continue;
        swf_definition def = {i, 100, 1, 1, 0};
        assert(!swf_construct(&obj, &def, 0, 0, 0));
        assert(!memcmp(original, &obj, sizeof obj));
    }
    puts("PASS reserved IDs and out-of-range IDs rejected without mutation");
}
