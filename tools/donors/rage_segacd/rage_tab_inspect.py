#!/usr/bin/env python3
"""Parse original WWF Rage in the Cage Sega CD TAB pose, stream and part tables.
Structure-only: stream control-word raster instructions need further decoding.
"""
from pathlib import Path
import json
import sys

def u16(b,at):
    return int.from_bytes(b[at:at+2],"big")

def s8(v):
    return v-256 if v>=128 else v

def parse_tab(path):
    b=Path(path).read_bytes()
    boundaries=[u16(b,k) for k in range(0,10,2)]
    assert boundaries[0]==10 and boundaries[-1]==len(b)
    assert all(a<z for a,z in zip(boundaries,boundaries[1:]))
    frames,streams,index,parts=(b[a:z] for a,z in zip(boundaries,boundaries[1:]))
    frame_dir=u16(frames,0)
    frame_ptrs=[u16(frames,k) for k in range(0,frame_dir,2)]+[len(frames)]
    assert all(a<z for a,z in zip(frame_ptrs,frame_ptrs[1:]))
    poses=[]
    for a,z in zip(frame_ptrs,frame_ptrs[1:]):
        frame=frames[a:z]
        assert frame[-2:]==b"\xff\xff"
        elems=[]
        k=0
        while k<len(frame):
            ref=u16(frame,k)
            if ref==0xffff:
                assert k==len(frame)-2
                k+=2
                break
            if ref==0x8000:
                elems.append({"separator":True})
                k+=2
                continue
            assert ref%2==0 and k+4<=len(frame)
            elems.append({"stream_ref":ref//2,"x":s8(frame[k+2]),"y":s8(frame[k+3])})
            k+=4
        assert k==len(frame)
        poses.append(elems)

    # Logical stream-directory offsets are nonmonotonic and may be reused.
    indices=[u16(index,k) for k in range(0,len(index),2)]
    logical=[]
    for at in indices:
        assert 0<=at<len(streams) and at%2==0
        words=[]
        while at+2<=len(streams):
            v=u16(streams,at)
            at+=2
            if v==0x8000:
                break
            words.append(v)
        else:
            raise ValueError("unterminated graphics stream")
        logical.append(words)

    # Part directory contains reused/nonmonotonic references as well.
    plen=u16(parts,0)
    pidx=[u16(parts,k) for k in range(0,plen,2)]
    components=[]
    for at in pidx:
        assert plen<=at<len(parts)
        rows=[]
        while at+2<=len(parts):
            ref=u16(parts,at)
            if ref==0xffff:
                break
            assert ref%2==0 and at+6<=len(parts) and ref//2<len(logical)
            rows.append({"stream_ref":ref//2,"transform_bytes":
                        [s8(v) for v in parts[at+2:at+6]]})
            at+=6
        else:
            raise ValueError("unterminated component")
        components.append(rows)
    assert all(e["stream_ref"]<len(logical) for p in poses for e in p if "stream_ref" in e)
    return {
        "character":Path(path).stem,
        "pose_count":len(poses),
        "stream_count":len(logical),
        "component_count":len(components),
        "first_pose":poses[0],
        "first_pose_graphics":[
            {"reference":e,"original_words":[f"{x:04x}" for x in logical[e["stream_ref"]]]}
            for e in poses[0] if "stream_ref" in e
        ],
        "bounds":boundaries
    }

if __name__=="__main__":
    for f in sys.argv[1:]:
        print(json.dumps(parse_tab(f),indent=2))
