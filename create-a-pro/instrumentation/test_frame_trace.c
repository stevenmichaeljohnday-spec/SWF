#define _POSIX_C_SOURCE 200809L
#include "frame_trace.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    const char *path = "trace_test.jsonl";
    assert(setenv("SWF_FRAME_TRACE", path,1)==0);
    swf_frame_trace_event e = {1024,2,7,3,0x189u,148,97,10,14,8};
    swf_frame_trace_observe(&e);
    assert(swf_frame_trace_count()==1);
    e.sprite_first=20;e.sprite_end=10;swf_frame_trace_observe(&e);
    assert(swf_frame_trace_count()==1);
    swf_frame_trace_observe(NULL);
    swf_frame_trace_close();
    FILE *fp=fopen(path,"rb");assert(fp);
    char buffer[1024];assert(fgets(buffer,sizeof buffer,fp));
    assert(strstr(buffer,"certified_contact\":false")!=NULL);
    assert(fgets(buffer,sizeof buffer,fp));
    assert(strstr(buffer,"\"actor\":2") && strstr(buffer,"\"pose\":393"));
    assert(!fgets(buffer,sizeof buffer,fp));
    fclose(fp);remove(path);
    puts("CP396 native sprite emission trace unit: PASS");
    return 0;
}
