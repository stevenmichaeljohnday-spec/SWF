#!/usr/bin/env python3
"""Private synthetic RAM fixture; visual pipeline test only, not gameplay."""
import hashlib,json,sys
from pathlib import Path
from PIL import Image,ImageDraw
from cp455_render_capture import render

def generate(root,rom,assembly):
 root=Path(root);c=root/'fixture_ram';c.mkdir(parents=True,exist_ok=True)
 header={'schema':1,'type':'header','driver':'wwfsstaru7','clock':'emulated_time_us',
  'sprite_address':'0x100000','sprite_bytes':1024,'palette_address':'0x140000','palette_bytes':768,'screen_flipped':None}
 lines=[header]
 for k in range(4):
  sp=bytearray(1024);pal=bytearray(768)
  for i in range(8):
   x=20+(i%4)*72+k*2;y=53+(i//4)*72
   sx=(256-(x+16))&511;sy=(256-(y+16))&511
   tile=[0,2,4,6,480,482,484,486][i]
   vals=(sy&255,((i%16)<<4)|3|((8 if sx>=256 else 0))|((4 if sy>=256 else 0)),(tile>>8)&63,tile&255,sx&255)
   for j,v in enumerate(vals):sp[i*10+2*j:i*10+2*j+2]=v.to_bytes(2,'big')
  for j in range(384):pal[2*j:2*j+2]=((j%16)<<8|(j%16)<<4|j%16).to_bytes(2,'big')
  (c/f'sprite_{k:06d}.bin').write_bytes(sp)
  (c/f'palette_{k:06d}.bin').write_bytes(pal)
  lines.append(dict(type='frame',index=k,emulated_us=16667*k+1,
    sprite_file=f'sprite_{k:06d}.bin',palette_file=f'palette_{k:06d}.bin'))
 lines.append(dict(type='footer',total_frames=4))
 (c/'manifest.ndjson').write_text(''.join(json.dumps(x)+'\n' for x in lines))
 r=render(c,rom,assembly,root/'fixture_render',0,True)
 # 4-frame nearest-neighbor diagnostic sheet. No art retouching.
 im=Image.new('RGB',(640,560),(30,32,38));draw=ImageDraw.Draw(im)
 for i in range(4):
  x=(i%2)*320;y=(i//2)*280
  f=Image.open(root/'fixture_render'/f'frame_{i:06d}.png').convert('RGBA')
  under=Image.new('RGBA',(320,240),(30,32,38,255));under.alpha_composite(f)
  im.paste(under.convert('RGB'),(x,y))
  draw.rectangle([x,y+240,x+319,y+279],fill=(24,24,29))
  draw.text((x+7,y+247),f'TEST RAM frame {i+1} / NOT GAMEPLAY',fill=(255,255,255))
 im.save(root/'evidence/CP455_native_capture_pipeline_fixture.png')
 print('CP455 synthetic native source art pixel pipeline:',len(r['frames']),'frames, artwork unchanged')
if __name__=='__main__':generate(*sys.argv[1:])
