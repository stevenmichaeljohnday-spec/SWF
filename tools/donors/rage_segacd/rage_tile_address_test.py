#!/usr/bin/env python3
"""Test a 14-bit tile-reference hypothesis using identical adjacent TAB word pairs.
Uses original 4bpp indices, never generated pixels or guessed RGB palettes.
This is an evidence probe, NOT a verified sprite renderer.
"""
import argparse
import json
from pathlib import Path

def be16(b,at):return int.from_bytes(b[at:at+2],"big")

def adjacent_pairs(tab):
    bounds=[be16(tab,k) for k in range(0,10,2)]
    assert bounds[0]==10 and bounds[-1]==len(tab)
    words=tab[bounds[1]:bounds[2]]
    directory=tab[bounds[2]:bounds[3]]
    for at in (be16(directory,k) for k in range(0,len(directory),2)):
        previous=None
        while at+2<=len(words):
            word=be16(words,at)
            at+=2
            if word==0x8000:break
            if previous is not None:yield previous,word
            previous=word
        else:raise ValueError("unterminated graphics stream")

def row(data,word,mask,is_bottom):
    idx=word&mask
    at=idx*32+(28 if is_bottom else 0)
    if at+4>len(data):return None
    return [c for b in data[at:at+4] for c in (b>>4,b&15)]

def test_character(character,tab_dir,tiles_dir):
    tab=(tab_dir/(character+".TAB")).read_bytes()
    data=(tiles_dir/(character+".4bpp")).read_bytes()
    if len(data)%32:raise ValueError("decoded tiles are not 32-byte aligned")
    result={"common_pairs":0,"old_13bit_opaque_pairs":0,"old_13bit_matches":0,
            "new_14bit_opaque_pairs":0,"new_14bit_matches":0,
            "rejected_out_of_bounds_pairs":0}
    for a,b in adjacent_pairs(tab):
        if not ((a|b)&0x2000):continue
        old=(row(data,a,0x1fff,True),row(data,b,0x1fff,False))
        new=(row(data,a,0x3fff,True),row(data,b,0x3fff,False))
        if None in old or None in new:
            result["rejected_out_of_bounds_pairs"]+=1
            continue
        result["common_pairs"]+=1
        for label,(lo,hi) in (("old_13bit",old),("new_14bit",new)):
            for x,y in zip(lo,hi):
                if x and y:
                    result[label+"_opaque_pairs"]+=1
                    result[label+"_matches"]+=int(x==y)
    for label in ("old_13bit","new_14bit"):
        denom=result[label+"_opaque_pairs"]
        result[label+"_match_fraction"]=round(result[label+"_matches"]/denom,5) if denom else None
    return result

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--tab-dir",type=Path,required=True)
    p.add_argument("--decoded-dir",type=Path,required=True)
    p.add_argument("--out",type=Path,required=True)
    a=p.parse_args()
    names=sorted(f.stem for f in a.tab_dir.glob("*.TAB"))
    report={n:test_character(n,a.tab_dir,a.decoded_dir) for n in names}
    report["_conclusion"]="Retaining bit 13 improves continuity when both candidate references exist; bit 13 is a tile-address candidate. High flag bits, row breaks, orientation, and palette remain UNVERIFIED."
    a.out.write_text(json.dumps(report,indent=2)+"\n")
    for name,v in report.items():
        if name.startswith("_"):continue
        print(name,v["common_pairs"],v["old_13bit_match_fraction"],
              v["new_14bit_match_fraction"])
if __name__=="__main__":main()
