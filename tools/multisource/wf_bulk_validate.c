#include "wf_bulk_gate.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Standalone bulk manifest acceptance test for entire private staging batch.
 * Format: source,family,evidence,scale,width,height,actor_key,asset_key,move_id
 * Exactly nine tab-separated integer fields, no source pixels or usernames. */
int main(int argc,char **argv) {
 if(argc != 2) { fprintf(stderr,"usage: wf_bulk_validate batch.tsv\n"); return 2; }
 FILE *f=fopen(argv[1],"rb");
 if(!f) { perror("open"); return 2; }
 size_t cap=1024,n=0;
 wf_bulk_asset *rows=calloc(cap,sizeof(*rows));
 if(!rows) { fclose(f); return 2; }
 char buf[256]; int failed=0;
 while(fgets(buf,sizeof(buf),f)) {
  if(buf[0]=='#') continue;
  if(!strchr(buf,'\n') && !feof(f)) { failed=1; break; }
  if(n>=cap) {
   if(cap>100000u) { failed=1; break; }
   cap*=2;
   wf_bulk_asset *grown=realloc(rows,cap*sizeof(*rows));
   if(!grown) { failed=1; break; }
   rows=grown;
  }
  unsigned source,family,evidence,scale,w,h,move;
  uint64_t actor,asset;
  int count=sscanf(buf,"%u\t%u\t%u\t%u\t%u\t%u\t%"SCNu64"\t%"SCNu64"\t%u",
    &source,&family,&evidence,&scale,&w,&h,&actor,&asset,&move);
  if(count!=9 || source>65535 || family>65535 || evidence>65535 ||
     scale>65535 || w>65535 || h>65535) { failed=1; break; }
  rows[n++]=(wf_bulk_asset){actor,asset,move,(uint16_t)source,(uint16_t)family,
                             (uint16_t)evidence,(uint16_t)scale,(uint16_t)w,(uint16_t)h};
 }
 if(ferror(f)) failed=1;
 fclose(f);
 if(failed) { fprintf(stderr,"REJECT invalid TSV row\n"); free(rows); return 1; }
 int valid=wf_bulk_validate(rows,n);
 if(valid!=0) { fprintf(stderr,"REJECT batch validation code=%d\n",valid);free(rows);return 1; }
 size_t ready=0;
 for(size_t i=0;i<n;i++) ready+=wf_bulk_native_ready(&rows[i]);
 printf("PASS CP442 source-aware bulk factory rows=%zu wf2012=%zu superstars=%zu retromania=%zu ready=%zu\n",
    n,wf_bulk_count(rows,n,WF_BULK_2012,0),
      wf_bulk_count(rows,n,WF_BULK_SUPERSTARS,0),
      wf_bulk_count(rows,n,WF_BULK_RETROMANIA,0),ready);
 free(rows);return 0;
}
