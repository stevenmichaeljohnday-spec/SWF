#!/usr/bin/env python3
"""CP500 self-contained GitHub CI SDL2 actor/room-transition fixture."""
from pathlib import Path
import os,struct,subprocess,tempfile,sys
exe=Path(sys.argv[1]).resolve()
def layer(depth,x,pixels):
    w=len(pixels)//4
    return struct.pack('<iiiIIII',depth,x,0,w,1,len(pixels),1)+pixels
def packet(pixels,front=False):
    entries=[layer(10,0,pixels)]
    if front:entries.append(layer(-10,0,bytes([0,0,255,255])))
    return struct.pack('<8sIII',b'SWF500P1',2,1,len(entries))+b''.join(entries)
with tempfile.TemporaryDirectory() as t:
    d=Path(t);(d/'scene1').write_bytes(packet(bytes([255,0,0,255]*2),True))
    (d/'scene2').write_bytes(packet(bytes([255,255,255,255]*2)))
    (d/'actor').write_bytes(bytes([0,255,0,255]))
    p=subprocess.run([str(exe),str(d/'scene1'),str(d/'scene2'),str(d/'out'),str(d/'actor'),'1','1','0','0','0','1'],env={**os.environ,'SDL_VIDEODRIVER':'dummy'},capture_output=True,text=True)
    assert p.returncode==0,(p.returncode,p.stdout,p.stderr)
    first=(d/'out_frame0.rgba').read_bytes();second=(d/'out_frame1.rgba').read_bytes()
    assert first==bytes([0,0,255,255,255,0,0,255]),first
    assert second==bytes([255,255,255,255,0,255,0,255]),second
    print('SWF_CP500_NATIVE_HOST_CI_PASS actor movement, foreground occlusion, SDL2 and room transition')
