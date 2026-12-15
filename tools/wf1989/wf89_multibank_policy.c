#include "wf89_multibank_policy.h"
int wf89_source_bank_index(unsigned char record_pal)
{
    unsigned source_bank = (unsigned)record_pal >> 4;
    return source_bank <= 1u ? (int)source_bank : -1;
}
