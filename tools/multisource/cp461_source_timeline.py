#!/usr/bin/env python3
"""CP461 source-only per-frame WWF Superstars sprite/colour laboratory.

No wrestler identity, action label, hitbox, or production approval is inferred.
Only genuine CP455 capture frames with exact ROM SHA are accepted. Does not
write to the source capture folder; immutable evidence used for stage review.
"""
from __future__ import annotations
import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
import re
import statistics

EXPECTED_ROM = '93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6'
NAME = re.compile(r'(sprite|palette)_([0-9]{6})\.bin\Z')

def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()

def frame_records(raw: bytes) -> list[dict]:
    if len(raw) != 1024:
        raise ValueError('sprite RAM must be 1024 bytes')
    result=[]
    for record in range(102):
        pos=record*10
        w0,w1,w2,w3,w4=(int.from_bytes(raw[pos+j:pos+j+2], 'big') for j in (0,2,4,6,8))
        if not w1&1:
            continue
        chain=1+((w1>>1)&1)
        tile=((w3&255)|((w2&63)<<8))&~(chain-1)
        if tile+chain>16384:
            raise ValueError('out-of-range tile ID')
        y=((256-((w0&255)|((w1&4)<<6)))&511)-16
        x=((256-((w4&255)|((w1&8)<<5)))&511)-16
        result.append({'record':record,'tile':tile,'tiles':chain,'x':x,'y':y,
                       'bank':(w1>>4)&15,'fx':(w2>>7)&1,'fy':(w2>>6)&1})
    return result

def bank_pose_signature(records: list[dict], bank: int) -> tuple[str, tuple[int,int] | None]:
    """Pure per-bank geometric fingerprint, invariant to common X/Y translation.

    A palette bank is not necessarily a wrestler and may contain multiple
    objects. Relative geometry is measured, not subjectively called an action.
    """
    group=[r for r in records if r['bank']==bank]
    if not group:
        return 'ABSENT', None
    minx=min(r['x'] for r in group)
    miny=min(r['y'] for r in group)
    geometry=sorted((r['tile'],r['tiles'],r['x']-minx,r['y']-miny,r['fx'],r['fy']) for r in group)
    return sha256(json.dumps(geometry,separators=(',',':')).encode()),(minx,miny)

def rgb444(word: int) -> str:
    return '#%02X%02X%02X' % ((word&15)*17,((word>>4)&15)*17,((word>>8)&15)*17)

