
#include "swf480_sprite_map.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void wr32(unsigned char*p,unsigned v){for(int i=0;i<4;i++)p[i]=(unsigned char)(v>>(8*i));}
static void wr16(unsigned char*p,unsigned v){p[0]=(unsigned char)v;p[1]=(unsigned char)(v>>8);}
static size_t fixture(unsigned char*b){
 memset(b,0,256);memcpy(b,"FORM",4);size_t a=8;
 memcpy(b+a,"STRG",4);wr32(b+a+4,16);a+=8;
 size_t strg=a;memcpy(b+a+4,"SprTest",8);a+=16;
 memcpy(b+a,"TPAG",4);wr32(b+a+4,30);a+=8;
 size_t tp=a;wr32(b+a,1);wr32(b+a+4,(unsigned)(a+8));a+=8;
 wr16(b+a+0,2);wr16(b+a+2,3);wr16(b+a+4,8);wr16(b+a+6,10);
 wr16(b+a+8,0);wr16(b+a+10,0);wr16(b+a+12,8);wr16(b+a+14,10);
 wr16(b+a+16,8);wr16(b+a+18,10);wr16(b+a+20,0);a+=22;
 memcpy(b+a,"SPRT",4);wr32(b+a+4,84);a+=8;
 wr32(b+a,1);wr32(b+a+4,(unsigned)(a+8));a+=8;
 wr32(b+a,(unsigned)(strg+4));wr32(b+a+4,8);wr32(b+a+8,10);wr32(b+a+68,1);
 wr32(b+a+72,(unsigned)(tp+8));a+=76;wr32(b+4,(unsigned)(a-8));return a;
}
int main(void){
 unsigned char b[256];size_t n=fixture(b);swf479_directory d={0};swf480_map m={0};
 assert(!swf479_parse_form(b,n,&d));assert(!swf480_parse_legacy(b,n,&d,&m));
 assert(m.sprite_count==1&&m.page_count==1&&m.frame_count==1);
 assert(!strcmp(m.sprites[0].name,"SprTest"));
 const swf480_tpag*p=NULL;
 assert(!swf480_frame_page(&m,0,0,&p)&&p->source_x==2&&p->source_y==3&&p->source_w==8&&p->source_h==10);
 assert(swf480_frame_page(&m,0,1,&p)!=0);swf480_map_free(&m);swf479_free(&d);
 n=fixture(b);size_t sprite=8+(8+16)+(8+30)+8+8;
 wr32(b+sprite+72,0xffffffffu);m.page_count=789;
 assert(!swf479_parse_form(b,n,&d));
 assert(swf480_parse_legacy(b,n,&d,&m)==SWF480_UNSUPPORTED&&m.page_count==789);
 swf479_free(&d);
 n=fixture(b);size_t tp=8+(8+16)+8+8;wr16(b+tp+4,0);
 assert(!swf479_parse_form(b,n,&d));
 assert(swf480_parse_legacy(b,n,&d,&m)==SWF480_INVALID&&m.page_count==789);
 swf479_free(&d);
 puts("CP480 synthetic SPRT->TPAG pointer/name/frame crosswalk PASS");return 0;
}
