import json, tempfile,sys,os
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from cp455_summarise_capture import run

def test():
 with tempfile.TemporaryDirectory() as name:
  root=Path(name)
  items=[dict(schema=1,type='header',driver='wwfsstaru7',clock='emulated_time_us',sprite_address='0x100000',sprite_bytes=1024,palette_address='0x140000',palette_bytes=768,screen_flipped=None)]
  for i in range(3):
   s=bytearray(1024); p=bytearray(768)
   if i:s[2:4]=(1).to_bytes(2,'big');s[8:10]=(240-i).to_bytes(2,'big');p[256]=i
   (root/f'sprite_{i:06d}.bin').write_bytes(s);(root/f'palette_{i:06d}.bin').write_bytes(p)
   items.append(dict(type='frame',index=i,emulated_us=i*16667+100,
     sprite_file=f'sprite_{i:06d}.bin',palette_file=f'palette_{i:06d}.bin'))
  items.append(dict(type='footer',total_frames=3))
  (root/'manifest.ndjson').write_text(''.join(json.dumps(x)+'\n' for x in items))
  lib=Path(os.environ.get('SWF_CP455_DELTA_LIB',str(Path(__file__).resolve().parents[1]/'private/libswf455delta.so')))
  r=run(root,lib)
  assert len(r['deltas'])==2 and not r['animation_timing_certified']
  assert [x['changed_records'] for x in r['deltas']]==[1,1]
  assert [x['changed_palette_words'] for x in r['deltas']]==[1,1]
 print('CP455 native summary contract PASS; test images and RAM synthetic only')
if __name__=='__main__':test()
