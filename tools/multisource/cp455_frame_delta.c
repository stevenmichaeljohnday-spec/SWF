#include "cp455_frame_delta.h"
#include <string.h>
static uint16_t be16(const uint8_t *p){return (uint16_t)(((uint16_t)p[0]<<8)|p[1]);}
int swf455_compare_frames(const uint8_t *sb,size_t sbs,const uint8_t *pb,size_t pbs,
 const uint8_t *sa,size_t sas,const uint8_t *pa,size_t pas,swf455_frame_delta *out){
 if(!sb||!pb||!sa||!pa||!out||sbs!=WF1989_SPR_RAM_BYTES||sas!=WF1989_SPR_RAM_BYTES||
    pbs!=WF1989_PALETTE_RAM_BYTES||pas!=WF1989_PALETTE_RAM_BYTES)return -1;
 swf455_frame_delta tmp={0};
 for(uint16_t i=0;i<WF1989_SPR_RECORD_COUNT;i++){
  size_t offset=(size_t)i*WF1989_SPR_RECORD_BYTES;
  uint8_t a=(uint8_t)(be16(sb+offset+2u)&1u),b=(uint8_t)(be16(sa+offset+2u)&1u);
  tmp.enabled_records_previous+=a;tmp.enabled_records_current+=b;
  tmp.enabled_state_transitions+=(uint16_t)(a!=b);
  if(memcmp(sb+offset,sa+offset,WF1989_SPR_RECORD_BYTES))
   tmp.changed_record_indices[tmp.changed_records++]=i;
 }
 tmp.sprite_padding_changed=(uint8_t)(memcmp(sb+WF1989_SPR_RECORD_COUNT*WF1989_SPR_RECORD_BYTES,
    sa+WF1989_SPR_RECORD_COUNT*WF1989_SPR_RECORD_BYTES,
    WF1989_SPR_RAM_BYTES-WF1989_SPR_RECORD_COUNT*WF1989_SPR_RECORD_BYTES)!=0);
 for(uint16_t i=0;i<WF1989_PALETTE_RAM_BYTES/2u;i++)
  if(be16(pb+2u*i)!=be16(pa+2u*i))tmp.changed_palette_indices[tmp.changed_palette_entries++]=i;
 tmp.complete_source_only=1;
 *out=tmp;return 0;
}
