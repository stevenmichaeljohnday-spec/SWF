#include "swfrm_engine_clock.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#define RGBA_BYTES ((size_t)SWFRM_STAGE_W * SWFRM_STAGE_H * 4u)
#define SOURCE_NUMERATOR ((uint64_t)SWFRM_SOURCE_STEPS_PER_SECOND*SWFRM_ENGINE_PIXELS_PER_FRAME)
int swfrm_engine_clock_expected(uint64_t frames,uint64_t *steps,uint32_t *remainder){
 if(!steps||!remainder||frames>UINT64_MAX/SOURCE_NUMERATOR)return SWFRM_CLOCK_BAD;
 const uint64_t n=frames*SOURCE_NUMERATOR;
 *steps=n/SWFRM_ENGINE_PIXEL_CLOCK;
 *remainder=(uint32_t)(n%SWFRM_ENGINE_PIXEL_CLOCK);
 return SWFRM_CLOCK_OK;
}
int swfrm_engine_clock_init(swfrm_engine_clock *out,const swfrm_effect_runtime *runtime){
 if(!out||!runtime||!runtime->coordinator.bank||runtime->coordinator.game_step!=0)
  return SWFRM_CLOCK_BAD;
 swfrm_engine_clock clean={0};*out=clean;return SWFRM_CLOCK_OK;
}
int swfrm_engine_clock_step(swfrm_engine_clock *clock,swfrm_effect_runtime *runtime,
 const uint8_t *background,size_t background_bytes,
 uint8_t *destination,size_t destination_bytes,
 swfrm_stage_diagnostics *diagnostics,size_t diagnostics_capacity,
 swfrm_engine_tick *out){
 if(!clock||!runtime||!runtime->coordinator.bank||!destination||
  destination_bytes!=RGBA_BYTES||!diagnostics||!out||
  diagnostics_capacity<runtime->coordinator.actor_count||
  runtime->coordinator.actor_count==0||
  runtime->coordinator.actor_count>SWFRM_COORD_MAX_ACTORS||
  clock->fraction>=SWFRM_ENGINE_PIXEL_CLOCK||
  runtime->coordinator.game_step!=clock->source_steps||
  clock->native_frames==UINT64_MAX)return SWFRM_CLOCK_BAD;
 /* Reject tampered or out-of-sync rational clocks rather than accidentally
  * duplicating effects or losing contact when resuming from a save state. */
 uint64_t expected=0;uint32_t remainder=0;
 if(swfrm_engine_clock_expected(clock->native_frames,&expected,&remainder)||
  expected!=clock->source_steps||remainder!=clock->fraction)
  return SWFRM_CLOCK_UNVERIFIED;
 const uint64_t total=(uint64_t)clock->fraction+SOURCE_NUMERATOR;
 const uint32_t count=(uint32_t)(total/SWFRM_ENGINE_PIXEL_CLOCK);
 if(!count||count>SWFRM_ENGINE_MAX_SOURCE_STEPS||
    (uint64_t)runtime->coordinator.game_step+count>UINT32_MAX)
  return SWFRM_CLOCK_BAD;
 swfrm_effect_runtime next=*runtime;
 swfrm_engine_clock next_clock=*clock;
 swfrm_engine_tick tick={.native_frame=clock->native_frames,
  .source_steps_advanced=(uint8_t)count,
  .first_source_step=runtime->coordinator.game_step};
 swfrm_stage_diagnostics final_diag[SWFRM_COORD_MAX_ACTORS]={{0}};
 uint8_t *scratch=(uint8_t *)malloc(RGBA_BYTES);
 if(!scratch)return SWFRM_CLOCK_RENDER_FAILED;
 for(uint32_t i=0;i<count;i++){
  swfrm_effect_sample src={0};
  int rc=swfrm_effect_step(&next,background,background_bytes,scratch,
   RGBA_BYTES,final_diag,SWFRM_COORD_MAX_ACTORS,&src);
  if(rc){free(scratch);return rc==SWFRM_EFFECT_RENDER_FAILED?
    SWFRM_CLOCK_RENDER_FAILED:SWFRM_CLOCK_UNVERIFIED;}
  if(src.stage.event_count>SWFRM_COORD_MAX_EVENTS||
     tick.event_count+src.stage.event_count>SWFRM_ENGINE_MAX_EVENTS){
    free(scratch);return SWFRM_CLOCK_UNVERIFIED;
  }
  for(size_t e=0;e<src.stage.event_count;e++)
   tick.events[tick.event_count++]=src.stage.events[e];
  tick.last_source_sample=src;
 }
 next_clock.native_frames++;
 next_clock.source_steps+=count;
 next_clock.fraction=(uint32_t)(total%SWFRM_ENGINE_PIXEL_CLOCK);
 tick.final_source_step=next.coordinator.game_step-1u;
 /* Assert no rounding drift after the new native engine tick. */
 if(swfrm_engine_clock_expected(next_clock.native_frames,&expected,&remainder)||
    expected!=next_clock.source_steps||remainder!=next_clock.fraction){
   free(scratch);return SWFRM_CLOCK_UNVERIFIED;
 }
 memcpy(destination,scratch,RGBA_BYTES);
 memcpy(diagnostics,final_diag,next.coordinator.actor_count*sizeof(final_diag[0]));
 *runtime=next;*clock=next_clock;*out=tick;
 free(scratch);
 return SWFRM_CLOCK_OK;
}
