#!/usr/bin/env python3
"""Fixture-only audit regression. No donor or user artwork in CI."""
from pathlib import Path
import subprocess, tempfile, zlib, struct

def chunk(tag, data):
    return struct.pack('!I',len(data))+tag+data+struct.pack('!I',zlib.crc32(tag+data)&0xffffffff)

def png(w,h,p,variant='colour'):
    rows=[]
    for y in range(h):
        row=bytearray()
        for x in range(w):
            if variant=='transparent': a=0
            elif variant=='partial': a=128 if x==1 else 255
            else: a=255
            # ~4,800 distinct colours in the 52x94 Bulldog fixture.
            row+=bytes(((x*19+y*13)&255,(x*29+y*37)&255,(x*47+y*83)&255,a))
        rows.append(b'\0'+row)
    p.write_bytes(b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('!2I5B',w,h,8,6,0,0,0))
                  +chunk(b'IDAT',zlib.compress(b''.join(rows)))+chunk(b'IEND',b''))

factory=Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory(prefix='swf-native-rgba-audit-') as temp:
    root=Path(temp);(root/'assets').mkdir();exe=root/'audit'
    subprocess.run(['clang','-std=c11','-O2','-Wall','-Wextra','-Werror',
        '-I'+str(factory/'src'),str(factory/'src/swf_factory_audit.c'),
        str(factory/'tests/wf_factory_cli.c'),'-lpng','-o',str(exe)],check=True)
    def fixtures(bulldog='colour',savage='colour'):
        png(52,94,root/'assets/bulldog.png',bulldog)
        png(54,99,root/'assets/savage.png',savage)
    def check(name,ok,keyword):
        p=subprocess.run([str(exe),str(root)],text=True,capture_output=True)
        assert (p.returncode==0)==ok,(name,p.returncode,p.stdout,p.stderr)
        assert keyword in p.stdout+p.stderr,(name,p.stdout,p.stderr)
        print('PASS',name,'accepted' if ok else 'rejected')
    fixtures();check('unrestricted 32-bit colour',True,'palette_policy=UNRESTRICTED')
    fixtures('partial');check('partial alpha accepted',True,'partial_alpha=94')
    fixtures('transparent');check('empty sprite rejected',False,'gate=BLOCKED')
    fixtures();png(53,94,root/'assets/bulldog.png');check('wrong dimensions',False,'dimensions')
    fixtures();(root/'assets/savage.png').write_bytes(b'invalid');check('corrupt PNG',False,'unreadable')
