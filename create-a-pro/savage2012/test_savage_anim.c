#include "savage_anim.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
static uint32_t scale41(uint32_t x){return (uint32_t)(((uint64_t)x*41+50)/100);}
int main(void){
  struct {uint32_t id; size_t n;} sequences[]={{0,1},{1,4},{2,6},{3,3},{4,2},{23,6},{28,5},{41,2},{54,4},{55,5},{10000,16}};
  size_t total=0;
  assert(swf_savage_catalog_count()==54);
  for(size_t i=0;i<sizeof(sequences)/sizeof(sequences[0]);i++){
    uint32_t id=sequences[i].id;size_t n=sequences[i].n;
    assert(swf_savage_frame_count(id)==n);
    for(size_t j=0;j<n;j++){
      const swf_savage_frame *f=swf_savage_frame_at(id,j);
      assert(f && f->frame_index==j && f->source_filename);
      assert(f->display_width==scale41(f->source_width));
      assert(f->display_height==scale41(f->source_height));
      assert(swf_savage_next_frame(id,j,1)==(j+1)%n);
      assert(swf_savage_next_frame(id,j,0)==(j+1<n?j+1:n-1));
      total++;
    }
  }
  assert(total==swf_savage_catalog_count());
  assert(swf_savage_frame_at(99999,0)==NULL);
  assert(swf_savage_frame_count(99999)==0);
  assert(swf_savage_next_frame(99999,4,1)==0);
  puts("CP400 original source Savage 54-frame/11-track C11 metadata PASS");
}
