#include "savage_anim.h"
static const swf_savage_frame frames[] = {
#include "savage_tracks.inc"
};
#define COUNT (sizeof(frames)/sizeof(frames[0]))
size_t swf_savage_catalog_count(void) {return COUNT;}
size_t swf_savage_frame_count(uint32_t id) {
  size_t n=0;
  for(size_t i=0;i<COUNT;i++) if(frames[i].animation_id==id) n++;
  return n;
}
const swf_savage_frame *swf_savage_frame_at(uint32_t id, size_t index) {
  for(size_t i=0;i<COUNT;i++)
    if(frames[i].animation_id==id && frames[i].frame_index==index) return &frames[i];
  return NULL;
}
size_t swf_savage_next_frame(uint32_t id, size_t current, int loop) {
  size_t n=swf_savage_frame_count(id);
  if(!n) return 0;
  if(current>=n) return loop ? 0 : n-1;
  if(current+1<n) return current+1;
  return loop ? 0 : n-1;
}
