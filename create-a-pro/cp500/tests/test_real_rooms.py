#!/usr/bin/env python3
"""Byte-exact CP500 vs CP499; original donor bytes already verified by export."""
from pathlib import Path
import hashlib,subprocess,os,json,tempfile,sys
ROOT=Path(__file__).resolve().parents[1];CP499=ROOT.parent/'CP499/native/scenes'
exe=Path(sys.argv[1]) if len(sys.argv)>1 else ROOT/'evidence/swf500_host'
rooms=[r['room'] for r in json.loads((ROOT/'scenes/registry.json').read_text())['rooms']]
results=[]
with tempfile.TemporaryDirectory(prefix='swf500_real_') as tmp:
    for room in rooms:
        source=ROOT/'scenes'/f'{room}.swf500'
        base=Path(tmp)/'test'
        proc=subprocess.run([str(exe),str(source),str(source),str(base)],env={**os.environ,'SDL_VIDEODRIVER':'dummy','ASAN_OPTIONS':'detect_leaks=0'},capture_output=True,text=True)
        assert proc.returncode==0,(room,proc.stdout,proc.stderr)
        expected=(CP499/f'{room}.native.rgba').read_bytes()
        for k in range(2):
            observed=Path(str(base)+f'_frame{k}.rgba').read_bytes()
            assert observed==expected,(room,k)
        results.append({'room':room,'pixel_count':1680*720,'matching_pixels':1680*720,'source_sha256':hashlib.sha256(expected).hexdigest()})
report={'status':'PASS','rooms':len(results),'frame_comparisons':len(results)*2,'pixel_comparisons':len(results)*2*1680*720,'all_pixels_equal':True,'reference':'CP499 provisional native RGBA; not original RetroMania live output','detail':results}
(ROOT/'evidence/CP500_real_scene_verification.json').write_text(json.dumps(report,indent=2)+'\n')
print('SWF_CP500_EIGHT_ROOM_NATIVE_PASS:',len(results),'rooms, 16 rendered frames,',report['pixel_comparisons'],'pixels exact')
