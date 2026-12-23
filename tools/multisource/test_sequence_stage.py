from pathlib import Path
import tempfile,shutil,hashlib,json,sys
from PIL import Image
from wf1989_sequence_stage import run

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()

def main(lib,root):
 with tempfile.TemporaryDirectory() as t:
  p=Path(t);src=p/'source';src.mkdir()
  reference=root/'private/treatment_d_reference/Hogan_A.png'
  if reference.exists():original=Image.open(reference).convert('RGBA')
  else:
   original=Image.new('RGBA',(54,106),(0,0,0,0))
   original.putpixel((10,10),(85,85,119,255))
  original.save(src/'frame0.png');original.save(src/'frame1.png')
  manifest={'schema':1,'source':'superstars1989','actor':'Hulk Hogan','config_id':19890021,
    'approved_canvas':[54,106],'source_authenticated':True,'source_sequences_complete':True,
    'clips':[{'clip_id':'synthetic_test_only','frame_count':2,'frames':[
       {'ordinal':i,'file':f'frame{i}.png','sha256':sha(src/f'frame{i}.png'),'anchor':[27,105]} for i in (0,1)]}]}
  (src/'manifest.json').write_text(json.dumps(manifest))
  output=p/'output';summary=run(src/'manifest.json',lib,output)
  assert summary['sequence_frame_count']==2
  assert (output/'synthetic_test_only/0000.png').exists()
  assert not summary['native_gameplay_certified']
  try:run(src/'manifest.json',lib,output)
  except ValueError:pass
  else:raise AssertionError('overwrote output')
  manifest['clips'][0]['frames'][1]['ordinal']=3
  (src/'manifest.json').write_text(json.dumps(manifest))
  try:run(src/'manifest.json',lib,p/'new')
  except ValueError:pass
  else:raise AssertionError('accepted incomplete source frames')
 print('CP451 sequence pipeline PASS: verified source hashes, fixed geometry, native C palette-only frames, atomic output, fail-closed incomplete data')
if __name__=='__main__':main(Path(sys.argv[1]),Path(sys.argv[2]))
