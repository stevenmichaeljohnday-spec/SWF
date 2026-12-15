#include "cp455_frame_delta.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 uint8_t s0[1024]={0},s1[1024]={0},p0[768]={0},p1[768]={0};
 swf455_frame_delta d;
 assert(!swf455_compare_frames(s0,sizeof s0,p0,sizeof p0,s1,sizeof s1,p1,sizeof p1,&d));
 assert(!d.changed_records&&!d.changed_palette_entries&&!d.enabled_records_current);
 s1[2]=0;s1[3]=1;/* activate record 0 */
 s1[14]=3;/* record 1 changes */
 s1[1023]=0x42;/* unmapped sprite-RAM padding */
 p1[256]=0x0a;/* palette entry 128 */
 assert(!swf455_compare_frames(s0,sizeof s0,p0,sizeof p0,s1,sizeof s1,p1,sizeof p1,&d));
 assert(d.changed_records==2&&d.changed_record_indices[0]==0&&d.changed_record_indices[1]==1);
 assert(d.enabled_state_transitions==1&&d.enabled_records_current==1&&d.enabled_records_previous==0);
 assert(d.changed_palette_entries==1&&d.changed_palette_indices[0]==128);
 assert(d.sprite_padding_changed&&d.complete_source_only);
 swf455_frame_delta previous=d;
 assert(swf455_compare_frames(s0,1023,p0,768,s1,1024,p1,768,&d)==-1);
 assert(memcmp(&previous,&d,sizeof d)==0);
 for(unsigned i=0;i<102;i++)s1[i*10+3]=1;
 for(unsigned i=0;i<384;i++)p1[i*2]=1;
 assert(!swf455_compare_frames(s0,1024,p0,768,s1,1024,p1,768,&d));
 assert(d.changed_records==102&&d.changed_palette_entries==384&&d.enabled_records_current==102);
 puts("CP455 Clang PASS: exact 102 sprite records, 384 colour words, transitions, padding and invalid-input atomicity");
 return 0;
}
