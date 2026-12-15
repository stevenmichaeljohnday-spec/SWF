#ifndef SWF_WF89_MULTIBANK_POLICY_H
#define SWF_WF89_MULTIBANK_POLICY_H
/* Pure adapter for authored 1989 source sprite records: the upper nibble is
   the original per-tile palette selector, 0 = primary, 1 = secondary.
   Invalid bank tags are refused rather than silently remapped. */
int wf89_source_bank_index(unsigned char record_pal);
#endif
