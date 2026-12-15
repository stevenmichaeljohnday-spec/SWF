/* Synthetic CP413 high-slot allocator regression; no donor art or ROM data. */
#include <assert.h>
#include <stdio.h>
#define ENG_WS_MAX 12
#define ENG_WS_EXT_MAX 76
static int banks[ENG_WS_EXT_MAX - ENG_WS_MAX];
static int contains_bank(int bank) {
    for (int k = 0; k < ENG_WS_EXT_MAX - ENG_WS_MAX; k++)
        if (banks[k] == bank) return 1;
    return 0;
}
static int claim(int slot, unsigned taken) {
    int idx=slot-ENG_WS_MAX;
    assert(idx>=0&&idx<ENG_WS_EXT_MAX-ENG_WS_MAX);
    if(banks[idx]>=0)return banks[idx];
    for(int b=11;b>=0;b--)if(!(taken&(1u<<b))&&!contains_bank(b)) {
        banks[idx]=b;return b;
    }
    return -1;
}
int main(void) {
    for(int k=0;k<ENG_WS_EXT_MAX-ENG_WS_MAX;k++)banks[k]=-1;
    /* 44 and 71 correspond to indexes 32 and 59, previously ignored by k<32. */
    int a=claim(44,1u<<0),b=claim(71,1u<<0);
    assert(a>=0&&b>=0&&a!=b);
    assert(claim(44,1u<<0)==a&&claim(71,1u<<0)==b);
    /* Low spare slots 33..38 do not overwrite high slot leases. */
    for(int id=33;id<=38;id++){
        int v=claim(id,1u<<0);assert(v>=0&&v!=a&&v!=b);
    }
    printf("PASS high-slot palette banks: %d != %d; six lower slots isolated\n",a,b);
    return 0;
}