def scan(source:Path, rom:Path, out:Path) -> dict:
    source=source.resolve();rom=rom.resolve();out=out.resolve()
    if out.exists() or out==source or source in out.parents:
        raise ValueError('refusing overwrite or source-tree writes')
    if not rom.is_file() or sha256(rom.read_bytes())!=EXPECTED_ROM:
        raise ValueError('approved Basic Fun Superstars ROM SHA256 required')
    lines=(source/'manifest.ndjson').read_text().splitlines()
    if len(lines)<3:
        raise ValueError('incomplete manifest')
    header=json.loads(lines[0]);footer=json.loads(lines[-1])
    if (header.get('schema')!=1 or header.get('type')!='header' or
        header.get('driver')!='wwfsstaru7' or header.get('sprite_bytes')!=1024 or
        header.get('palette_bytes')!=768 or header.get('clock')!='emulated_time_us'):
        raise ValueError('not a CP455 original-memory capture')
    frames=[json.loads(line) for line in lines[1:-1]]
    if footer.get('type')!='footer' or footer.get('total_frames')!=len(frames):
        raise ValueError('truncated capture footer')
    if not frames or len(frames)>3600:
        raise ValueError('unsupported capture length')
    names=set();timeline=[];timestamps=[];sprite_hashes=[];palette_hashes=[]
    bank_usage=Counter();part_counts=Counter();bank_states=defaultdict(list)
    previous=None
    for i,f in enumerate(frames):
        if f.get('type')!='frame' or type(f.get('index'))!=int or f['index']!=i or type(f.get('emulated_us'))!=int:
            raise ValueError('frame indices must be consecutive')
        stamp=f['emulated_us']
        if timestamps and stamp<=timestamps[-1]:
            raise ValueError('timestamps must be strictly increasing')
        timestamps.append(stamp)
        samples=[]
        for kind,size in [('sprite',1024),('palette',768)]:
            name=f.get(kind+'_file')
            if not isinstance(name,str) or not NAME.fullmatch(name) or name!=f'{kind}_{i:06}.bin' or name in names:
                raise ValueError('unexpected or duplicate capture file')
            names.add(name)
            file=(source/name)
            if file.is_symlink() or not file.is_file() or file.resolve().parent!=source:
                raise ValueError('missing, symlinked, or escaped source RAM')
            raw=file.read_bytes()
            if len(raw)!=size:
                raise ValueError('RAM sample size mismatch')
            samples.append(raw)
        sprite,palette=samples;records=frame_records(sprite)
        sprite_hashes.append(sha256(sprite));palette_hashes.append(sha256(palette))
        changes=0 if previous is None else sum(sprite[n*10:n*10+10]!=previous[n*10:n*10+10] for n in range(102))
        for rec in records:
            bank_usage[rec['bank']]+=1
            part_counts[rec['bank']]+=rec['tiles']
        for bank in range(16):
            state,anchor=bank_pose_signature(records,bank)
            bank_states[bank].append((state,anchor))
        timeline.append({'index':i,'emulated_us':stamp,'sprite_sha256':sprite_hashes[-1],
                         'palette_sha256':palette_hashes[-1],'enabled_records':len(records),
                         'decoded_parts':sum(p['tiles'] for p in records),
                         'changed_records':changes,
                         'bank_record_counts':{str(b):sum(r['bank']==b for r in records) for b in sorted({r['bank'] for r in records})}})
        previous=sprite
    periods=[b-a for a,b in zip(timestamps,timestamps[1:])]
    segments=[];start=0
    for i in range(1,len(sprite_hashes)+1):
        if i==len(sprite_hashes) or sprite_hashes[i]!=sprite_hashes[start]:
            segments.append({'start_frame':start,'end_frame':i-1,'frame_count':i-start,
                             'start_emulated_us':timestamps[start],
                             'sprite_sha256':sprite_hashes[start]})
            start=i
    bank_sequences=[]
    for bank in range(16):
        states=bank_states[bank];runs=[];run_start=0
        for i in range(1,len(states)+1):
            if i==len(states) or states[i][0]!=states[run_start][0]:
                state=states[run_start][0]
                runs.append({'first_frame':run_start,'last_frame':i-1,
                             'duration_frames':i-run_start,
                             'duration_emulated_us':(i-run_start)*statistics.median(periods) if periods else None,
                             'relative_geometry_sha256':state,
                             'first_anchor_xy':states[run_start][1],
                             'last_anchor_xy':states[i-1][1],
                             'actor_identity':'UNASSIGNED'})
                run_start=i
        bank_sequences.append({'palette_bank':bank,
            'distinct_relative_geometry_states':len(set(s[0] for s in states)),
            'relative_geometry_transitions':len(runs)-1,
            'sequences':runs,
            'interpretation':'palette-bank geometry, not a certified wrestler animation'})
    palette=(source/frames[0]['palette_file']).read_bytes()
    all_words=[int.from_bytes(palette[j:j+2],'big') for j in range(0,768,2)]
    banks=[]
    for bank in range(16):
        indices=list(range(128+bank*16,144+bank*16))
        banks.append({'bank':bank,'record_observations':bank_usage[bank],
                      'decoded_part_observations':part_counts[bank],
                      'source_palette_rgb':[rgb444(all_words[n]) for n in indices],
                      'color_indices':indices,'source_pose_identity':'UNASSIGNED'})
    report={'schema':'swf_cp461_source_timeline_v1','source_rom_sha256':EXPECTED_ROM,
      'provenance':'CP455 MAME emulated memory, CP460 Basic Fun firmware variant',
      'source_frame_count':len(frames),'first_emulated_us':timestamps[0],
      'last_emulated_us':timestamps[-1],
      'emulated_frame_interval_median_us':statistics.median(periods) if periods else None,
      'emulated_frame_interval_min_us':min(periods) if periods else None,
      'emulated_frame_interval_max_us':max(periods) if periods else None,
      'frame_rate_estimate_hz':round(1e6/statistics.median(periods),5) if periods else None,
      'distinct_whole_sprite_ram_states':len(set(sprite_hashes)),
      'distinct_palette_ram_states':len(set(palette_hashes)),
      'sprite_state_transitions':sum(a!=b for a,b in zip(sprite_hashes,sprite_hashes[1:])),
      'exact_whole_ram_state_segments':segments,'source_palette_banks':banks,
      'bank_relative_pose_sequences':bank_sequences,
      'frames':timeline,
      'interpretation':{'timing':'emulated frame times measured; not verified move/keyframe intervals',
        'record_grouping':'only palette-bank frequency and whole-RAM segmentation; no actor grouping certified',
        'wrestler_identities_assigned':False,'hogan_nine_treatment_d_colors_resolved':False,
        'wrestler_factory_animations_approved':0,'visual_in_match_native_verified':False}}
    out.parent.mkdir(parents=True,exist_ok=True)
    out.write_text(json.dumps(report,indent=2)+'\n')
    return report

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--capture',type=Path,required=True)
    p.add_argument('--rom',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True)
    args=p.parse_args()
    r=scan(args.capture,args.rom,args.out)
    print(json.dumps({k:r[k] for k in ['source_frame_count','emulated_frame_interval_median_us','frame_rate_estimate_hz','distinct_whole_sprite_ram_states','sprite_state_transitions','distinct_palette_ram_states']},indent=2))
