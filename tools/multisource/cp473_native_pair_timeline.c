#include "cp473_native_pair_timeline.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

static const char header[]="native_frame,slot,wrestler,scene,hotspot_sx,hotspot_sy,world_x16,world_y16,world_z16,cam_x16,cam_y16,landed_flag,state,animation_selector,animation_frame,move_id,reaction_id,partner,hold_count,hit_mask";
typedef struct {
 uint64_t frame;
 int32_t slot,scene,sx,sy,partner;
 uint32_t state,animation,ordinal,move;
} actor_record;
static int parse_integer(const char *s,int64_t *v){
 char *end=NULL; long long value;
 if(!s||!*s||*s==' '||*s=='\t')return 0;
 errno=0; value=strtoll(s,&end,10);
 if(errno||!end||*end) return 0;
 *v=(int64_t)value;return 1;
}
static int parse_record(char *line,actor_record *out){
 int64_t v[20]; char *token=line;
 for(int i=0;i<20;i++){
  char *sep=strchr(token,',');
  if(i<19){if(!sep)return 0;*sep='\0';}
  else if(sep)return 0;
  if(!parse_integer(token,&v[i]))return 0;
  token=sep?sep+1:NULL;
 }
 if(v[0]<1||v[1]<0||v[1]>31||v[3]<0||v[3]>INT32_MAX||
    v[4]<INT32_MIN||v[4]>INT32_MAX||v[5]<INT32_MIN||v[5]>INT32_MAX||
    v[12]<0||v[12]>UINT32_MAX||v[13]<0||v[13]>UINT32_MAX||
    v[14]<0||v[14]>UINT32_MAX||v[15]<0||v[15]>UINT32_MAX||
    v[17]<-1||v[17]>31)return 0;
 *out=(actor_record){(uint64_t)v[0],(int32_t)v[1],(int32_t)v[3],
  (int32_t)v[4],(int32_t)v[5],(int32_t)v[17],(uint32_t)v[12],
  (uint32_t)v[13],(uint32_t)v[14],(uint32_t)v[15]};
 return 1;
}
static int unchanged_pose(const actor_record *a,const actor_record *b){
 return a->state==b->state&&a->animation==b->animation&&
        a->ordinal==b->ordinal&&a->move==b->move;
}
static int same_hotspot(const actor_record *a,const actor_record *b){
 return a->sx==b->sx&&a->sy==b->sy;
}
static void accumulate(swf473_native_timeline_report *r,
 const actor_record *a,const actor_record *b,
 const actor_record *old_a,const actor_record *old_b,
 int have_previous,uint64_t *mutual_run,uint64_t *pose_run,int *previous_mutual){
 int mutual=(a->partner==b->slot && b->partner==a->slot);
 r->frames_observed++;
 if(mutual){
  r->mutual_pair_frames++;
  r->last_mutual_frame=a->frame;
  if(!r->first_mutual_frame)r->first_mutual_frame=a->frame;
  if(!*previous_mutual)r->pairing_episodes++;
  (*mutual_run)++;
  if(*mutual_run>r->max_consecutive_mutual_frames)
    r->max_consecutive_mutual_frames=*mutual_run;
  if(same_hotspot(a,b))r->mutual_hotspot_coincidences++;
  if(have_previous&&*previous_mutual){
    if(same_hotspot(a,old_a)&&same_hotspot(b,old_b))
      r->paired_hotspots_unchanged_frames++;
    if(unchanged_pose(a,old_a)&&unchanged_pose(b,old_b)){
      r->paired_pose_unchanged_frames++;
      (*pose_run)++;
      if(*pose_run>r->max_consecutive_pose_unchanged)
        r->max_consecutive_pose_unchanged=*pose_run;
    }else *pose_run=0;
  }
 }else{r->unpaired_frames++;*mutual_run=0;*pose_run=0;}
 if(have_previous){
   if(a->animation!=old_a->animation)r->slot_a_animation_changes++;
   if(b->animation!=old_b->animation)r->slot_b_animation_changes++;
   if(a->animation==old_a->animation&&a->ordinal>old_a->ordinal)
     r->slot_a_frame_advances++;
   if(b->animation==old_b->animation&&b->ordinal>old_b->ordinal)
     r->slot_b_frame_advances++;
 }
 *previous_mutual=mutual;
}
int swf473_analyse_native_csv(const char *path,uint32_t slot_a,uint32_t slot_b,
                              swf473_native_timeline_report *out){
 if(!path||!out||slot_a==slot_b||slot_a>31||slot_b>31)return SWF473_BAD;
 FILE *f=fopen(path,"rb");if(!f)return SWF473_BAD;
 int status=SWF473_MALFORMED;
 char line[1024];
 if(!fgets(line,sizeof line,f))goto done;
 line[strcspn(line,"\r\n")]='\0';
 if(strcmp(line,header))goto done;
 swf473_native_timeline_report report={0};
 report.slot_a=slot_a;report.slot_b=slot_b;
 actor_record pair[2]={{0},{0}},previous[2]={{0},{0}};
 uint8_t seen=0,have_previous=0;
 uint64_t current=0,mutual_run=0,pose_run=0;
 int previous_mutual=0;
 while(fgets(line,sizeof line,f)){
   if(!strchr(line,'\n')&&!feof(f))goto done;
   line[strcspn(line,"\r\n")]='\0';
   actor_record row;
   if(!parse_record(line,&row)||row.scene!=0)goto done;
   if(current==0){current=row.frame;report.first_frame=current;}
   if(row.frame!=current){
     if(row.frame!=current+1||seen!=3)return fclose(f),SWF473_INCOMPLETE;
     accumulate(&report,&pair[0],&pair[1],&previous[0],&previous[1],
        have_previous,&mutual_run,&pose_run,&previous_mutual);
     previous[0]=pair[0];previous[1]=pair[1];have_previous=1;
     current=row.frame;seen=0;
     if(report.frames_observed>=100000u){status=SWF473_RANGE;goto done;}
   }
   if(row.slot==(int32_t)slot_a){if(seen&1u)goto done;pair[0]=row;seen|=1u;}
   else if(row.slot==(int32_t)slot_b){if(seen&2u)goto done;pair[1]=row;seen|=2u;}
 }
 if(ferror(f)){status=SWF473_MALFORMED;goto done;}
 if(!current||seen!=3){status=SWF473_INCOMPLETE;goto done;}
 accumulate(&report,&pair[0],&pair[1],&previous[0],&previous[1],
            have_previous,&mutual_run,&pose_run,&previous_mutual);
 report.last_frame=current;
 report.native_stock_observation=1;
 /* These 4 flags remain zero: a hotspot equality is NOT an impact. */
 *out=report;
 status=SWF473_OK;
done:
 fclose(f);return status;
}
