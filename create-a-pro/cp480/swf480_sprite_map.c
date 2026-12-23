
#include "swf480_sprite_map.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define MAX_RECORDS 262144u
#define MAX_FRAMES 1048576u
static uint32_t rd32(const uint8_t*p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static uint16_t rd16(const uint8_t*p){return (uint16_t)(p[0]|(uint16_t)(p[1]<<8));}
static int in_chunk(const swf479_chunk*c,uint32_t offset,uint32_t count){if(!c||offset<c->offset)return 0;return (uint64_t)offset+count<=(uint64_t)c->offset+c->length;}
static int table(const uint8_t *data,size_t size,const swf479_chunk *c,uint32_t **positions,uint32_t *n){
 if(!in_chunk(c,(uint32_t)c->offset,4))return SWF480_INVALID;
 uint32_t count=rd32(data+c->offset);
 if(count>MAX_RECORDS||(uint64_t)4+4*count>c->length)return SWF480_INVALID;
 uint32_t *v=calloc(count?count:1,sizeof(*v));if(!v)return SWF480_OOM;
 uint32_t prev=0;
 for(uint32_t i=0;i<count;i++){
  uint32_t pos=rd32(data+c->offset+4+4*(size_t)i);
  if(pos>=size||!in_chunk(c,pos,1)||(i&&pos<=prev)){free(v);return SWF480_INVALID;}
  v[i]=pos;prev=pos;
 }
 *positions=v;*n=count;return SWF480_OK;
}
void swf480_map_free(swf480_map*m){if(!m)return;free(m->pages);free(m->sprites);free(m->frame_page_indices);*m=(swf480_map){0};}
int swf480_frame_page(const swf480_map*m,uint32_t id,uint32_t ordinal,const swf480_tpag**out){
 if(!m||!out||id>=m->sprite_count||!m->sprites||!m->frame_page_indices||!m->pages)return SWF480_INVALID;
 const swf480_sprite*s=&m->sprites[id];
 if(ordinal>=s->frame_count||s->first_frame>m->frame_count||ordinal>=m->frame_count-s->first_frame)return SWF480_INVALID;
 uint32_t idx=m->frame_page_indices[s->first_frame+ordinal];if(idx>=m->page_count)return SWF480_INVALID;
 *out=&m->pages[idx];return SWF480_OK;
}
int swf480_parse_legacy(const uint8_t*data,size_t length,const swf479_directory*form,swf480_map*out){
 if(!data||!form||!out||!length||length>UINT32_MAX)return SWF480_INVALID;
 const swf479_chunk*tpag=NULL,*sprt=NULL;
 if(swf479_find_chunk(form,"TPAG",&tpag)||swf479_find_chunk(form,"SPRT",&sprt))return SWF480_UNSUPPORTED;
 uint32_t *tp=NULL,*sp=NULL,nt=0,ns=0;swf480_map tmp={0};int err=SWF480_INVALID;
 err=table(data,length,tpag,&tp,&nt);if(err)goto done;
 err=table(data,length,sprt,&sp,&ns);if(err)goto done;
 tmp.pages=calloc(nt?nt:1,sizeof(*tmp.pages));tmp.sprites=calloc(ns?ns:1,sizeof(*tmp.sprites));
 if(!tmp.pages||!tmp.sprites){err=SWF480_OOM;goto done;}
 tmp.page_count=nt;tmp.sprite_count=ns;
 for(uint32_t i=0;i<nt;i++){
  uint32_t end=i+1<nt?tp[i+1]:(uint32_t)(tpag->offset+tpag->length);
  if(end<tp[i]||end-tp[i]!=22||!in_chunk(tpag,tp[i],22)){err=SWF480_UNSUPPORTED;goto done;}
  swf480_tpag*p=&tmp.pages[i];const uint8_t*b=data+tp[i];
  p->source_x=rd16(b);p->source_y=rd16(b+2);p->source_w=rd16(b+4);p->source_h=rd16(b+6);
  p->target_x=rd16(b+8);p->target_y=rd16(b+10);p->target_w=rd16(b+12);p->target_h=rd16(b+14);
  p->bbox_w=rd16(b+16);p->bbox_h=rd16(b+18);p->page_id=(int16_t)rd16(b+20);p->file_offset=tp[i];
  if(!p->source_w||!p->source_h||!p->target_w||!p->target_h||!p->bbox_w||!p->bbox_h||p->page_id<0){err=SWF480_INVALID;goto done;}
 }
 const swf479_chunk*strg=NULL;
 if(swf479_find_chunk(form,"STRG",&strg)){err=SWF480_UNSUPPORTED;goto done;}
 for(uint32_t i=0;i<ns;i++){
  uint32_t pos=sp[i],end=i+1<ns?sp[i+1]:(uint32_t)(sprt->offset+sprt->length);
  if(end<pos||end-pos<72||!in_chunk(sprt,pos,end-pos)){err=SWF480_UNSUPPORTED;goto done;}
  const uint8_t*b=data+pos;uint32_t name=rd32(b),width=rd32(b+4),height=rd32(b+8),frames=rd32(b+68);
  if(!name||name>=length||!width||!height||width>16384||height>16384||
     frames>MAX_RECORDS||72ull+4ull*frames!=end-pos||frames>MAX_FRAMES-tmp.frame_count||
     !in_chunk(strg,name,1)){err=SWF480_UNSUPPORTED;goto done;}
  uint32_t remaining=(uint32_t)((uint64_t)strg->offset+strg->length-name),n=0;
  while(n<remaining&&n<127u&&data[name+n]){
   unsigned char ch=data[name+n];if(ch<32u||ch>126u||ch=='"'||ch==92u){err=SWF480_UNSUPPORTED;goto done;}n++;
  }
  if(!n||n>=remaining||n>=127u){err=SWF480_UNSUPPORTED;goto done;}
  tmp.sprites[i]=(swf480_sprite){.file_offset=pos,.name_address=name,.width=width,
    .height=height,.first_frame=tmp.frame_count,.frame_count=frames};
  memcpy(tmp.sprites[i].name,data+name,n);tmp.frame_count+=frames;
 }
 tmp.frame_page_indices=calloc(tmp.frame_count?tmp.frame_count:1,sizeof(uint32_t));
 if(!tmp.frame_page_indices){err=SWF480_OOM;goto done;}
 for(uint32_t i=0;i<ns;i++){
  uint32_t pos=sp[i],frames=tmp.sprites[i].frame_count;
  for(uint32_t j=0;j<frames;j++){
   uint32_t pointer=rd32(data+pos+72+4*(size_t)j),found=UINT32_MAX;
   for(uint32_t k=0;k<nt;k++)if(tp[k]==pointer){found=k;break;}
   if(found==UINT32_MAX){err=SWF480_UNSUPPORTED;goto done;}
   tmp.frame_page_indices[tmp.sprites[i].first_frame+j]=found;
  }
 }
 *out=tmp;tmp=(swf480_map){0};err=SWF480_OK;
done:free(tp);free(sp);swf480_map_free(&tmp);return err;
}
