#!/usr/bin/env python3
"""CP413 native visual probes. Genuine 320x240 WF engine screenshots, not overlays.

Scope: only isolated MOD profile and headless TAG-mode harness. This script
explicitly does not invoke, alter, or sign off Royal Rumble.
"""
import argparse, hashlib, json, os, re, subprocess
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont

def probe(engine:Path,profile:str,manifest:Path,dest:Path,frames:int=240):
    rows=json.loads(manifest.read_text())['actors']
    assert len(rows)==38
    slots=[int(x['proposed_slot']) for x in rows]
    assert len(set(slots))==38
    dest.mkdir(exist_ok=True,parents=True)
    out=[]
    for i in range(0,38,2):
        a=rows[i]; b=rows[i+1]; sa=int(a['proposed_slot']);sb=int(b['proposed_slot'])
        path=dest/f'pair_{i//2:02d}_{sa}_vs_{sb}.ppm'
        env=os.environ.copy();env['WF_W1']=str(sa);env['WF_W2']=str(sb)
        cmd=[str(engine),'--profile',profile,'--headless','--frames',str(frames),'--shot',str(path)]
        run=subprocess.run(cmd,cwd=engine.parent,env=env,capture_output=True,text=True,timeout=75)
        transcript=run.stdout+'\n'+run.stderr
        (dest/f'pair_{i//2:02d}.log').write_text(transcript)
        paks=[re.search(r'package: wrestler\s+'+str(s)+r'\s+sheet loaded from pak',transcript) for s in (sa,sb)]
        with Image.open(path) as im:
            frame=im.convert('RGB')
            unique=len(frame.getcolors(320*240) or [])
            frame.save(path.with_suffix('.png'))
        passed=(run.returncode==0 and all(paks) and frame.size==(320,240) and unique>=40)
        entry={'pair':i//2,'actors':[a['source_character'],b['source_character']],
               'slots':[sa,sb],'engine_exit_code':run.returncode,'frame_size':[320,240],
               'unique_rgb_colors':unique,'native_art_packages_loaded':bool(all(paks)),
               'visual_machine_gate':passed,'human_visual_review':'required',
               'png':str(path.with_suffix('.png')),
               'sha256':hashlib.sha256(path.read_bytes()).hexdigest()}
        out.append(entry)
        print(f'pair {i//2:02d}: {sa}/{sb} loaded={bool(all(paks))} colors={unique} status={"PASS" if passed else "FAIL"}',flush=True)
    summary={'engine':'native WF engine', 'profile':profile,'pairs':19,
        'native_frame_capture_pass':sum(x['visual_machine_gate'] for x in out),
        'independent_gameplay_certified':False,'stock_royal_rumble_touched':False,
        'results':out}
    (dest/'native_roster_probe.json').write_text(json.dumps(summary,indent=2)+'\n')
    if summary['native_frame_capture_pass']!=19:
        raise RuntimeError('native visual machine gate failed')
    # Pure conventional contact layout; no regeneration or image manipulation.
    cols=4;rows_n=5;tilew=320;tileh=260
    sheet=Image.new('RGB',(cols*tilew,rows_n*tileh),(30,30,30))
    draw=ImageDraw.Draw(sheet)
    for i,entry in enumerate(out):
        x=(i%cols)*tilew;y=(i//cols)*tileh
        with Image.open(entry['png']) as im:sheet.paste(im,(x,y+20))
        label=f"{entry['slots'][0]} vs {entry['slots'][1]}"
        draw.text((x+4,y+4),label,fill=(230,230,230))
    sheet.save(dest/'native_all38_19_matches.png')
    return summary

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--engine',type=Path,required=True)
    p.add_argument('--profile',default='cp4132012')
    p.add_argument('--manifest',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True)
    p.add_argument('--frames',type=int,default=240)
    a=p.parse_args()
    res=probe(a.engine.resolve(),a.profile,a.manifest.resolve(),a.out.resolve(),a.frames)
    print(json.dumps({k:v for k,v in res.items() if k!='results'},indent=2))
