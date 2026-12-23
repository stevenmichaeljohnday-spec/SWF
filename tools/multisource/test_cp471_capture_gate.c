#include "cp471_native_capture.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 static uint32_t frame[320*240];
 swf471_preview_result r={0};r.composited_pixels=999;
 const char *bad="/tmp/cp471_wrong_source.argb";
 const char *out="/tmp/cp471_wrong_source.ppm";
 FILE *f=fopen(bad,"wb");assert(f);
 static const unsigned char fake[54*99*4]={0};
 assert(fwrite(fake,1,sizeof fake,f)==sizeof fake);
 assert(fclose(f)==0);
 assert(swf471_native_savage_capture(bad,frame,320,240,96,80,80,out,&r)==SWF471_NOT_READY);
 assert(r.composited_pixels==999&&frame[0]==0);
 assert(swf471_native_savage_capture("/tmp/cp471_missing.argb",frame,320,240,96,80,80,out,&r)==SWF471_NOT_READY);
 assert(swf471_native_savage_capture(bad,frame,513,240,96,80,80,out,&r)==SWF471_BAD);
 remove(bad);
 FILE *nonexistent=fopen(out,"rb");assert(!nonexistent);
 puts("CP471 SHA-256 input gate PASS: corrupt/missing artwork rejected; no output");
 return 0;
}
