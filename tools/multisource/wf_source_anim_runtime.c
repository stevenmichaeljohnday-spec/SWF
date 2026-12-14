#include "wf_source_anim_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

#define ANIM_BYTES 144u
#define SPRITE_BYTES 32u
#define HEADER_BYTES 24u
#define MAX_FILE_BYTES (32u*1024u*1024u)
static uint16_t u16(const unsigned char *p) {return (uint16_t)(p[0]|((unsigned)p[1]<<8));}
static uint32_t u32(const unsigned char *p) {
 return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);
}
static int16_t i16(const unsigned char *p) {return (int16_t)u16(p);}
static float f32(const unsigned char *p) {
 uint32_t bits=u32(p); float value; memcpy(&value,&bits,sizeof value);return value;
}
static int source_token(int32_t x,uint32_t clip_count) {
 return x==-1 || (x>=0 && (uint32_t)x<clip_count) || x==1000 || x==1001 || x==1002;
}
static int valid_float(float f){return isfinite(f);}
static int32_t scale41_float(float x) {
 const double v=(double)x*0.41;
 return (int32_t)(v >= 0.0 ? floor(v+0.5) : ceil(v-0.5));
}
void wf_sa_destroy(wf_sa_library *l) {
 if(!l)return;
 free(l->clip);free(l->actor);free(l->sprite);memset(l,0,sizeof(*l));
}
int wf_sa_load(const char *path,wf_sa_library *out) {
 if(!path||!out)return WF_SA_BAD;
 FILE *f=fopen(path,"rb");if(!f)return WF_SA_BAD;
 if(fseek(f,0,SEEK_END)!=0){fclose(f);return WF_SA_BAD;}
 long length=ftell(f);
 if(length<(long)HEADER_BYTES || length>(long)MAX_FILE_BYTES ||
    fseek(f,0,SEEK_SET)!=0){fclose(f);return WF_SA_BAD;}
 unsigned char *data=malloc((size_t)length);if(!data){fclose(f);return WF_SA_BAD;}
 int result=WF_SA_BAD;
 wf_sa_library local={0};
 if(fread(data,1,(size_t)length,f)!=(size_t)length)goto finish;
 if(memcmp(data,"SWF43ANI",8)!=0 || u32(data+8)!=2)goto finish;
 const uint32_t nactor=u32(data+12),nanim=u32(data+16),nsprite=u32(data+20);
 if(!nactor || nactor>WF_SA_MAX_ACTORS || !nanim || nanim>WF_SA_MAX_CLIPS ||
    !nsprite || nsprite>WF_SA_MAX_SPRITES)goto finish;
 const uint64_t expected=HEADER_BYTES+(uint64_t)nanim*ANIM_BYTES+
        (uint64_t)nactor*(64u+(uint64_t)nsprite*SPRITE_BYTES);
 if(expected!=(uint64_t)length)goto finish;
 local.actors=nactor;local.clips=nanim;local.sprites_per_actor=nsprite;
 local.clip=calloc(nanim,sizeof *local.clip);
 local.actor=calloc(nactor,sizeof *local.actor);
 local.sprite=calloc((size_t)nactor*nsprite,sizeof *local.sprite);
 if(!local.clip||!local.actor||!local.sprite)goto finish;
 size_t pos=HEADER_BYTES;
 for(uint32_t i=0;i<nanim;++i) {
  const unsigned char *p=data+pos;
  wf_sa_clip *a=&local.clip[i];
  a->id=u32(p);memcpy(a->name,p+4,64);a->frame_count=u32(p+68);
  if(a->id!=i||!memchr(a->name,0,64)||!a->name[0]||
     !a->frame_count||a->frame_count>24)goto finish;
  for(unsigned j=0;j<24;++j)a->sprite_ids[j]=i16(p+72+2*j);
  a->source_opponent_id=(int32_t)u32(p+120);
  a->source_x_offset=f32(p+124);
  a->facing=f32(p+128);a->opposing_facing=f32(p+132);a->hurt_timing=f32(p+136);
  a->bottom_layer=u16(p+140);a->upper_layer=u16(p+142);
  if(!source_token(a->source_opponent_id,nanim) ||
     !valid_float(a->source_x_offset)||!valid_float(a->facing)||
     !valid_float(a->opposing_facing)||!valid_float(a->hurt_timing))goto finish;
  for(uint32_t j=0;j<a->frame_count;++j)
   if(a->sprite_ids[j]<0 || (uint32_t)a->sprite_ids[j]>=nsprite)goto finish;
  pos+=ANIM_BYTES;
 }
 for(uint32_t a=0;a<nactor;++a) {
  memcpy(local.actor[a].name,data+pos,64);pos+=64;
  if(!local.actor[a].name[0] || !memchr(local.actor[a].name,0,64))goto finish;
  for(uint32_t k=0;k<a;++k)
   if(!strcmp(local.actor[k].name,local.actor[a].name))goto finish;
  for(uint32_t b=0;b<nsprite;++b) {
   const unsigned char *p=data+pos;
   wf_sa_sprite *s=&local.sprite[(size_t)a*nsprite+b];
   memcpy(s->key,p,16);s->key[16]=0;
   s->source_x=f32(p+16);s->source_y=f32(p+20);
   s->width41=u16(p+24);s->height41=u16(p+26);
   s->flags=u32(p+28);
   if((s->flags & ~1u)||!s->width41||!s->height41||!valid_float(s->source_x)||
      !valid_float(s->source_y)||
      fabs((double)s->source_x)>100000.0||fabs((double)s->source_y)>100000.0)goto finish;
   for(unsigned j=0;j<16;++j)
    if(!((s->key[j]>='a'&&s->key[j]<='f')||
        (s->key[j]>='0'&&s->key[j]<='9')))goto finish;
   pos+=SPRITE_BYTES;
  }
 }
 *out=local;memset(&local,0,sizeof local);result=WF_SA_OK;
finish:
 wf_sa_destroy(&local);free(data);fclose(f);return result;
}
int wf_sa_actor_index(const wf_sa_library *l,const char *name) {
 if(!l||!name||!l->actor)return WF_SA_BAD;
 for(uint32_t i=0;i<l->actors;++i)
  if(!strcmp(l->actor[i].name,name))return (int)i;
 return WF_SA_MISSING;
}
int wf_sa_sample_at(const wf_sa_library *l,uint32_t actor,uint32_t animation,
                    uint32_t ordinal,wf_sa_sample *out) {
 if(!l||!out||!l->clip||!l->sprite||!l->actor)return WF_SA_BAD;
 if(actor>=l->actors||animation>=l->clips)return WF_SA_MISSING;
 const wf_sa_clip *c=&l->clip[animation];
 if(ordinal>=c->frame_count)return WF_SA_MISSING;
 const unsigned source=(unsigned)c->sprite_ids[ordinal];
 const wf_sa_sprite *s=&l->sprite[(size_t)actor*l->sprites_per_actor+source];
 wf_sa_sample x={0};
 x.actor_index=actor;x.original_animation_id=animation;
 x.sample_ordinal=ordinal;x.source_sprite_id=source;
 memcpy(x.actor_name,l->actor[actor].name,64);
 memcpy(x.asset_key,s->key,17);
 x.original_x=s->source_x;x.original_y=s->source_y;
 x.scaled_x=scale41_float(s->source_x);
 x.scaled_y=scale41_float(s->source_y);
 x.width41=s->width41;x.height41=s->height41;x.source_flags=s->flags;
 x.source_animation_x_offset=c->source_x_offset;
 x.facing=c->facing;x.opposing_facing=c->opposing_facing;
 x.hurt_timing=c->hurt_timing;
 x.bottom_layer=c->bottom_layer;x.upper_layer=c->upper_layer;
 *out=x;return s->flags&1u ? WF_SA_PLACEHOLDER : WF_SA_OK;
}
int wf_sa_pair_at(const wf_sa_library *l,uint32_t attacker,uint32_t animation,
                  uint32_t victim,uint32_t ordinal,wf_sa_sample *atk,wf_sa_sample *vic) {
 if(!l||!atk||!vic || attacker==victim)return WF_SA_BAD;
 if(animation>=l->clips)return WF_SA_MISSING;
 int32_t partner=l->clip[animation].source_opponent_id;
 if(partner>=0 && (uint32_t)partner>=l->clips)return WF_SA_EXTERNAL_OPPONENT;
 if(partner<0)return WF_SA_MISSING;
 wf_sa_sample a,b;
 int ra=wf_sa_sample_at(l,attacker,animation,ordinal,&a);
 int rb=wf_sa_sample_at(l,victim,(uint32_t)partner,ordinal,&b);
 if(ra==WF_SA_PLACEHOLDER||rb==WF_SA_PLACEHOLDER)return WF_SA_PLACEHOLDER;
 if(ra!=WF_SA_OK||rb!=WF_SA_OK)return WF_SA_MISSING;
 *atk=a;*vic=b;return WF_SA_OK;
}
int wf_sa_native_move_id(const wf_sa_library *l,uint32_t anim_id,uint32_t *out) {
 if(!l||!out||anim_id>=l->clips)return WF_SA_BAD;
 *out=0;return WF_SA_NO_NATIVE_MAPPING;
}
uint64_t wf_sa_source_binding_count(const wf_sa_library *l) {
 if(!l||!l->clip||!l->actor||!l->sprite)return 0;
 uint64_t result=0;
 for(uint32_t i=0;i<l->clips;++i)result+=l->clip[i].frame_count;
 return result*l->actors;
}

uint64_t wf_sa_drawable_binding_count(const wf_sa_library *l) {
 if(!l||!l->clip||!l->sprite)return 0;
 uint64_t n=0;
 for(uint32_t a=0;a<l->actors;++a)for(uint32_t c=0;c<l->clips;++c)
  for(uint32_t f=0;f<l->clip[c].frame_count;++f)
   if(!(l->sprite[(size_t)a*l->sprites_per_actor+
       (unsigned)l->clip[c].sprite_ids[f]].flags&1u))n++;
 return n;
}
uint64_t wf_sa_drawable_actor_clip_count(const wf_sa_library *l) {
 if(!l||!l->clip||!l->sprite)return 0;
 uint64_t n=0;
 for(uint32_t a=0;a<l->actors;++a)for(uint32_t c=0;c<l->clips;++c) {
  uint32_t f=0;
  for(;f<l->clip[c].frame_count;++f)
   if(l->sprite[(size_t)a*l->sprites_per_actor+
        (unsigned)l->clip[c].sprite_ids[f]].flags&1u)break;
  if(f==l->clip[c].frame_count)n++;
 }
 return n;
}
