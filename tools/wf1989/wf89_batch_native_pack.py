#!/usr/bin/env python3
"""Atomic eight-wrestler 1989 art factory (reviewed frames only, no placeholders)."""
from __future__ import annotations
import argparse,json,shutil,tempfile
from pathlib import Path
from wf89_native_pack import InvalidArtwork,build
ROSTER=('Hulk Hogan','Randy Savage','Ultimate Warrior','Big Boss Man',
        'Hacksaw Jim Duggan','Honky Tonk Man','Ted DiBiase','Andre the Giant')
def build_all(index,root,out):
    items=json.loads(index.read_text()).get('actors')
    if not isinstance(items,list) or len(items)!=8:raise InvalidArtwork('all eight source manifests required')
    entries=[]
    for item in items:
        path=item.get('manifest')
        if not isinstance(path,str) or not path:raise InvalidArtwork('missing source manifest')
        full=(root/path).resolve()
        if not full.is_relative_to(root.resolve()) or not full.is_file():raise InvalidArtwork('source path traversal/missing file')
        entries.append((full,json.loads(full.read_text())))
    identities=[m.get('name') for _,m in entries]
    slots=[m.get('native_slot') for _,m in entries]
    if len(set(identities))!=8 or set(identities)!=set(ROSTER) or len(set(slots))!=8:
        raise InvalidArtwork('duplicated/incomplete wrestler identities or native slots')
    if next(m for _,m in entries if m['name']=='Andre the Giant').get('body_class')!='giant':
        raise InvalidArtwork('Andre giant identity required')
    if out.exists():raise InvalidArtwork('output exists')
    out.parent.mkdir(parents=True,exist_ok=True)
    tmp=Path(tempfile.mkdtemp(prefix='.wf89-eight-',dir=out.parent))
    try:
        reports=[]
        for file,m in entries:reports.append(build(file,root,tmp/'staging'/str(m['native_slot'])))
        for folder in (tmp/'staging').iterdir():
            for category in ('wrestlers','select','hud'):
                source=folder/category
                if not source.is_dir():raise InvalidArtwork('missing staged artwork category')
                dst=tmp/category;dst.mkdir(exist_ok=True)
                for file in source.iterdir():
                    target=dst/file.name
                    if target.exists():raise InvalidArtwork('file collision')
                    shutil.move(str(file),str(target))
        shutil.rmtree(tmp/'staging')
        (tmp/'eight_source_report.json').write_text(json.dumps({'reviewed_art_packages':8,
            'playable_wrestlers_certified':0,'actors':reports},indent=2)+'\n')
        tmp.rename(out)
        return reports
    except Exception:
        shutil.rmtree(tmp,ignore_errors=True);raise
def main():
    p=argparse.ArgumentParser()
    for k in ('index','source-root','out'):p.add_argument('--'+k,required=True,type=Path)
    a=p.parse_args()
    print(json.dumps({'staged_art_packages':len(build_all(a.index,a.source_root,a.out)),
                      'playable_wrestlers_certified':0}))
if __name__=='__main__':main()
