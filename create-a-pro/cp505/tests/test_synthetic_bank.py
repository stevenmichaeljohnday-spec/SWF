#!/usr/bin/env python3
"""Independent stdlib synthetic donor assets for public CI; no commercial art."""
import argparse,hashlib,os,struct,subprocess,tempfile,zlib
from pathlib import Path
ap=argparse.ArgumentParser();ap.add_argument('native');ap.add_argument('out',type=Path);a=ap.parse_args();a.out.mkdir(parents=True,exist_ok=True)
frames=[bytes(78400),bytes(range(256))*306+bytes(range(64)),bytes([255,32,5,180])*19600]
assert all(len(f)==78400 for f in frames)
compressed=[zlib.compress(f,1) for f in frames]
clips=[(0,0,100,0,2),(0,1,101,2,2)];refs=[0,1,2,0]
start=36+len(clips)*20+len(refs)*4+len(frames)*52
header=struct.pack('<8s7I',b'SWF505B1',1,140,140,2,4,3,0)
blob=bytearray(header)
for c in clips:blob.extend(struct.pack('<5I',*c))
for n in refs:blob.extend(struct.pack('<I',n))
ptr=start
for raw,comp in zip(frames,compressed):
 blob.extend(struct.pack('<QIII32s',ptr,len(comp),zlib.crc32(raw),len(raw),hashlib.sha256(raw).digest()))
 ptr+=len(comp)
for comp in compressed:blob.extend(comp)
assert len(blob)==ptr
out=a.out/'synthetic.swf505';out.write_bytes(blob)
def run(path,expected):
 p=subprocess.run([a.native,str(path),'--verify'],capture_output=True,text=True)
 assert (p.returncode==0)==expected,(path,p.returncode,p.stderr)
run(out,True)
for case,at in [('bad_magic',0),('bad_version',8),('bad_width',12),('bad_role',36+4),('bad_ref',36+40),('bad_image_size',36+40+16+16),('bad_zlib',start+1)]:
 b=bytearray(blob);b[at]^=0xff;path=a.out/f'{case}.swf505';path.write_bytes(b);run(path,False);path.unlink()
for case,data in [('truncated',blob[:-7]),('trailing',blob+b'EXTRA')]:
 path=a.out/f'{case}.swf505';path.write_bytes(data);run(path,False);path.unlink()
for role,ordinal,original in [(0,0,frames[0]),(0,1,frames[1]),(1,0,frames[2]),(1,1,frames[0])]:
 target=a.out/f'{role}_{ordinal}.rgba';p=subprocess.run([a.native,str(out),'--extract','0',str(role),str(ordinal),str(target)],capture_output=True,text=True)
 assert p.returncode==0,(p.stderr,p.stdout)
 assert target.read_bytes()==original;target.unlink()
print('SWF505_SYNTHETIC_SOURCE_ASSET_PASS malformed=9 extracts=4 deduplicated=1')
