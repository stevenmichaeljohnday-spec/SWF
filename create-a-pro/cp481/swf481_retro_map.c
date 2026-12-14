/* SWF CP481: read-only RetroMania/GameMaker sprite crosswalk.
   Source contains no copyrighted donor artwork or executable bytes.
   Validated on the actual 73,641,532-byte RetroMania 2025.09.12 data.win.
   All source coordinates and frame ordinals are preserved verbatim. */
#include "swf481_retro_map.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ITEMS 300000u
#define MAX_FRAMES 1500000u
#define MAX_SPRITE_NAME 192u
static uint32_t u32(const unsigned char*p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static uint16_t u16(const unsigned char*p){return (uint16_t)(p[0]|(uint16_t)(p[1]<<8));}
static int range(size_t n,uint64_t a,uint64_t len){return a<=n && len<=n-a;}
static int chunk_range(const swf479_chunk*c,uint64_t at,uint64_t len){return c && at>=c->offset && at+len<=c->offset+c->length;}
static int table(const unsigned char*b,size_t n,const swf479_chunk*c,uint32_t **v,uint32_t *count){
 if(!chunk_range(c,c->offset,4))return -1;
 uint32_t m=u32(b+c->offset);if(m>MAX_ITEMS||!chunk_range(c,c->offset,4ull+4ull*m))return -1;
 uint32_t *p=calloc(m?m:1,sizeof(uint32_t));if(!p)return -1;
 for(uint32_t i=0;i<m;i++){
  uint32_t at=u32(b+c->offset+4ull+4ull*i);
  if(at>=n||!chunk_range(c,at,1)||(i && at<=p[i-1])){free(p);return -1;}
  p[i]=at;
 }
 *v=p;*count=m;return 0;
}
static int string_at(const unsigned char*b,size_t n,const swf479_chunk*c,uint32_t at,char *dst,size_t dstcap){
 if(!range(n,at,1)||!chunk_range(c,at,1)||!dstcap)return -1;
 uint64_t end=c->offset+c->length;size_t k=0;
 while(at+k<end && k+1<dstcap){
  unsigned char ch=b[at+k];if(ch==0){if(!k)return -1;dst[k]=0;return 0;}
  if(ch<32||ch>126)return -1;
  dst[k++]=(char)ch;
 }
 return -1;
}
void swf481_free(swf481_catalog*c){if(!c)return;free(c->sprites);free(c->pages);free(c->frame_page);free(c->groups);free(c->texture_group);*c=(swf481_catalog){0};}
int swf481_get(const swf481_catalog*c,uint32_t sprite,uint32_t frame,const swf481_page**out){
 if(!c||!out||sprite>=c->nsprites)return -1;
 const swf481_sprite*s=&c->sprites[sprite];
 if(frame>=s->frame_count || s->frame_start>=c->nframes || frame>c->nframes-1-s->frame_start)return -1;
 uint32_t i=c->frame_page[s->frame_start+frame];if(i>=c->npages)return -1;
 *out=&c->pages[i];return 0;
}
int swf481_get_group(const swf481_catalog*c,uint16_t id,const char**out){
 if(!c||!out||id>=c->ntextures||c->texture_group[id]>=c->ngroups)return -1;
 *out=c->groups[c->texture_group[id]].name;return 0;
}
int swf481_parse(const unsigned char*b,size_t n,const swf479_directory*d,swf481_catalog*out){
 if(!b||!d||!out||n<32||n>UINT32_MAX)return -1;
 const swf479_chunk *sp=NULL,*tp=NULL,*tx=NULL,*st=NULL,*tg=NULL;
 if(swf479_find_chunk(d,"SPRT",&sp)||swf479_find_chunk(d,"TPAG",&tp)||
    swf479_find_chunk(d,"STRG",&st)||swf479_find_chunk(d,"TXTR",&tx)||
    swf479_find_chunk(d,"TGIN",&tg))return -1;
 uint32_t *spos=NULL,*tpos=NULL,*xpos=NULL,*gpos=NULL,ns=0,nt=0,nx=0,ng=0;
 swf481_catalog c={0};int rc=-1;
 if(table(b,n,sp,&spos,&ns)||table(b,n,tp,&tpos,&nt)||table(b,n,tx,&xpos,&nx))goto end;
 if(ns>MAX_ITEMS||nt>MAX_ITEMS||nx>65535u)goto end;
 c.sprites=calloc(ns?ns:1,sizeof(*c.sprites));c.pages=calloc(nt?nt:1,sizeof(*c.pages));
 c.texture_group=malloc((nx?nx:1)*sizeof(*c.texture_group));
 if(!c.sprites||!c.pages||!c.texture_group)goto end;
 c.nsprites=ns;c.npages=nt;c.ntextures=nx;
 for(uint32_t i=0;i<nx;i++)c.texture_group[i]=UINT32_MAX;
 for(uint32_t i=0;i<nt;i++){
  uint32_t pos=tpos[i];if(!chunk_range(tp,pos,22)|| (i+1<nt && tpos[i+1]-pos!=22))goto end;
  const unsigned char*p=b+pos;swf481_page*r=&c.pages[i];
  r->x=u16(p);r->y=u16(p+2);r->w=u16(p+4);r->h=u16(p+6);
  r->offset_x=u16(p+8);r->offset_y=u16(p+10);r->trim_w=u16(p+12);r->trim_h=u16(p+14);
  r->canvas_w=u16(p+16);r->canvas_h=u16(p+18);r->texture_id=u16(p+20);
  if(!r->w||!r->h||!r->canvas_w||!r->canvas_h||r->texture_id>=nx||
    r->w!=r->trim_w||r->h!=r->trim_h||r->offset_x+r->w>r->canvas_w||r->offset_y+r->h>r->canvas_h)goto end;
 }
 /* Modern Sprite data layout for recovered 2025 build: 88-byte header,
    count at +84, TPAG pointers +88. Additional tail is sprite mask data. */
 uint32_t total=0;
 for(uint32_t i=0;i<ns;i++){
  uint32_t pos=spos[i],finish=i+1<ns?spos[i+1]:(uint32_t)(sp->offset+sp->length);
  if(!chunk_range(sp,pos,88)||finish<pos+92)goto end;
  const unsigned char*p=b+pos;uint32_t count=u32(p+84),w=u32(p+4),h=u32(p+8);
  if(count>MAX_FRAMES||total>MAX_FRAMES-count||!w||!h||w>16384||h>16384||
     !chunk_range(sp,pos,88ull+4ull*count)||finish-pos<88ull+4ull*count+4ull)goto end;
  swf481_sprite*s=&c.sprites[i];s->file_offset=pos;s->width=w;s->height=h;s->frame_start=total;s->frame_count=count;
  if(string_at(b,n,st,u32(p),s->name,sizeof(s->name)))goto end;
  total+=count;
 }
 c.frame_page=malloc((total?total:1)*sizeof(uint32_t));if(!c.frame_page)goto end;c.nframes=total;
 /* Because TPAG pointers are monotone, binary search is safe and faster than
    a 145k linear scan for every one of ~150k sprite frame references. */
 for(uint32_t i=0;i<ns;i++){
  const swf481_sprite*s=&c.sprites[i];
  for(uint32_t j=0;j<s->frame_count;j++){
   uint32_t ptr=u32(b+s->file_offset+88ull+4ull*j),low=0,high=nt;
   while(low<high){uint32_t mid=low+(high-low)/2;if(tpos[mid]<ptr)low=mid+1;else high=mid;}
   if(low==nt||tpos[low]!=ptr)goto end;
   c.frame_page[s->frame_start+j]=low;
  }
 }
 /* TGIN starts with group count 1 at +0 then actual group pointer table at +8. */
 if(!chunk_range(tg,tg->offset,8))goto end;
 ng=u32(b+tg->offset+4);if(ng>1024||!chunk_range(tg,tg->offset,8ull+4ull*ng))goto end;
 gpos=calloc(ng?ng:1,sizeof(uint32_t));c.groups=calloc(ng?ng:1,sizeof(*c.groups));
 if(!gpos||!c.groups)goto end;
 c.ngroups=ng;
 for(uint32_t i=0;i<ng;i++){
  uint32_t off=u32(b+tg->offset+8ull+4ull*i);
  if(!chunk_range(tg,off,40))goto end;gpos[i]=off;
  swf481_group*g=&c.groups[i];if(string_at(b,n,st,u32(b+off),g->name,sizeof(g->name)))goto end;
  uint32_t count=u32(b+off+36);
  if(count>nx||!chunk_range(tg,off,40ull+4ull*count))goto end;
  g->first_texture=count?u32(b+off+40):0;g->texture_count=count;
  for(uint32_t j=0;j<count;j++){
   uint32_t texture=u32(b+off+40ull+4ull*j);
   if(texture>=nx||c.texture_group[texture]!=UINT32_MAX)goto end;
   c.texture_group[texture]=i;
  }
 }
 /* Not every inline/sentinel texture necessarily belongs to a named TGIN group. */
 *out=c;c=(swf481_catalog){0};rc=0;
end:free(spos);free(tpos);free(xpos);free(gpos);swf481_free(&c);return rc;
}
