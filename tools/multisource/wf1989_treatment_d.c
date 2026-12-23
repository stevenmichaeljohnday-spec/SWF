#include "wf1989_treatment_d.h"
#include "wf1989_treatment_d_data.h"
#include <stdlib.h>
#include <string.h>
uint64_t wf1989_hash_rgba(const uint8_t *p,size_t n){
 uint64_t h=UINT64_C(14695981039346656037);
 if(!p)return 0;
 for(size_t i=0;i<n;i++){h^=p[i];h*=UINT64_C(1099511628211);}
 return h;
}
static uint32_t unpack(const uint8_t *p){
 return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];
}
static void pack(uint8_t *p,uint32_t c){p[0]=(uint8_t)(c>>24);p[1]=(uint8_t)(c>>16);
 p[2]=(uint8_t)(c>>8);p[3]=(uint8_t)c;}
const wf1989_recipe *wf1989_treatment_d_recipe(const char *name){
 if(!name)return NULL;
 for(size_t i=0;i<2;i++)if(!strcmp(WF1989_TREATMENT_D_RECIPES[i].actor,name))
   return &WF1989_TREATMENT_D_RECIPES[i];
 return NULL;
}
int wf1989_convert(const wf1989_recipe *r,const uint8_t *src,uint32_t w,uint32_t h,
 wf1989_mode mode,uint8_t *dst,size_t capacity,wf1989_conversion_audit *audit){
 if(!r||!src||!dst||!w||!h||w>4096||h>4096||
    (mode!=WF1989_PALETTE_ONLY&&mode!=WF1989_REFERENCE_EXACT))return WF1989_BAD_INPUT;
 size_t pixels=(size_t)w*h,n=pixels*4u;
 if(capacity<n||n>128u*1024u*1024u||!r->palette||!r->palette_count)return WF1989_BAD_INPUT;
 if(mode==WF1989_REFERENCE_EXACT &&
    (w!=r->width||h!=r->height||wf1989_hash_rgba(src,n)!=r->known_input_hash))
   return WF1989_BAD_REFERENCE;
 uint8_t *tmp=malloc(n);
 if(!tmp)return WF1989_BAD_INPUT;
 wf1989_conversion_audit result={0,0,0,1};
 int rc=WF1989_OK;
 for(size_t i=0;i<pixels;i++){
   uint32_t from=unpack(src+i*4u);int found=0;
   if(!(from&255u)){pack(tmp+i*4u,0);continue;}
   if((from&255u)!=255u){rc=WF1989_BAD_INPUT;break;}
   for(size_t j=0;j<r->palette_count;j++)if(r->palette[j].from==from){
      if((r->palette[j].to&255u)!=255u){rc=WF1989_BAD_INPUT;break;}
      pack(tmp+i*4u,r->palette[j].to);found=1;break;
   }
   if(rc!=WF1989_OK)break;
   if(!found){rc=WF1989_UNKNOWN_COLOR;break;}
   result.palette_pixels++;
 }
 if(rc==WF1989_OK && mode==WF1989_REFERENCE_EXACT){
   for(size_t j=0;j<r->base_count;j++){
     if(r->base[j].index>=pixels){rc=WF1989_BAD_REFERENCE;break;}
     pack(tmp+(size_t)r->base[j].index*4u,r->base[j].color);
     result.source_pose_exceptions++;
   }
   if(rc==WF1989_OK)for(size_t j=0;j<r->refine_count;j++){
     if(r->refine[j].index>=pixels){rc=WF1989_BAD_REFERENCE;break;}
     pack(tmp+(size_t)r->refine[j].index*4u,r->refine[j].color);
     result.refined_pixels++;
   }
   if(rc==WF1989_OK && wf1989_hash_rgba(tmp,n)!=r->approved_output_hash)
     rc=WF1989_BAD_REFERENCE;
 }
 if(rc==WF1989_OK){memcpy(dst,tmp,n);if(audit)*audit=result;}
 free(tmp);return rc;
}
