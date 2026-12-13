#include "savage_pixels.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static FILE *test_pam(unsigned w,unsigned h, unsigned emitted_bytes, int bad_header) {
    FILE *f=tmpfile();assert(f);
    fprintf(f,"P7\nWIDTH %u\nHEIGHT %u\nDEPTH 4\nMAXVAL 255\nTUPLTYPE %s\nENDHDR\n",w,h,bad_header?"RGB":"RGB_ALPHA");
    for(unsigned i=0;i<emitted_bytes;i++) {
        unsigned char v=(i%4==0?255:(i%4==3?255:0));
        assert(fwrite(&v,1,1,f)==1);
    }
    rewind(f);return f;
}
int main(void) {
    savage_player p={0};savage_draw_command cmd={0};swf_savage_pixels image={0};
    assert(savage_player_bind(&p,7,8502,1)==SAVAGE_PLAYER_OK);
    assert(savage_player_set_track(&p,7,8502,1,0,1)==SAVAGE_PLAYER_OK);
    assert(savage_player_preview_draw(&p,7,8502,1,160,200,&cmd)==SAVAGE_PLAYER_OK);
    assert(cmd.source_width==132 && cmd.source_height==241);
    FILE *f=test_pam(132,241,132u*241u*4u,0);
    assert(swf_savage_pixels_load(f,&cmd,&image)==SWF_SAVAGE_PIX_OK);fclose(f);
    uint32_t buffer[320u*240u];
    for(size_t i=0;i<320u*240u;i++)buffer[i]=0xFF112233u;
    assert(swf_savage_pixels_blit(&image,&cmd,buffer,320,240,320u*240u)==SWF_SAVAGE_PIX_OK);
    assert(buffer[(size_t)cmd.top_px*320u+cmd.left_px]==0xFFFF0000u);
    assert(buffer[0]==0xFF112233u);
    assert(swf_savage_pixels_blit(&image,&cmd,buffer,320,240,1)==SWF_SAVAGE_PIX_INVALID);
    savage_draw_command bad=cmd;bad.draw_width++;
    assert(swf_savage_pixels_blit(&image,&bad,buffer,320,240,320u*240u)==SWF_SAVAGE_PIX_GEOMETRY);
    swf_savage_pixels_free(&image);
    f=test_pam(132,241,200,0);
    assert(swf_savage_pixels_load(f,&cmd,&image)==SWF_SAVAGE_PIX_TRUNCATED);fclose(f);
    f=test_pam(133,241,133u*241u*4u,0);
    assert(swf_savage_pixels_load(f,&cmd,&image)==SWF_SAVAGE_PIX_GEOMETRY);fclose(f);
    f=test_pam(132,241,132u*241u*4u,1);
    assert(swf_savage_pixels_load(f,&cmd,&image)==SWF_SAVAGE_PIX_INVALID);fclose(f);
    assert(!image.rgba);
    assert(savage_player_preview_draw(&p,7,8502,2,160,200,&cmd)==SAVAGE_PLAYER_STALE);
    puts("CP403: original-pixel geometry/41% scaling, framebuffer blit, corrupt-input fail-closed, stale identity PASS");
}
