#ifndef SWF_CP472_NATIVE_TRACE_H
#define SWF_CP472_NATIVE_TRACE_H
#include <stdio.h>
#include "engine.h"
/* Native engine observability only; no writes to engine state.
 * Native actor hotspot and landed flag are NOT approved sprite foot pixels. */
int swf472_native_trace_header(FILE *out);
int swf472_native_trace_frame(FILE *out,const eng_state *st);
/* Opt-in isolated native match telemetry. No gameplay writes. */
int swf472_optional_native_trace(const eng_state *st);
#endif
