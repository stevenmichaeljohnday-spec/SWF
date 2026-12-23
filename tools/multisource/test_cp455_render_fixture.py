import json,tempfile,sys,hashlib,os
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from cp455_render_capture import render

def test():
 with tempfile.TemporaryDirectory() as name:
  p=Path(name);capture=p/'capture';capture.mkdir()
  lst=[dict(type='header',schema=1,driver='wwfsstaru7',clock='emulated_time_us',sprite_address='0x100000',sprite_bytes=1024,palette_address='0x140000',palette_bytes=768,screen_flipped=None)]
  for i in range(2):
   s=bytearray(1024);pal=bytearray(768)
   # Real ROM tile #0 displayed at left, fixture-only RAM placement.
   s[0:2]=((256-88)&255).to_bytes(2,'big')
   s[2:4]=(1).to_bytes(2,'big')
   s[8:10]=((256-(50+16+i))&255).to_bytes(2,'big')
   for j in range(384):pal[j*2:j*2+2]=(0x08f).to_bytes(2,'big')
   (capture/f'sprite_{i:06d}.bin').write_bytes(s)
   (capture/f'palette_{i:06d}.bin').write_bytes(pal)
   lst.append(dict(type='frame',index=i,emulated_us=i*16667+1,sprite_file=f'sprite_{i:06d}.bin',palette_file=f'palette_{i:06d}.bin'))
  lst.append(dict(type='footer',total_frames=2))
  (capture/'manifest.ndjson').write_text(''.join(json.dumps(x)+'\n' for x in lst))
  d=Path(__file__).resolve().parents[1]
  rom=os.environ.get('SWF_CP455_OWNED_ROM')
  if not rom:
   print('CP455 original ROM art test skipped: set SWF_CP455_OWNED_ROM to owned user source');return
  lib=Path(os.environ.get('SWF_CP455_ASSEMBLY_LIB',str(d/'private/libwf1989assembly.so')))
  x=render(capture,rom,lib,p/'images',0,True)
  assert len(x['frames'])==2 and x['fixture'] and not x['wrestler_pose_certified']
  assert (p/'images/frame_000000.png').is_file()
  try:render(capture,rom,lib,p/'images',0,True)
  except ValueError:pass
  else:raise AssertionError('overwrote original output')
 print('CP455 PASS: real recovered ROM + synthetic RAM + native C RGB rendering, correctly labelled as fixture')
if __name__=='__main__':test()
