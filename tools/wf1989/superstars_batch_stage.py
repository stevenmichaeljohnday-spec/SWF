#!/usr/bin/env python3
"""Atomic bulk Superstars 1989 native-asset staging from *reviewed* compositions.
The 16x16 ROM tiles alone cannot establish wrestler ownership, colour, timing,
correct HUD imagery or sprite contact points. Never substitute another actor's art.
"""
from __future__ import annotations
import argparse,hashlib,json,shutil,tempfile
from pathlib import Path
from PIL import Image
ROSTER=("Hulk Hogan","Randy Savage","Ultimate Warrior","Big Boss Man",
        "Hacksaw Jim Duggan","Honky Tonk Man","Ted DiBiase","Andre the Giant")
REQUIRED=("sheet.png","poses.json","avatar.png","hud.png","palette.json")
def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
def inside(root,path):
    p=(root/path).resolve();r=root.resolve()
    if not p.is_relative_to(r):raise ValueError("path outside source directory")
    return p
def audit(manifest,source_root):
    data=json.loads(manifest.read_text());actors=data.get("actors")
    if not isinstance(actors,list) or len(actors)!=8:
        raise ValueError("Superstars batch requires all 8 identities, including the two bosses")
    ids=set();slots=set();results=[]
    for a in actors:
        name=a.get("name");slot=a.get("native_slot")
        if name not in ROSTER or name in ids:raise ValueError("unknown or duplicate wrestler")
        ids.add(name)
        if slot is not None:
            if type(slot)!=int or slot<12 or slot in slots:raise ValueError("invalid/duplicate native slot")
            slots.add(slot)
        if name=="Andre the Giant" and a.get("body_class")!="giant":
            raise ValueError("Andre must retain giant body class")
        if name!="Andre the Giant" and a.get("body_class") not in ("standard","special"):
            raise ValueError("unreviewed body class")
        assets={};unready=[]
        for fn in REQUIRED:
            relative=a.get("assets",{}).get(fn)
            if not isinstance(relative,str) or not relative:
                unready.append(fn);continue
            p=inside(source_root,relative)
            if not p.is_file():unready.append(fn);continue
            if fn.endswith(".png"):
                with Image.open(p) as im:im.verify()
                with Image.open(p) as im:
                    if im.width<1 or im.height<1 or im.width>16384 or im.height>16384:
                        raise ValueError("invalid image geometry")
            else:
                content=json.loads(p.read_text())
                if not isinstance(content,dict) or not content:raise ValueError("invalid JSON asset")
            assets[fn]={"path":str(p.relative_to(source_root.resolve())),"sha256":sha(p)}
        verified=bool(a.get("source_composition_verified") is True and
                      a.get("palette_verified") is True and
                      a.get("native_geometry_verified") is True)
        ready=not unready and verified and slot is not None
        results.append({"name":name,"native_slot":slot,"body_class":a.get("body_class"),
                        "ready":ready,"missing_assets":unready,
                        "mapping_verified":verified,"assets":assets})
    if ids!=set(ROSTER):raise ValueError("incomplete roster")
    return {"source":"WWF Superstars 1989","actors":results,
            "ready":sum(x["ready"] for x in results),
            "pending":sum(not x["ready"] for x in results)}
def stage(manifest,source_root,out):
    result=audit(manifest,source_root)
    if result["pending"]:
        raise ValueError(f"{result['pending']} wrestler packages pending verified composition/portrait/geometry")
    if out.exists():raise ValueError("destination exists; refusing overwrite")
    out.parent.mkdir(parents=True,exist_ok=True)
    tmp=Path(tempfile.mkdtemp(prefix=".wf89-stage-",dir=out.parent))
    try:
        for a in result["actors"]:
            d=tmp/"wrestlers"/f'{a["native_slot"]:03d}';d.mkdir(parents=True)
            for filename,v in a["assets"].items():
                shutil.copy2(inside(source_root,v["path"]),d/filename)
            sel=tmp/"select";sel.mkdir(exist_ok=True)
            hud=tmp/"hud";hud.mkdir(exist_ok=True)
            shutil.copy2(d/"avatar.png",sel/f'{a["native_slot"]:03d}.png')
            shutil.copy2(d/"hud.png",hud/f'{a["native_slot"]:03d}.png')
        (tmp/"batch_report.json").write_text(json.dumps(result,indent=2)+"\n")
        tmp.rename(out)
    except Exception:
        shutil.rmtree(tmp,ignore_errors=True);raise
    return result
def main():
    p=argparse.ArgumentParser();p.add_argument("--manifest",required=True,type=Path)
    p.add_argument("--source-root",required=True,type=Path);p.add_argument("--out",type=Path)
    args=p.parse_args()
    report=stage(args.manifest,args.source_root,args.out) if args.out else audit(args.manifest,args.source_root)
    print(json.dumps({k:v for k,v in report.items() if k!="actors"},indent=2))
if __name__=="__main__":main()
