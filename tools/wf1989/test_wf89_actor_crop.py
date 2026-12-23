import hashlib,json,tempfile
from pathlib import Path
from PIL import Image
from wf89_actor_crop import compose
def run():
 with tempfile.TemporaryDirectory() as temp:
  root=Path(temp);actors=[]
  for i,name in enumerate(('Hulk Hogan','Andre the Giant')):
   path=root/f'actor{i}.png'
   image=Image.new('RGBA',(256,240),(0,0,0,0));image.putpixel((12+i,23+i),(170,187,204,255));image.save(path)
   actors.append({'name':name,'image':path.name,'source_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),'bbox':[10,20,20,30],'reviewed_source_bbox':True})
  spec=root/'actors.json';data={'source':'Superstars 1989 decoded original sprite-RAM frame','actors':actors};spec.write_text(json.dumps(data))
  result=compose(spec,root,root/'out');assert len(result)==2 and all(not x['native_wrestler_playable'] for x in result)
  actors[0]['reviewed_source_bbox']=False;spec.write_text(json.dumps(data))
  try:compose(spec,root,root/'bad');assert False
  except ValueError:pass
  assert not (root/'bad').exists()
  actors[0]['reviewed_source_bbox']=True;actors[0]['source_sha256']='0'*64;spec.write_text(json.dumps(data))
  try:compose(spec,root,root/'bad2');assert False
  except ValueError:pass
  assert not (root/'bad2').exists()
 print('CP426_SOURCE_REVIEW_CROP_PROVENANCE_PASS')
if __name__=='__main__':run()
