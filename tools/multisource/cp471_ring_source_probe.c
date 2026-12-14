#include "cp471_ring_source_probe.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static int checked_profile(const swf468_profile *p) {
 if(!p||!memchr(p->canonical_key,0,sizeof p->canonical_key)||
    p->native_combat_authorized||p->source_timing_certified||
    p->source_scale_percent!=41u)return 0;
 swf468_request req={0};
 memcpy(req.canonical_key,p->canonical_key,sizeof req.canonical_key);
 req.billed_inches=p->billed_inches;
 req.base_standing_width_41=p->standing_width_41;
 req.base_standing_height_41=p->standing_height_41;
 req.source_sha256_verified=req.reference_pose_measured=1;
 swf468_profile actual={0};
 return swf468_calibrate(&req,&actual)==SWF468_OK &&
   actual.target_standing_height==p->target_standing_height &&
   actual.stature_status==p->stature_status &&
   actual.geometry_reviewed==p->geometry_reviewed &&
   actual.approved_reference_width==p->approved_reference_width;
}

int swf471_preview_source_on_native_ring(const swf471_preview_request *r,
 const uint32_t *source,size_t source_capacity,uint32_t *frame,
 size_t frame_capacity,swf471_preview_result *out){
 if(!r||!source||!frame||!out||!r->src_width||!r->src_height||
    r->src_width>1024u||r->src_height>1024u||
    r->view_width<1u||r->view_height<1u||
    r->view_width>512u||r->view_height>384u||
    (size_t)r->src_width*r->src_height>source_capacity||
    (size_t)r->view_width*r->view_height>frame_capacity||
    r->source_foot.x<0||r->source_foot.y<0||
    (uint32_t)r->source_foot.x>=r->src_width||
    (uint32_t)r->source_foot.y>=r->src_height||
    !checked_profile(&r->profile))return SWF471_BAD;
 if(!r->real_native_frame||!r->live_match_scene||!r->reviewed_source_hash)
   return SWF471_NOT_READY;
 const swf468_rect src={0,0,r->src_width,r->src_height};
 swf468_rect bounds={0};
 if(swf468_map_rect(&r->profile,&src,r->source_foot,
         r->native_screen_foot,&bounds)!=SWF468_OK)return SWF471_BAD;
 if(bounds.width>SIZE_MAX/bounds.height ||
    (size_t)r->view_width*r->view_height>SIZE_MAX/sizeof *frame)
   return SWF471_BAD;
 size_t n=(size_t)bounds.width*bounds.height;
 uint32_t *scaled=malloc(n*sizeof *scaled);
 uint32_t *scratch=malloc((size_t)r->view_width*r->view_height*sizeof *scratch);
 if(!scaled||!scratch){free(scaled);free(scratch);return SWF471_NO_MEMORY;}
 uint32_t w=0,h=0;
 if(swf468_resize_argb_preview(&r->profile,source,r->src_width,
    r->src_height,scaled,n,&w,&h)!=SWF468_OK||w!=bounds.width||h!=bounds.height){
    free(scaled);free(scratch);return SWF471_BAD;
 }
 memcpy(scratch,frame,(size_t)r->view_width*r->view_height*sizeof *scratch);
 uint32_t opaque=0,count=0;
 for(uint32_t y=0;y<h;y++)for(uint32_t x=0;x<w;x++){
    const uint32_t s=scaled[(size_t)y*w+x];
    unsigned a=s>>24;
    if(a==0)continue;
    opaque++;
    int64_t dx=(int64_t)bounds.left+x,dy=(int64_t)bounds.top+y;
    if(dx<0||dy<0||dx>=r->view_width||dy>=r->view_height)continue;
    uint32_t *dst=&scratch[(size_t)dy*r->view_width+(size_t)dx];
    if(a==255u)*dst=0xff000000u|(s&0xffffffu);
    else{
      const uint32_t back=*dst;uint32_t composite=0xff000000u;
      for(unsigned shift=0;shift<=16u;shift+=8u){
       unsigned v=((((s>>shift)&255u)*a)+(((back>>shift)&255u)*(255u-a))+127u)/255u;
       composite|=v<<shift;
      }
      *dst=composite;
    }
    count++;
 }
 if(!opaque||!count){free(scaled);free(scratch);return SWF471_NO_VISIBLE_ART;}
 swf471_preview_result next={0};
 next.projected_bounds=bounds;
 next.opaque_source_pixels=opaque;next.composited_pixels=count;
 next.native_frame_used=1;
 next.source_geometry_provisional=(uint8_t)(r->profile.stature_status==SWF468_PROVISIONAL_STATURE);
 memcpy(frame,scratch,(size_t)r->view_width*r->view_height*sizeof *scratch);
 *out=next;
 free(scaled);free(scratch);return SWF471_OK;
}
