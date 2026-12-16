import pathlib, struct, zlib, subprocess, sys, tempfile
from PIL import Image
# Diagnostic geometry only, no donor artwork.
import json
dataset=json.loads(pathlib.Path(__file__).with_name('cp512_anchors_projected.json').read_text())
assert dataset['schema']==2
anchors=dataset['anchors']
assert len(anchors)==14 and len({(a['kind'],a['index']) for a in anchors})==14
points=[tuple(a['unwrapped_y_down_origin']) for a in anchors]
for a,(x,y) in zip(anchors,points):
 assert a['native_origin']==[x,256-y]
ox,oy=16-min(0,min(x for x,y in points)),16-min(0,min(y for x,y in points))
w,h=max(320,max(x for x,y in points))+ox+17,max(240,max(y for x,y in points))+oy+17
def chunk(t,b): return struct.pack('<IH',len(b)+6,t)+b
def layer(n):
 b=n.encode()
 return chunk(0x2004,struct.pack('<HHHHHHB',1,0,0,0,0,0,255)+bytes(3)+struct.pack('<H',len(b))+b)
def cel(i,x,y,p): return chunk(0x2005,struct.pack('<HhhBH',i,x,y,255,2)+bytes(7)+struct.pack('<HH',3,3)+zlib.compress(p*9))
with tempfile.TemporaryDirectory() as tmp:
 p=pathlib.Path(tmp)
 chunks=[]
 expected=Image.new('RGBA',(w,h))
 for i,(x,y) in enumerate(points):
  c=((230,90,60),(60,180,230),(80,210,100))[0 if i<6 else 1 if i<12 else 2]+(255,)
  x,y=x+ox-1,y+oy-1
  chunks.extend([layer('anchor_'+str(i)),cel(i,x,y,bytes(c))])
  expected.paste(c,(x,y,x+3,y+3))
 b=b''.join(chunks)
 frame=struct.pack('<IHHHHI',16+len(b),0xf1fa,len(chunks),100,0,0)+b
 # File header: speed is WORD, followed by reserved DWORDs, transparent index, etc.
 header=struct.pack('<IHHHHHI',128+len(frame),0xa5e0,1,w,h,32,1)+struct.pack('<H',100)+bytes(108)
 assert len(header)==128
 src=p/'anchors.aseprite'; src.write_bytes(header+frame)
 out=p/'roundtrip.aseprite'; png=p/'roundtrip.png'
 subprocess.run([sys.argv[1],'-b',str(src),'--save-as',str(out)],check=True)
 subprocess.run([sys.argv[1],'-b',str(out),'--save-as',str(png)],check=True)
 actual=Image.open(png).convert('RGBA')
 assert actual.size==expected.size and actual.tobytes()==expected.tobytes(), 'pixel mismatch'
 raw=out.read_bytes(); pos=144; layers=0; cels=0
 while pos<len(raw):
  size,t=struct.unpack_from('<IH',raw,pos)
  assert size>=6 and pos+size<=len(raw)
  layers+=t==0x2004; cels+=t==0x2005
  pos+=size
 assert layers==14 and cels==14, (layers,cels)
 print('PASS: real Aseprite geometry roundtrip, 14 editable layers, exact RGBA')
