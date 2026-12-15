from pathlib import Path
import sys, hashlib, json, tempfile
from PIL import Image
sys.path.insert(0,str(Path(__file__).resolve().parent))
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from wf1989_animation_stage_v2 import stage

def test(lib,reference_root):
 with tempfile.TemporaryDirectory() as d:
  root=Path(d);sr=root/'source';sr.mkdir()
  # Genuine CP447 approved A standing reference (NOT an original animation).
  real_reference=(reference_root/'Hogan_A.png').exists()
  if real_reference:
   im=Image.open(reference_root/'Hogan_A.png').convert('RGBA')
  else:
   im=Image.new('RGBA',(54,106),(0,0,0,0))
   im.putpixel((20,25),(85,85,119,255))
  im.save(sr/'real_A.png')
  # A second synthetic *cropped* pose verifies immutable-space geometry, not a recovered frame.
  crop=im.crop((0,0,36,66));crop.save(sr/'synthetic_pose.png')
  def frame(file,ordinal,duration,point=(27,105),offset=(0,0),exact=False):
   return dict(file=file,ordinal=ordinal,duration_ticks=duration,
    anchor_source=list(point),offset_source=list(offset),
    sha256=hashlib.sha256((sr/file).read_bytes()).hexdigest(),
    approved_reference_pose=exact)
  manifest={'schema':2,'source':'superstars1989','actor':'Hulk Hogan','config_id':19890021,
   'source_authenticated':True,'natural_base':[44,87],'target_base':[54,106],
   'clips':[{'clip_id':'preview','frame_count':2,'complete_source_sequence':False,
             'original_timing_verified':False,'frames':[
                frame('real_A.png',0,2),frame('synthetic_pose.png',1,4,offset=(-4,3))]}]}
  # Geometry 44x87->54x106 would upscale the CP447 54x106 reference and produce
  # mismatched source colour/shape dimensions but palette mapping is still valid.
  (sr/'manifest.json').write_text(json.dumps(manifest))
  out=root/'preview';s=stage(sr/'manifest.json',lib,out)
  assert len(s['clips'][0]['frames'])==2
  assert s['clips'][0]['frames'][0]['native_dimensions']==[66,129]
  assert s['clips'][0]['frames'][1]['native_dimensions']==[44,80]
  assert s['clips'][0]['frames'][1]['offset_native']==[-5,4]
  assert s['clips'][0]['total_ticks']==6
  assert s['native_gameplay_certified']==False
  assert (out/'preview'/'0001.png').is_file()
  assert s['clips'][0]['frames'][0]['duration_provenance']=='preview_declared_unverified'
  # Approved native reference is handled without natural-source rescaling;
  # fingerprint-locked C11 exact mode reproduces CP451 pixel approval.
  if real_reference:
   exact=dict(manifest)
   exact['reference_sheet_verified']=True
   exact['clips']=[{'clip_id':'standing_only','frame_count':1,
                    'complete_source_sequence':False,'original_timing_verified':False,
                    'frames':[frame('real_A.png',0,1,point=(27,105),exact=True)]}]
   exact['clips'][0]['frames'][0]['input_space']='approved_native_canvas'
   (sr/'exact.json').write_text(json.dumps(exact))
   exact_summary=stage(sr/'exact.json',lib,root/'approved_reference')
   assert exact_summary['clips'][0]['frames'][0]['native_dimensions']==[54,106]
   with Image.open(root/'approved_reference/standing_only/0000.png') as im_exact, Image.open(reference_root/'Hogan_D.png') as im_d:
    assert im_exact.convert('RGBA').tobytes()==im_d.convert('RGBA').tobytes()
   assert not exact_summary['native_gameplay_certified']
  try:stage(sr/'manifest.json',lib,out)
  except ValueError:pass
  else:raise AssertionError('overwritten staging')
  manifest['clips'][0]['frames'][1]['ordinal']=0
  (sr/'manifest.json').write_text(json.dumps(manifest))
  try:stage(sr/'manifest.json',lib,root/'rejected')
  except ValueError:pass
  else:raise AssertionError('duplicate source ordinal accepted')
  assert not (root/'rejected').exists()
  manifest['clips'][0]['frames'][1]['ordinal']=1
  manifest['clips'][0]['frames'][1]['duration_ticks']=0
  (sr/'manifest.json').write_text(json.dumps(manifest))
  try:stage(sr/'manifest.json',lib,root/'rejected')
  except ValueError:pass
  else:raise AssertionError('invented time accepted')
  print('CP452 Python stage PASS: private authentic standing art + synthetic variable-pose geometry, metadata, rollback, release-gated')

if __name__=='__main__':test(Path(sys.argv[1]),Path(sys.argv[2]))
