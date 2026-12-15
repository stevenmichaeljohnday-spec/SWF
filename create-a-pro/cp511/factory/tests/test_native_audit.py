#!/usr/bin/env python3
"""Self-contained strict PNG fixtures; does not ship or require donor artwork."""
from pathlib import Path
import os,sys,subprocess,tempfile,zlib,struct,shutil

def chunk(tag,data):
    return struct.pack('!I',len(data))+tag+data+struct.pack('!I',zlib.crc32(tag+data)&0xffffffff)

def png(w,h,fn,mode='valid'):
    rows=[]
    for y in range(h):
        raw=b''.join((bytes((190,100,75,255)) if mode!='rich' else bytes(((i*29+y*13)&255,(i*3+y*37)&255,(i*23+y*19)&255,255)) if mode=='rich' else bytes((190,100,75,255))) for i in range(w))
        if mode=='partial' and y==1:raw=bytes((190,100,75,77))*w
        rows.append(b'\x00'+raw)
    fn.write_bytes(b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('!2I5B',w,h,8,6,0,0,0))+chunk(b'IDAT',zlib.compress(b''.join(rows)))+chunk(b'IEND',b''))

root=Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='swf-factory-') as temp:
    td=Path(temp); (td/'assets').mkdir(); exe=td/'wf-factory'
    subprocess.run(['clang','-std=c11','-O1','-Wall','-Wextra','-Werror','-I'+str(root/'src'),str(root/'src/swf_factory_audit.c'),str(root/'tests/wf_factory_cli.c'),'-lpng','-o',str(exe)],check=True)
    def fixtures(mode='valid'):
        png(52,94,td/'assets/bulldog.png')
        png(54,99,td/'assets/savage.png')
        png(52,94,td/'assets/bulldog_palette15_candidate.png',mode)
    def check(mode,ok,keyword):
        fixtures(mode)
        res=subprocess.run([str(exe),str(td)],capture_output=True,text=True)
        assert (res.returncode==0)==ok,(mode,res.stdout,res.stderr)
        assert keyword in res.stdout+res.stderr,(mode,res.stdout,res.stderr)
        print(f'PASS {mode} expected={"ACCEPT" if ok else "REJECT"}')
    check('valid',True,'gameplay=NOT_VERIFIED')
    check('rich',False,'gate=BLOCKED')
    check('partial',False,'partial_alpha=52')
    fixtures(); png(53,94,td/'assets/bulldog_palette15_candidate.png')
    r=subprocess.run([str(exe),str(td)],capture_output=True,text=True)
    assert r.returncode!=0 and 'dimensions' in r.stderr
    print('PASS invalid dimensions rejected')
    fixtures(); (td/'assets/bulldog_palette15_candidate.png').write_bytes(b'badpng')
    r=subprocess.run([str(exe),str(td)],capture_output=True,text=True)
    assert r.returncode!=0 and 'unreadable' in r.stderr
    print('PASS corrupt PNG rejected')
