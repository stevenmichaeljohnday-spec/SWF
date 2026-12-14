#include "wf1989_actor_pose_bridge.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 wf1989_sprite_frame src={0};src.count=4;
 src.parts[0].record_index=2;src.parts[0].tile=200;
 src.parts[1].record_index=2;src.parts[1].tile=201;
 src.parts[2].record_index=4;src.parts[2].tile=202;
 src.parts[3].record_index=6;src.parts[3].tile=203;
 uint16_t ids[2]={2,6};wf1989_actor_sprite_preview a={0};
 assert(wf1989_extract_reviewed_actor(&src,19890020,ids,2,0,&a)==-1);
 assert(wf1989_extract_reviewed_actor(&src,19890020,ids,2,1,&a)==0);
 assert(a.preview.count==3&&a.preview.parts[0].tile==200&&a.preview.parts[1].tile==201&&a.preview.parts[2].tile==203);
 assert(a.performer_id!=0&&a.config_id==19890020&&a.grouping_reviewed&&!a.gameplay_certified);
 ids[1]=2;
 assert(wf1989_extract_reviewed_actor(&src,19890020,ids,2,1,&a)==-1);
 ids[1]=50;
 assert(wf1989_extract_reviewed_actor(&src,19890021,ids,2,1,&a)==0);
 assert(a.preview.count==2&&a.config_id==19890021);
 ids[0]=51;assert(wf1989_extract_reviewed_actor(&src,19890021,ids,2,1,&a)==-2);
 assert(wf1989_extract_reviewed_actor(&src,12345,ids,2,1,&a)==-1);
 puts("CP454 actor grouping PASS: independent 1989 config IDs, manually reviewed record selection, gameplay denied");
}
