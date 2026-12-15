"""CP426 synthetic MAME bit-order regression; never includes donor bytes."""
import numpy as np
from superstars_tiles import decode
def main():
    raw=np.zeros(0x200000,dtype=np.uint8)
    assert decode(raw).shape==(16384,16,16)
    raw[0]=16
    assert decode(raw)[0,0,0]==2
    raw[0]=0;raw[0x100000]=16
    assert decode(raw)[0,0,0]==8
    raw[0x100000]=1
    assert decode(raw)[0,0,0]==4
    print("CP426_MAME_MSB_BITPLANE_ORDER_REGRESSION_PASS")
if __name__=="__main__":main()
