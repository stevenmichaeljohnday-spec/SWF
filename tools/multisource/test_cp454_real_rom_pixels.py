"""Private test: authentic Basic Fun ROM bytes + independent Python pixel reference.
Synthetic RAM only. Verify every nontransparent native output against a Python
implementation of the public MAME 16x16/4bpp split-plane layout.
"""
import ctypes,hashlib,sys,zipfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from wf1989_sprite_trace import Frame
CHIPS=('c951.114','24j4-0.115','24j5-0.116','c950.117','24j2-0.118','24j3-0.119')
X=(3,2,1,0,131,130,129,128,259,258,257,256,387,386,385,384)
def get_pixel(rom,tile,x,y):
    val=0;start=tile*512;half=0x100000*8
    for plane,offset in enumerate((half,half+4,0,4)):
        bit=start+offset+X[x]+8*y
        val|=((rom[bit//8]>>(7-bit%8))&1)<<plane
    return val

def main(archive,lib_path):
    with zipfile.ZipFile(archive) as z:rom=b''.join(z.read(x) for x in CHIPS)
    assert len(rom)==0x200000
    lib=ctypes.CDLL(lib_path)
    lib.wf1989_assemble_sprite_ram.argtypes=[ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.c_int,ctypes.POINTER(Frame)]
    lib.wf1989_render_sprite_indices.argtypes=[ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.POINTER(Frame),ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint16),ctypes.c_size_t]
    ram=bytearray(1024)
    for i,tile in enumerate((0,2,4,6,8,10,12,14,480,482,484,486,488,490,492,494,960,962,964,966,968,970,972,974)):
        x=12+(i%8)*37;y=63+(i//8)*57
        rx=(256-(x+16))&511;ry=(256-(y+16))&511
        w1=(i%16)*16+3+(8 if rx>=256 else 0)+(4 if ry>=256 else 0)
        for j,v in enumerate((ry&255,w1,tile>>8,tile&255,rx&255)):
            ram[10*i+2*j:10*i+2*j+2]=v.to_bytes(2,'big')
    src=(ctypes.c_uint8*1024).from_buffer_copy(ram);frame=Frame()
    assert lib.wf1989_assemble_sprite_ram(src,1024,0,ctypes.byref(frame))==0
    reference=[65535]*(320*240)
    for p in frame.parts[:frame.count]:
        for y in range(16):
            for x in range(16):
                dx=p.x+x;dy=p.y+y
                if not 0<=dx<320 or not 0<=dy<240:continue
                value=get_pixel(rom,p.tile,15-x if p.flipx else x,15-y if p.flipy else y)
                if value:reference[dy*320+dx]=128+16*p.palette_bank+value
    actual=(ctypes.c_uint16*(320*240))()
    data=(ctypes.c_uint8*len(rom)).from_buffer_copy(rom)
    assert lib.wf1989_render_sprite_indices(data,len(rom),ctypes.byref(frame),320,240,actual,320*240)==0
    assert list(actual)==reference
    opaque=sum(x!=65535 for x in reference)
    print(f'CP454 real firmware sprite pixels PASS: 76,800 canvas indices, {opaque} nontransparent, 48 authentic ROM tiles, synthetic RAM labels')

if __name__=='__main__':main(sys.argv[1],sys.argv[2])
