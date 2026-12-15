#!/usr/bin/env python3
"""CP413: batch-feed staged independent art to the existing native --art-ingest.

This preserves native art-ingest as the sole native tile packer, rather than
replicating sprite palettes or 21-bit graphics addressing in Python. Every
profile is a *temporary legacy combat template* pending source move dispatch.
All commercial sprites and generated packages remain in a private staging tree.
"""
import argparse,json,subprocess,sys
from pathlib import Path

def batch(engine: Path,stage: Path,modules: Path,logdir: Path):
    data=json.loads((stage/'roster_staging_manifest.json').read_text())
    root=engine.parent.parent
    logdir.mkdir(exist_ok=True,parents=True)
    results=[]
    for row in data['actors']:
        slot=row['proposed_slot']
        if not row['within_cp409_capacity']:
            results.append({'slot':slot,'character':row['source_character'],'status':'blocked_slot_capacity'})
            continue
        src=stage/row['stable_key']; dst=modules/str(slot)
        dst.mkdir(parents=True,exist_ok=True)
        # WARNING: stock clone base is compatibility-only; NOT independent gameplay.
        meta={'clone_of':0,'body_class':0,'name':row['source_character']+' [2012 source art]'}
        (dst/'wrestler.json').write_text(json.dumps(meta)+'\n')
        required=('poses.json','tiles.json','palette.json','sheet.png')
        existing_log=logdir/f'ingest_{slot:02d}.log'
        if all((dst/f).exists() for f in required) and existing_log.exists() and 'art-ingest:' in existing_log.read_text():
            ok=True  # verified prior local conversion, resumable; never silently reuse incomplete output
        else:
            cmd=[str(engine),'--art-ingest',str(src),str(slot),str(dst)]
            p=subprocess.run(cmd,cwd=engine.parent,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=90)
            existing_log.write_text(p.stdout)
            ok=p.returncode==0 and all((dst/f).exists() for f in required)
        results.append({'slot':slot,'character':row['source_character'],'status':'native_art_ingest_pass' if ok else 'native_art_ingest_failed',
                        'log':str(logdir/f'ingest_{slot:02d}.log'),
                        'source_pose_count':row['art_pose_count']})
        print(f'{slot} {row["source_character"]}: {results[-1]["status"]}',flush=True)
        if not ok:break
    report={'stage':'native_art_package_only','gameplay_independent':False,'results':results,
            'native_ingest_pass':sum(x['status']=='native_art_ingest_pass' for x in results),
            'remaining_capacity_blocked':sum(x['status']=='blocked_slot_capacity' for x in results)}
    (logdir/'native_ingest_results.json').write_text(json.dumps(report,indent=2)+'\n')
    if any(x['status']=='native_art_ingest_failed' for x in results):raise RuntimeError('native art ingest failure')
    return report
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--engine',type=Path,required=True)
    p.add_argument('--stage',type=Path,required=True);p.add_argument('--modules',type=Path,required=True)
    p.add_argument('--logs',type=Path,required=True);a=p.parse_args()
    r=batch(a.engine.resolve(),a.stage.resolve(),a.modules.resolve(),a.logs.resolve())
    print(json.dumps({k:v for k,v in r.items() if k!='results'}))
