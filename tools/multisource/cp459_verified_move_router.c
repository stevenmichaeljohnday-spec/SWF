#include "cp459_verified_move_router.h"

int swf459_route_add(swf459_registry *r,const swf459_route *candidate){
 if(!r||!candidate||r->count>SWF459_MAX_ROUTES||
    !candidate->performer_id||!candidate->config_id||
    candidate->native_package_id<SWF459_INDEPENDENT_PACKAGE_MIN||
    !candidate->source_library_id)return SWF459_INVALID;
 int valid=swf_move_event_validate(&candidate->move,1);
 if(valid==-1)return SWF459_INVALID;
 if(!candidate->source_provenance_reviewed||!candidate->geometry_reviewed||valid)
    return SWF459_UNVERIFIED;
 if(r->count==SWF459_MAX_ROUTES)return SWF459_INVALID;
 for(size_t i=0;i<r->count;i++){
  const swf459_route *old=&r->routes[i];
  if(old->config_id==candidate->config_id &&
     (old->performer_id!=candidate->performer_id||
      old->native_package_id!=candidate->native_package_id||
      old->source_library_id!=candidate->source_library_id||
      old->move.source_actor_id!=candidate->move.source_actor_id))
      return SWF459_DUPLICATE;
  if(old->performer_id==candidate->performer_id&&
     old->config_id==candidate->config_id&&
     old->move.native_event_id==candidate->move.native_event_id)
      return SWF459_DUPLICATE;
  /* Same source-library actor cannot impersonate a different performer.
   * Different gimmicks of the same performer may share that actor. */
  if(old->source_library_id==candidate->source_library_id&&
     old->move.source_actor_id==candidate->move.source_actor_id&&
     old->performer_id!=candidate->performer_id)return SWF459_DUPLICATE;
 }
 r->routes[r->count++]=*candidate;
 return SWF459_OK;
}

int swf459_start(const swf459_registry *r,uint64_t performer,
 uint32_t config,uint32_t package,uint32_t event,swf459_playback *out){
 if(!r||!out||!performer||!config||!event||
    package<SWF459_INDEPENDENT_PACKAGE_MIN||r->count>SWF459_MAX_ROUTES)
    return SWF459_INVALID;
 for(size_t i=0;i<r->count;i++){
  const swf459_route *entry=&r->routes[i];
  if(entry->performer_id!=performer||entry->config_id!=config||
     entry->native_package_id!=package||entry->move.native_event_id!=event)continue;
  if(!entry->source_provenance_reviewed||!entry->geometry_reviewed||
     swf_move_event_validate(&entry->move,1))return SWF459_UNVERIFIED;
  swf459_playback tmp={0};
  tmp.active_move=entry->move;
  tmp.performer_id=performer;
  tmp.config_id=config;
  tmp.native_event_id=event;
  tmp.active=1;
  *out=tmp;
  return SWF459_OK;
 }
 return SWF459_UNMAPPED;
}

int swf459_tick(swf459_playback *p,swf_move_sample *out){
 if(!p||!out)return SWF459_INVALID;
 if(!p->active||p->next_frame>=p->active_move.active_frame_count)
    return SWF459_FINISHED;
 swf_move_sample next;
 if(swf_move_event_sample(&p->active_move,p->next_frame,&next,1))
    return SWF459_UNVERIFIED;
 if(next.contact_now){
  if(p->contact_emitted)return SWF459_UNVERIFIED;
  p->contact_emitted=1;
 }
 ++p->next_frame;
 if(p->next_frame==p->active_move.active_frame_count)p->active=0;
 *out=next;
 return SWF459_OK;
}
