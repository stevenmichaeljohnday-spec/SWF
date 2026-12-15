/* CP389 staging-only native package regression; synthetic asset fixtures
 * copy stock 03.pak to the IDs below. Does not certify their appearance. */
#include "engine.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
extern size_t eng_pkg_live_records(void);
int swf_pkg_dynamic_probe(void)
{
    const unsigned high[2] = {100u, 4096u};
    const int expected_hp=eng_pkg_stat(3,"hp",-91);
    const int expected_walk=eng_pkg_stat(3,"walk",-92);
    const uint16_t *original=eng_pkg_palette(3);
    if (expected_hp<=0 || expected_walk<=0 || !original) return 2;
    uint16_t sample[16];memcpy(sample,original,sizeof sample);
    for (int k=0;k<2;k++) {
        unsigned id=high[k];
        int hp=eng_pkg_stat(id,"hp",-1);
        int walk=eng_pkg_stat(id,"walk",-1);
        const uint16_t *pens=eng_pkg_palette(id);
        if (hp!=expected_hp || walk!=expected_walk || !pens || memcmp(pens,sample,sizeof sample))
            return 3+k;
        if (eng_ws_grid_count(id)!=eng_ws_grid_count(3)) return 5+k;
    }
    /* High-ID holder calibration, victim offsets and depth rules must also
       have no 44-record array indexing in the package layer. */
    eng_calib_set(4096,90,5,7,-3);
    eng_voff_set(4096,3,81,4,2);
    eng_depth_set(4096,81,2,1);
    int dx=0,dy=0;
    if (!eng_calib_get(4096,90,5,&dx,&dy) || dx!=7 || dy!=-3) return 7;
    if (!eng_voff_get(4096,3,81,&dx,&dy) || dx!=4 || dy!=2) return 8;
    if (eng_depth_get(4096,81,2)!=1) return 9;
    if (eng_calib_count(4096)!=1 || eng_voff_count(4096)!=1 || eng_depth_count(4096)!=1) return 10;
    if (eng_pkg_live_records()<3) return 11;
    printf("CP389 native: high-id 100 and 4096 package stats/palette; package metadata; %zu live records PASS\n",eng_pkg_live_records());
    return 0;
}
