#!/usr/bin/env python3
"""Strict visible RGBA/alpha and timeline check. Hidden RGB is reported separately."""
import hashlib, json, sys
from pathlib import Path
from PIL import Image

def same(expected, actual, label):
    assert actual.size == expected.size, (label, expected.size, actual.size)
    hidden = 0
    for i,(a,b) in enumerate(zip(expected.getdata(), actual.getdata())):
        assert a[3] == b[3] and (a[3] == 0 or a[:3] == b[:3]), f"{label}: changed visible RGBA/alpha at {i%expected.width},{i//expected.width}"
        hidden += a != b
    print(f"PASS {label}: visible RGBA and all alpha exact; transparent RGB differences={hidden}")

def atlas(out, name, expected, durations=None):
    data = json.loads((out/(name+".json")).read_text())
    frames = data["frames"]
    if isinstance(frames,dict): frames=list(frames.values())
    assert len(frames) == len(expected), (name,len(frames))
    with Image.open(out/(name+".png")) as image:
        image=image.convert("RGBA")
        for i,(f,a) in enumerate(zip(frames,expected)):
            box=f["frame"]; x,y,w,h=(box[k] for k in ("x","y","w","h"))
            assert x>=0 and y>=0 and x+w<=image.width and y+h<=image.height
            assert (w,h)==a.size
            assert f.get("trimmed",False)==False and f.get("rotated",False)==False
            same(a,image.crop((x,y,x+w,y+h)),f"{name} frame {i+1}")
            if durations: assert f["duration"]==durations[i], f
    if durations:
        tags=data["meta"]["frameTags"]
        assert any(t["name"]=="verification" and t["from"]==0 and t["to"]==1 for t in tags)
        assert {l["name"] for l in data["meta"]["layers"]} >= {"Master","Verification only"}

def verify(master,out):
    a=Image.open(master).convert("RGBA")
    assert a.size==(52,94)
    assert a.getpixel((0,0))[3]==0, "fixture marker must be outside artwork"
    same(a,Image.open(out/"roundtrip.png").convert("RGBA"),"reopened master PNG")
    atlas(out,"master_atlas",[a])
    b=a.copy(); b.putpixel((0,0),(12,34,56,255))
    atlas(out,"timeline_atlas",[a,b],[125,250])
    for name in ("master.aseprite","timeline.aseprite"):
        raw=(out/name).read_bytes()
        assert len(raw)>128 and raw[4:6]==b"\xe0\xa5", name
        print(f"{name} SHA256 {hashlib.sha256(raw).hexdigest()}")
    print("PASS Aseprite editable project, layer edit, frame durations, tags, PNG/JSON")

if __name__=="__main__":
    verify(Path(sys.argv[1]),Path(sys.argv[2]))
