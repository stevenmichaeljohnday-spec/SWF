#include "wf1989_actor_pose_bridge.h"
#include <string.h>
int wf1989_extract_reviewed_actor(const wf1989_sprite_frame *src,
 uint32_t config_id,const uint16_t *records,size_t n,
 int reviewed,wf1989_actor_sprite_preview *out){
 const wf1989_roster_entry *entry=wf1989_find_config(config_id);
 if(!src||!out||!records||!entry||reviewed!=1||!n||n>102||
    src->count>WF1989_SPR_MAX_PARTS ||src->count==0)return -1;
 unsigned char selected[102]={0};
 for(size_t i=0;i<n;i++){
  if(records[i]>=102||selected[records[i]])return -1;
  selected[records[i]]=1;
 }
 wf1989_actor_sprite_preview tmp={0};
 tmp.performer_id=entry->performer_id;
 tmp.config_id=config_id;tmp.selected_records=(uint32_t)n;
 for(uint32_t i=0;i<src->count;i++){
  wf1989_sprite_part p=src->parts[i];
  if(p.record_index>=102)return -1;
  if(selected[p.record_index])tmp.preview.parts[tmp.preview.count++]=p;
 }
 if(!tmp.preview.count)return -2;
 /* Reviewed grouping is not reviewed anatomy, original frame timing or
  * production art certification. The independent character remains gated. */
 tmp.grouping_reviewed=1;tmp.gameplay_certified=0;
 *out=tmp;return 0;
}
