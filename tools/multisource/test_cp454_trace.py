import sys,tempfile,hashlib,json
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from wf1989_sprite_trace import process

def test(lib):
 with tempfile.TemporaryDirectory() as d:
  root=Path(d)/'source';root.mkdir()
  frames=[]
  for index,ts in enumerate([0,16667,33334]):
   raw=bytearray(1024)
   if index:
    # One enabled record, 1 tile; x changes in third frame.
    raw[2:4]=(1).to_bytes(2,'big')
    raw[8:10]=(240-index).to_bytes(2,'big')
   p=root/f'{index:04d}.bin';p.write_bytes(raw)
   frames.append(dict(index=index,timestamp_us=ts,ram_file=p.name,sha256=hashlib.sha256(raw).hexdigest(),screen_flipped=False))
  manifest=dict(schema=1,game='wwfsstaru7',ram_start='0x100000',byte_order='big',
       capture_variant='unverified_fixture',frames=frames)
  mp=root/'manifest.json';mp.write_text(json.dumps(manifest))
  out=Path(d)/'stage'
  result=process(mp,lib,out)
  assert result['total_frames']==3
  assert [f['enabled_records'] for f in result['frames']]==[0,1,1]
  assert [f['timestamp_us'] for f in result['frames']]==[0,16667,33334]
  assert not result['native_gameplay_certified']
  assert result['frames'][2]['decoded_parts'][0]['x']!=result['frames'][1]['decoded_parts'][0]['x']
  try:process(mp,lib,out)
  except ValueError:pass
  else:raise AssertionError('overwrote output')
  manifest['frames'][2]['timestamp_us']=16667
  mp.write_text(json.dumps(manifest))
  try:process(mp,lib,Path(d)/'badtime')
  except ValueError:pass
  else:raise AssertionError('accepted duplicate frame timestamp')
  manifest['frames'][2]['timestamp_us']=33334
  manifest['frames'][1]['sha256']='0'*64
  mp.write_text(json.dumps(manifest))
  try:process(mp,lib,Path(d)/'badhash')
  except ValueError:pass
  else:raise AssertionError('accepted modified original snapshot')
  assert not (Path(d)/'badhash').exists()
  manifest['frames'][1]['sha256']=frames[1]['sha256']
  manifest['frames'][2]['index']=4
  mp.write_text(json.dumps(manifest))
  try:process(mp,lib,Path(d)/'badsequence')
  except ValueError:pass
  else:raise AssertionError('accepted skipped frame index')
 print('CP454 trace PASS: real format, ordered timestamps, SHA256 evidence, overwrite protection and release gates')

if __name__=='__main__':test(sys.argv[1])
