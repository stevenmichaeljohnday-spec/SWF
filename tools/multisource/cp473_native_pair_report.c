#include "cp473_native_pair_timeline.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>
#include <inttypes.h>
static int slot(const char *s,uint32_t *out){
 char *end;errno=0;unsigned long v=strtoul(s,&end,10);
 if(errno||!s[0]||*end||v>31)return 0;
 *out=(uint32_t)v;return 1;
}
int main(int argc,char **argv){
 uint32_t a,b;swf473_native_timeline_report r={0};
 if(argc!=4||!slot(argv[2],&a)||!slot(argv[3],&b)){
   fputs("Usage: cp473_native_pair_report cp472_trace.csv slot_a slot_b\n",stderr);return 2;
 }
 int rc=swf473_analyse_native_csv(argv[1],a,b,&r);
 if(rc!=SWF473_OK){fprintf(stderr,"CP473 trace rejected: %d\n",rc);return 1;}
 printf("{\n  \"trace_type\": \"observed_stock_native_not_imported\",\n");
 printf("  \"slots\": [%u,%u],\n",a,b);
 printf("  \"frames\": %" PRIu64 ",\n  \"first\": %" PRIu64 ",\n  \"last\": %" PRIu64 ",\n",r.frames_observed,r.first_frame,r.last_frame);
 printf("  \"mutual_pair_frames\": %" PRIu64 ",\n  \"pairing_episodes\": %" PRIu64 ",\n  \"first_mutual_frame\": %" PRIu64 ",\n  \"last_mutual_frame\": %" PRIu64 ",\n",r.mutual_pair_frames,r.pairing_episodes,r.first_mutual_frame,r.last_mutual_frame);
 printf("  \"mutual_hotspot_coincidences\": %" PRIu64 ",\n",r.mutual_hotspot_coincidences);
 printf("  \"paired_pose_unchanged_frames\": %" PRIu64 ",\n  \"paired_hotspots_unchanged_frames\": %" PRIu64 ",\n  \"max_consecutive_pose_unchanged\": %" PRIu64 ",\n",r.paired_pose_unchanged_frames,r.paired_hotspots_unchanged_frames,r.max_consecutive_pose_unchanged);
 printf("  \"animation_changes\": [%" PRIu64 ",%" PRIu64 "],\n  \"animation_frame_advances\": [%" PRIu64 ",%" PRIu64 "],\n",r.slot_a_animation_changes,r.slot_b_animation_changes,r.slot_a_frame_advances,r.slot_b_frame_advances);
 puts("  \"source_pair_crosswalk_certified\": false,\n  \"feet_measured\": false,\n  \"impact_timing_certified\": false,\n  \"gameplay_certified\": false\n}");
 return 0;
}
