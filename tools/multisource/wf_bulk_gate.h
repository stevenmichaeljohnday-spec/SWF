#ifndef SWF_WF_BULK_GATE_H
#define SWF_WF_BULK_GATE_H
#include <stddef.h>
#include <stdint.h>

/* Bulk factory source IDs follow wf_source_unity.h; independent from move IDs. */
enum { WF_BULK_SUPERSTARS=2, WF_BULK_2012=4, WF_BULK_RETROMANIA=5 };
enum {
 WF_BULK_NAME=1u, WF_BULK_ART=2u, WF_BULK_NATIVE_PACK=4u,
 WF_BULK_MOVE_MAPPED=8u, WF_BULK_NATIVE_TEST=16u,
 WF_BULK_NATIVE_VISUAL=32u, WF_BULK_TIMING=64u, WF_BULK_COMPLETE_SET=128u
};
typedef struct {
 uint64_t actor_key, asset_key;
 uint32_t native_move;
 uint16_t source, family, evidence, scale, width, height;
} wf_bulk_asset;
/* Caller owns array; no mutation, fixed roster cap or silent source substitution. */
int wf_bulk_validate(const wf_bulk_asset *records,size_t count);
int wf_bulk_native_ready(const wf_bulk_asset *record);
size_t wf_bulk_count(const wf_bulk_asset *records,size_t count,
                     unsigned source,unsigned family);
#endif
