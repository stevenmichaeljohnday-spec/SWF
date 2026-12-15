#ifndef SWFRM_CODE_EVIDENCE_H
#define SWFRM_CODE_EVIDENCE_H
#include "swfrm_pair.h"
#include <stddef.h>
#include <stdint.h>
/* Source bytecode provenance, not GML decompilation or runtime semantics. */
typedef struct {
 uint32_t source_code_offset;
 uint32_t code_bytes;
 unsigned char expected_sha256[32];
} swfrm_code_reference;
typedef struct {
 uint8_t original_bytecode_integrity_verified;
 uint8_t original_pair_source_order_verified;
 uint8_t timing_verified; /* remains zero */
 uint8_t original_contact_verified; /* remains zero */
 uint8_t gameplay_authorized; /* remains zero */
 uint32_t pair_source_frames;
 uint32_t source_script_offset;
} swfrm_source_code_evidence;
int swfrm_code_reference_verify_file(const char *original_code_bytes,
 const swfrm_code_reference *);
int swfrm_pair_validate_source_code(const swfrm_bank *,
 const swfrm_pair *,const char *original_code_bytes,
 const swfrm_code_reference *,swfrm_source_code_evidence *);
#endif
