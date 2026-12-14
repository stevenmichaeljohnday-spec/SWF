/* CP469 opt-in expansion of existing CP444 PNG cache, alpha and source bank.
 * Included AT END of wf_source_compositor.c, not built as a second translation
 * unit. Legacy wf_sc_draw, cache and native rendering remain unchanged. */
static int swf469_round(int64_t val,unsigned num,unsigned den,int32_t *out){
 if(!den || !num || !out || val < -1000000 || val>1000000 ||
    num>4096u||den>4096u)return WF_SC_BAD;
 const int64_t scaled=val*(int64_t)num;
 const int64_t result=scaled>=0?
    (scaled+(int64_t)den/2)/den:-((-scaled+(int64_t)den/2)/den);
 if(result<INT32_MIN||result>INT32_MAX)return WF_SC_BAD;
 *out=(int32_t)result;return WF_SC_OK;
}
static int swf469_prepare(const wf_sa_library *lib,const char *root,
 const wf_sc_scaled_request *request,cache_slot **img,
 wf_sc_raw_request *position,wf_sa_sample *owned_sample,
 uint32_t *draw_w,uint32_t *draw_h){
 if(!lib||!root||!request||!img||!position||!owned_sample||!draw_w||!draw_h||
    request->pose.flip_x>1u||request->ratio_den==0||
    request->ratio_num==0||
    (uint64_t)request->ratio_num*2u<request->ratio_den||
    (uint64_t)request->ratio_num*4u>(uint64_t)request->ratio_den*7u)
     return WF_SC_BAD;
 wf_sa_sample sample={0};
 const int s=wf_sa_sample_at(lib,request->pose.actor,
     request->pose.animation,request->pose.ordinal,&sample);
 if(s==WF_SA_PLACEHOLDER)return WF_SC_PLACEHOLDER;
 if(s!=WF_SA_OK)return WF_SC_UNAVAILABLE;
 cache_slot *image=get_png(root,sample.asset_key);
 if(!image)return WF_SC_UNAVAILABLE;
 if(image->width!=sample.width41||image->height!=sample.height41)
     return WF_SC_PNG_MISMATCH;
 int32_t sx=0,sy=0,w=0,h=0;
 if(swf469_round(sample.scaled_x,request->ratio_num,request->ratio_den,&sx)||
    swf469_round(sample.scaled_y,request->ratio_num,request->ratio_den,&sy)||
    swf469_round(image->width,request->ratio_num,request->ratio_den,&w)||
    swf469_round(image->height,request->ratio_num,request->ratio_den,&h)||
    w<1||h<1||w>4096||h>4096)return WF_SC_BAD;
 const int64_t left=(int64_t)request->pose.screen_x-sx;
 const int64_t top=(int64_t)request->pose.screen_y-sy;
 if(left<INT32_MIN||left>INT32_MAX||top<INT32_MIN||top>INT32_MAX)
     return WF_SC_BAD;
 *owned_sample=sample;
 *position=(wf_sc_raw_request){owned_sample->asset_key,(uint16_t)image->width,
               (uint16_t)image->height,(int32_t)left,(int32_t)top,
               request->pose.flip_x};
 *img=image;*draw_w=(uint32_t)w;*draw_h=(uint32_t)h;
 return WF_SC_OK;
}
int wf_sc_scaled_probe(const wf_sa_library *lib,const char *root,
 const wf_sc_scaled_request *request,unsigned width,unsigned height){
 if(!width||!height||width>4096||height>4096)return WF_SC_BAD;
 cache_slot *img=NULL;wf_sc_raw_request pos={0};
 wf_sa_sample source={0};
 uint32_t draw_w=0,draw_h=0;
 const int rc=swf469_prepare(lib,root,request,&img,&pos,&source,&draw_w,&draw_h);
 if(rc!=WF_SC_OK)return rc;
 const int64_t left=pos.left,top=pos.top;
 const int64_t x0=left>0?left:0,y0=top>0?top:0;
 const int64_t x1=left+(int64_t)draw_w<(int64_t)width?left+(int64_t)draw_w:(int64_t)width;
 const int64_t y1=top+(int64_t)draw_h<(int64_t)height?top+(int64_t)draw_h:(int64_t)height;
 for(int64_t y=y0;y<y1;y++)for(int64_t x=x0;x<x1;x++){
  const unsigned int ry=(unsigned)(y-top),rx=(unsigned)(x-left);
  const unsigned int orig_y=(unsigned)(((uint64_t)ry*img->height)/draw_h);
  unsigned int orig_x=(unsigned)(((uint64_t)rx*img->width)/draw_w);
  if(pos.flip_x)orig_x=img->width-1u-orig_x;
  if(img->rgba[4u*((size_t)orig_y*img->width+orig_x)+3u])return WF_SC_OK;
 }
 return WF_SC_UNAVAILABLE;
}
int wf_sc_scaled_draw(const wf_sa_library *lib,const char *root,
 const wf_sc_scaled_request *request,uint32_t *pixels,
 unsigned width,unsigned height,unsigned stride,wf_sc_draw_result *out){
 if(!pixels||!out||!width||!height||width>4096||height>4096||
    stride<width||stride>4096)return WF_SC_BAD;
 cache_slot *img=NULL;wf_sc_raw_request pos={0};
 wf_sa_sample source={0};
 uint32_t draw_w=0,draw_h=0;
 const int rc=swf469_prepare(lib,root,request,&img,&pos,&source,&draw_w,&draw_h);
 if(rc!=WF_SC_OK)return rc;
 const int64_t left=pos.left,top=pos.top;
 const int64_t x0=left>0?left:0,y0=top>0?top:0;
 const int64_t x1=left+(int64_t)draw_w<(int64_t)width?left+(int64_t)draw_w:(int64_t)width;
 const int64_t y1=top+(int64_t)draw_h<(int64_t)height?top+(int64_t)draw_h:(int64_t)height;
 wf_sc_draw_result result={0};
 memcpy(result.asset_key,pos.asset_key,16);result.asset_key[16]=0;
 result.actor=request->pose.actor;result.animation=request->pose.animation;
 result.ordinal=request->pose.ordinal;
 result.x=pos.left;result.y=pos.top;
 result.width=(uint16_t)draw_w;result.height=(uint16_t)draw_h;
 for(int64_t y=y0;y<y1;y++)for(int64_t x=x0;x<x1;x++){
  const unsigned ry=(unsigned)(y-top),rx=(unsigned)(x-left);
  const unsigned sy=(unsigned)(((uint64_t)ry*img->height)/draw_h);
  unsigned sx=(unsigned)(((uint64_t)rx*img->width)/draw_w);
  if(pos.flip_x)sx=img->width-1u-sx;
  const uint8_t *src=img->rgba+4u*((size_t)sy*img->width+sx);
  if(src[3]){
   uint32_t *dst=pixels+(size_t)y*stride+(size_t)x;
   *dst=alpha_over(*dst,src);
   result.drawn_pixels++;
  }
 }
 if(!result.drawn_pixels)return WF_SC_UNAVAILABLE;
 *out=result;return WF_SC_OK;
}
