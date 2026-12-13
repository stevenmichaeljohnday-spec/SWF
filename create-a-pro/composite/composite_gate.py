#!/usr/bin/env python3
"""CP397 – quantify a GENUINE native composite silhouette without inventing a hitbox.

Inputs are unedited 320x240 native P6 shots from the SAME deterministic
match frame, rendered once with WF_ONLYROW=<actor row> and once with
WF_ONLYROW=99, plus the instrumented native JSONL event log. The delta
includes the entire paired composite; it cannot distinguish individual bodies.
"""
import argparse
import hashlib
import json
import pathlib
import sys

W,H=320,240

def read_ppm(path):
    raw=path.read_bytes()
    # The native renderer writes deterministic P6 320x240 max 255.
    header=b'P6\n320 240\n255\n'
    if not raw.startswith(header) or len(raw)!=len(header)+W*H*3:
        raise ValueError(f'Invalid or incomplete native P6 frame: {path}')
    return raw[len(header):],hashlib.sha256(raw).hexdigest()

def audit(frame,full,bg,events):
    a,sha1=read_ppm(full);b,sha2=read_ppm(bg)
    if sha1==sha2:raise ValueError('No isolated composite pixels')
    rows=events.read_text(encoding='utf-8').splitlines()
    if len(rows)<2:raise ValueError('No native event records')
    preamble=json.loads(rows[0])
    if preamble.get('schema')!='swf.native.sprite-emission.v1' or preamble.get('certified_contact') is not False:
        raise ValueError('Untrusted or incompatible trace schema')
    observed=[json.loads(row) for row in rows[1:]]
    pairs=[x for x in observed if x.get('frame')==frame and
           isinstance(x.get('partner'),int) and x['partner']>=0 and
           x.get('sprite_end',0)>x.get('sprite_begin',0)]
    if not pairs:raise ValueError('No native partnered actor emitted at requested frame')
    xx0=W;yy0=H;xx1=0;yy1=0;nonzero=0
    for idx in range(W*H):
        start=idx*3
        if a[start:start+3]==b[start:start+3]:continue
        x=idx%W;y=idx//W
        xx0=min(xx0,x);yy0=min(yy0,y)
        xx1=max(xx1,x+1);yy1=max(yy1,y+1)
        nonzero+=1
    if nonzero==0:raise ValueError('No composite silhouette measured')
    return {
        'schema':'swf.native.paired-composite-evidence.v1',
        'frame':frame,'full_image_sha256':sha1,'background_sha256':sha2,
        'differing_pixels':nonzero,'combined_bounds_half_open':[xx0,yy0,xx1,yy1],
        'paired_actor_slots':sorted(set(x['actor'] for x in pairs)),
        'paired_victim_slots':sorted(set(x['partner'] for x in pairs)),
        'evidence':'original native renderer; deterministic WF_ONLYROW filtered frames',
        'independent_body_masks':False,
        'landmark_certification':False,
        'animation_contact_certification':False,
        'gameplay_release_approved':False,
        'reason':'The measured silhouette contains both bodies in one authentic composite; no separated striker/victim mask or physics hitbox comparison exists.'
    }

def main():
    p=argparse.ArgumentParser()
    p.add_argument('--frame',required=True,type=int)
    p.add_argument('--full',required=True,type=pathlib.Path)
    p.add_argument('--background',required=True,type=pathlib.Path)
    p.add_argument('--trace',required=True,type=pathlib.Path)
    p.add_argument('--out',required=True,type=pathlib.Path)
    a=p.parse_args()
    if a.frame<0:raise SystemExit('frame must be nonnegative')
    result=audit(a.frame,a.full,a.background,a.trace)
    a.out.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print(f"frame={a.frame} paired actors={result['paired_actor_slots']} victims={result['paired_victim_slots']} occupied={result['differing_pixels']} bbox={result['combined_bounds_half_open']} release=BLOCKED")
if __name__=='__main__':main()
