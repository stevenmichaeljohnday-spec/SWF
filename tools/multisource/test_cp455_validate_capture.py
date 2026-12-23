import tempfile,sys,json,os
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from cp455_validate_capture import validate

def test():
 with tempfile.TemporaryDirectory() as root:
  p=Path(root)
  head={'schema':1,'type':'header','driver':'wwfsstaru7','sprite_address':'0x100000','sprite_bytes':1024,'palette_address':'0x140000','palette_bytes':768,'clock':'emulated_time_us','screen_flipped':None}
  lines=[head]
  for i in range(3):
   sn=f'sprite_{i:06d}.bin';pn=f'palette_{i:06d}.bin'
   (p/sn).write_bytes(bytes([i])*1024);(p/pn).write_bytes(bytes([i])*768)
   lines.append({'type':'frame','index':i,'emulated_us':i*16667+100,'sprite_file':sn,'palette_file':pn})
  lines.append({'type':'footer','total_frames':3})
  def save(rows): (p/'manifest.ndjson').write_text(''.join(json.dumps(r)+'\n' for r in rows))
  save(lines)
  v=validate(p,expected_frames=3);assert v['total_frames']==3
  assert len(v['frames'])==3 and not v['rom_identity_verified'] and v['screen_flipped']=='unknown'
  assert all(x['sprite_changed'] for x in v['frames'])
  for change in ('timestamp','index','size','missing','flip','footer'):
   copy=json.loads(json.dumps(lines)); name=None
   if change=='timestamp':copy[2]['emulated_us']=copy[1]['emulated_us']
   if change=='index':copy[2]['index']=6
   if change=='size':name=p/'sprite_000001.bin';name.write_bytes(b'bad')
   if change=='missing':copy[2]['palette_file']='palette_999999.bin'
   if change=='flip':copy[0]['screen_flipped']=True
   if change=='footer':copy[-1]['total_frames']=4
   save(copy)
   try:validate(p)
   except ValueError:pass
   else:raise AssertionError('accepted '+change)
   if name:name.write_bytes(bytes([1])*1024)
  save(lines);assert validate(p)['total_frames']==3
 print('CP455 PASS: three-frame MAME-format fixture, six corruptions rejected; no authentic runtime capture claimed')
if __name__=='__main__':test()
