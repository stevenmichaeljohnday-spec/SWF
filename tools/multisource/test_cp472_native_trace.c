#include "cp472_native_trace.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
int main(void){
 eng_state *st=calloc(1,sizeof *st);assert(st);
 st->frame=180;st->scene=0;st->rumble_phase=0;
 st->obj[0].active=1;st->obj[0].wrestler=2;
 st->obj[0].sx=95;st->obj[0].sy=77;
 st->obj[0].x=0x640000;st->obj[0].y=0x320000;
 st->obj[0].z=0;st->obj[0].landed=1;
 st->obj[0].anim_sel=22;st->obj[0].frame=3;st->obj[0].move_id=64;
 st->obj[0].partner=-1;
 FILE *out=tmpfile();assert(out);
 assert(swf472_native_trace_header(out)==0);
 assert(swf472_native_trace_frame(out,st)==1);
 rewind(out);char line[2048]={0};
 assert(fgets(line,sizeof line,out)&&strstr(line,"hotspot_sx"));
 assert(fgets(line,sizeof line,out)&&strstr(line,"180,0,2,0,95,77"));
 assert(!fgets(line,sizeof line,out));
 st->rumble_phase=1;
 assert(swf472_native_trace_frame(out,st)==0);
 st->rumble_phase=0;st->scene=6;
 assert(swf472_native_trace_frame(out,st)==0);
 assert(swf472_native_trace_frame(NULL,st)==-1);
 fclose(out);free(st);
 puts("CP472 native telemetry PASS: read-only stock hotspot/state, Rumble exclusion");
}
