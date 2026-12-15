#!/usr/bin/env python3
"""Deterministic synthetic regression tests; no copyrighted ROM bytes required."""
import json
import pathlib
import subprocess
import sys
import tempfile

binary=pathlib.Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as d:
    d=pathlib.Path(d)
    paths=[d/'oam.bin',d/'vram.bin',d/'cgram.bin']
    oam=bytearray(544)
    for i in range(128): oam[4*i+1]=240
    oam[0:4]=bytes([20,50,3,0x60])
    oam[4:8]=bytes([25,60,4,0x62])
    oam[512]=0
    vram=bytearray(65536);vram[0xc000]=9
    cgram=bytearray(512);cgram[2]=31
    for p,v in zip(paths,[oam,vram,cgram]): p.write_bytes(v)
    cmd=[str(binary),*[str(x) for x in paths]]
    p=subprocess.run(cmd,capture_output=True,text=True)
    assert p.returncode==0,p.stderr
    a=json.loads(p.stdout)
    assert a['onscreen_entries']==2,a
    assert a['offscreen_entries']==126,a
    assert a['vram_nonzero_bytes']==1,a
    assert a['cgram_nonblack_colours']==1,a
    assert a['attributes']==[{'attr':96,'count':1},{'attr':98,'count':1}],a
    assert a['palette_counts']==[1,1,0,0,0,0,0,0],a
    for i in range(3):
        original=paths[i].read_bytes()
        for mutation in (original[:-1], original+b'\0'):
            paths[i].write_bytes(mutation)
            p=subprocess.run(cmd,capture_output=True,text=True)
            assert p.returncode==1 and not p.stdout,(i,p.returncode,p.stdout,p.stderr)
        paths[i].write_bytes(original)
    p=subprocess.run([str(binary)],capture_output=True,text=True)
    assert p.returncode==2
print('PASS: deterministic synthetic OAM audit, 6 corrupt-size rejects, usage reject')
