#!/usr/bin/env python3
"""Evidence test: compare candidate Sega CD TAB tile-sequence edge continuity.
Neither the palette nor the assembled wrestler pose is established.
Usage: python rage_stream_alignment.py --tab-dir original --decoded-dir decoded --output scores.json
"""
import argparse
import json
import random
from pathlib import Path

def u16(b,at):return int.from_bytes(b[at:at+2],"big")

def adjacent_pairs(tab):
    boundaries=[u16(tab,k) for k in range(0,10,2)]
    if boundaries[0]!=10 or boundaries[-1]!=len(tab):raise ValueError("Invalid TAB")
    stream=tab[boundaries[1]:boundaries[2]]
    directory=tab[boundaries[2]:boundaries[3]]
    offsets=[u16(directory,k) for k in range(0,len(directory),2)]
    pairs=[]
    for at in offsets:
        run=[]
        while at+2<=len(stream):
            w=u16(stream,at);at+=2
            if w==0x8000:break
            if w&0x8000:
                pairs.extend(zip(run,run[1:]))
                run=[]
            else:run.append(w&0x1fff)  # Candidate mask
        else:raise ValueError("Unterminated stream")
        pairs.extend(zip(run,run[1:]))
    return pairs

def boundary_score(data,pairs,axis):
    size=len(data)//32
    matches=opaque_pairs=total_matches=used=0
    for ta,tb in pairs:
        if ta>=size or tb>=size:continue
        a=data[ta*32:ta*32+32]
        b=data[tb*32:tb*32+32]
        if axis=="horizontal":
            end=[a[j*4+3]&15 for j in range(8)]
            start=[b[j*4]>>4 for j in range(8)]
        else:
            end=[v for x in a[28:32] for v in (x>>4,x&15)]
            start=[v for x in b[:4] for v in (x>>4,x&15)]
        for x,y in zip(end,start):
            if x and y:
                opaque_pairs+=1
                matches+=int(x==y)
            total_matches+=int(x==y)
        used+=1
    return {"valid_tile_pairs":used,"opaque_boundary_pairs":opaque_pairs,
            "opaque_match_fraction":round(matches/opaque_pairs,4) if opaque_pairs else None,
            "all_pixel_match_fraction":round(total_matches/(8*used),4) if used else None}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--tab-dir",type=Path,required=True)
    p.add_argument("--decoded-dir",type=Path,required=True)
    p.add_argument("--output",type=Path,required=True)
    a=p.parse_args()
    report={}
    for file in sorted(a.tab_dir.glob("*.TAB")):
        name=file.stem
        sequence=adjacent_pairs(file.read_bytes())
        data=(a.decoded_dir/(name+".4bpp")).read_bytes()
        random.seed(0)
        pool=[v for pair in sequence for v in pair]
        random_sequence=[(random.choice(pool),random.choice(pool)) for _ in sequence]
        report[name]={"sequential_pairs":len(sequence),
            "horizontal":boundary_score(data,sequence,"horizontal"),
            "vertical":boundary_score(data,sequence,"vertical"),
            "random_vertical":boundary_score(data,random_sequence,"vertical")}
    report["_status"]="Geometry evidence only; no verified palette, sprite poses, or game stream grammar."
    a.output.write_text(json.dumps(report,indent=2)+"\n")
    for name,v in report.items():
        if name.startswith("_"):continue
        print(name,v["horizontal"]["opaque_match_fraction"],
              v["vertical"]["opaque_match_fraction"],
              v["random_vertical"]["opaque_match_fraction"])

if __name__=="__main__":main()
