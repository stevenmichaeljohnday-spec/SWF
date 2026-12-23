#ifndef SWFRM_ENGINE_CLOCK_H
#define SWFRM_ENGINE_CLOCK_H
#include "swfrm_effect_dispatch.h"
#include <stddef.h>
#include <stdint.h>
/* Original WrestleFest: 7 MHz pixel clock / (448 * 272) pixels per frame.
 * Original RetroMania: 60 GameMaker steps per second. Integer arithmetic
 * preserves exact rational time without cumulative rounding. */
#define SWFRM_ENGINE_PIXEL_CLOCK 7000000u
#define SWFRM_ENGINE_PIXELS_PER_FRAME (448u * 272u)
#define SWFRM_SOURCE_STEPS_PER_SECOND 60u
#define SWFRM_ENGINE_MAX_SOURCE_STEPS 2u
#define SWFRM_ENGINE_MAX_EVENTS (SWFRM_ENGINE_MAX_SOURCE_STEPS*SWFRM_COORD_MAX_EVENTS)
typedef struct {
 uint64_t native_frames, source_steps;
 uint32_t fraction; /* remainder in units of 1/7,000,000 source steps */
} swfrm_engine_clock;
typedef struct {
 uint64_t native_frame;
 uint8_t source_steps_advanced;
 uint32_t first_source_step, final_source_step;
 size_t event_count;
 swfrm_coord_event events[SWFRM_ENGINE_MAX_EVENTS];
 swfrm_effect_sample last_source_sample;
} swfrm_engine_tick;
enum {SWFRM_CLOCK_OK=0,SWFRM_CLOCK_BAD=-1,
 SWFRM_CLOCK_UNVERIFIED=-2,SWFRM_CLOCK_RENDER_FAILED=-3};
/* Resumes a match at native time zero; state must also have source step zero. */
int swfrm_engine_clock_init(swfrm_engine_clock *out,const swfrm_effect_runtime *runtime);
/* Transactional bridge: advance one original WrestleFest engine frame and
 * 1 or 2 source steps. Every skipped-over source event is retained in order.
 * None of match state, clock, rendered RGBA, diagnostics, or event outputs
 * changes if any source step fails. This DOES NOT write eng_state gameplay. */
int swfrm_engine_clock_step(swfrm_engine_clock *clock,swfrm_effect_runtime *runtime,
 const uint8_t *background,size_t background_bytes,
 uint8_t *destination,size_t destination_bytes,
 swfrm_stage_diagnostics *diagnostics,size_t diagnostics_capacity,
 swfrm_engine_tick *out);
/* Deterministic independent mathematical floor reference, useful for audits.
 * UINT64 overflow or out-of-range fractional state rejects inputs. */
int swfrm_engine_clock_expected(uint64_t native_frames,uint64_t *source_steps,
 uint32_t *remainder);
#endif
