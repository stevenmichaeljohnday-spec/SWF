/* Source-original 1989 pose ingestion through the universal native compositor.
 * Caller supplies externally verified content keys and original dimensions;
 * no 1989 animation timing or move ID is fabricated. */
#include "wf_source_compositor.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
static uint32_t px[320u*240u];
int main(int argc,char **argv) {
 if(argc!=5)return 2;
 for(size_t i=0;i<320u*240u;i++)px[i]=0x122334;
 wf_sc_raw_request hogan={argv[2],44,87,70,70,0};
 wf_sc_raw_request andre={argv[3],49,102,198,52,0};
 wf_sc_draw_result h={0},a={0};
 assert(wf_sc_raw_probe(argv[1],&hogan,320,240)==WF_SC_OK);
 assert(wf_sc_raw_probe(argv[1],&andre,320,240)==WF_SC_OK);
 assert(wf_sc_raw_draw(argv[1],&hogan,px,320,240,320,&h)==WF_SC_OK);
 assert(wf_sc_raw_draw(argv[1],&andre,px,320,240,320,&a)==WF_SC_OK);
 assert(h.width==44&&h.height==87&&h.drawn_pixels>100);
 assert(a.width==49&&a.height==102&&a.drawn_pixels>100);
 assert(!strcmp(h.asset_key,argv[2])&&!strcmp(a.asset_key,argv[3]));
 wf_sc_raw_request invalid=andre;invalid.expected_width=50;
 assert(wf_sc_raw_draw(argv[1],&invalid,px,320,240,320,&a)==WF_SC_PNG_MISMATCH);
 FILE *f=fopen(argv[4],"wb");
 if(f) {
  fprintf(f,"P6\n320 240\n255\n");
  for(size_t i=0;i<320u*240u;i++) {
   unsigned char rgb[3]={(unsigned char)(px[i]>>16),
      (unsigned char)(px[i]>>8),(unsigned char)px[i]};
   assert(fwrite(rgb,1,3,f)==3);
  }
  fclose(f);
 }
 wf_sc_cache_reset();
 puts("PASS CP444 authentic original 1989 Hogan/Andre PNGs at source-native dimensions via shared C compositor");
 return 0;
}
