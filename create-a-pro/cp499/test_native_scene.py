#!/usr/bin/env python3
"""CP499 native renderer test with independent malformed-packet and blend fixtures.
No donor files required; optional path to native executable. Standard library only.
"""
from __future__ import annotations
import os,struct,subprocess,sys,tempfile
from pathlib import Path
BIN=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else Path(__file__).with_name('swf499_sdl_renderer')
assert BIN.is_file(),f'missing executable {BIN}'

def packet(w,h,sprites):
    data=bytearray(struct.pack('<8sIII',b'SWF499P1',w,h,len(sprites)))
    for x,y,sw,sh,pix in sprites:
        data.extend(struct.pack('<iiIII',x,y,sw,sh,len(pix)));data.extend(pix)
    return bytes(data)

def execute(src,success=True,show=False):
    with tempfile.TemporaryDirectory(prefix='swf499test_') as tmp:
        p=Path(tmp)/'scene.swf499';out=Path(tmp)/'output.rgba';p.write_bytes(src)
        cmd=[str(BIN),str(p),str(out)]+(['--display'] if show else [])
        proc=subprocess.run(cmd,capture_output=True,text=True,env={**os.environ,'SDL_VIDEODRIVER':'dummy','ASAN_OPTIONS':'detect_leaks=0'})
        assert (proc.returncode==0)==success,(proc.returncode,proc.stdout,proc.stderr)
        return out.read_bytes() if success else b''

# Transparent backdrop, sprite alpha over transparent, then opaque foreground.
scene=packet(2,2,[(0,0,2,2,bytes((0,0,0,0, 250,10,20,255, 20,40,60,255, 1,2,3,0))),
                  (0,0,1,1,bytes((100,50,25,128))),
                  (1,0,1,1,bytes((0,255,0,255)))])
result=execute(scene)
assert result==bytes((100,50,25,128,0,255,0,255,20,40,60,255,0,0,0,0)),(result.hex())
assert execute(scene,show=True)==result
# Clipping of negative and oversized location.
assert execute(packet(1,1,[(-1,-1,2,2,bytes((1,2,3,255, 4,5,6,255, 7,8,9,255, 10,11,12,255)))]))==bytes((10,11,12,255))
# A valid empty packet creates a clear frame.
assert execute(packet(1,1,[]))==bytes(4)
# Reject malformed and truncated inputs, overflow and trailing garbage.
for malformed in (b'',scene[:12],b'NOT499!!'+scene[8:],scene[:-1],scene+b'\0',packet(0,1,[]),packet(4097,1,[]),
                  packet(1,1,[(0,0,1,1,b'ABC')])):
    execute(malformed,success=False)
print('SWF_CP499_NATIVE_FIXTURE_PASS: alpha, opaque overdraw, clipping, clear and eight corrupted input cases')
