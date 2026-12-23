#!/usr/bin/env python3
"""Validate exact MAME CPU-side sprite+palette frame dumps with independent hashes.
Captures remain non-certified until emulator ROM identity, interaction and original
on-screen poses are reviewed. Never trusts a supplied manifest to prove provenance.
"""
import argparse,hashlib,json,re,sys
from pathlib import Path

NAME=re.compile(r'(sprite|palette)_([0-9]{6})\.bin\Z')

def sha(x):return hashlib.sha256(x).hexdigest()
def validate(folder, expected_rom_sha256=None, expected_frames=None):
    folder=Path(folder).resolve(); lines=(folder/'manifest.ndjson').read_text().splitlines()
    if len(lines)<3:raise ValueError('missing complete header, frames and footer')
    entries=[json.loads(x) for x in lines]
    header,footer=entries[0],entries[-1]; frames=entries[1:-1]
    expected={'schema':1,'type':'header','driver':'wwfsstaru7','sprite_address':'0x100000','sprite_bytes':1024,
              'palette_address':'0x140000','palette_bytes':768,'clock':'emulated_time_us'}
    if any(header.get(k)!=v for k,v in expected.items()):raise ValueError('incorrect driver or memory map')
    if header.get('screen_flipped') is not None:raise ValueError('unverified screen flip must remain unknown')
    if footer.get('type')!='footer' or footer.get('total_frames')!=len(frames) or not frames:
        raise ValueError('missing/corrupt footer')
    if expected_frames is not None and expected_frames!=len(frames):raise ValueError('unexpected capture frame count')
    if len(frames)>3600:raise ValueError('capture frame ceiling exceeded')
    if expected_rom_sha256 is not None and not re.fullmatch('[a-f0-9]{64}',expected_rom_sha256):
        raise ValueError('invalid claimed reference ROM digest')
    previous=-1; output=[];last_sprite=None;last_palette=None
    for i,frame in enumerate(frames):
        if frame.get('type')!='frame' or type(frame.get('index'))!=int or frame['index']!=i:
            raise ValueError('missing, repeated or reordered frame')
        stamp=frame.get('emulated_us')
        if type(stamp)!=int or stamp<=previous:raise ValueError('duplicate/invalid emulator timestamp')
        previous=stamp
        records={'index':i,'timestamp_us':stamp,'screen_flipped':None}
        for which,nbytes in (('sprite',1024),('palette',768)):
            name=frame.get(which+'_file')
            if type(name)!=str or not NAME.fullmatch(name) or NAME.fullmatch(name).groups()!=(which,f'{i:06d}'):
                raise ValueError('unsafe or mismatched data filename')
            p=(folder/name).resolve()
            if not p.is_file() or p.parent!=folder or p.is_symlink():raise ValueError('missing/unsafe frame data')
            raw=p.read_bytes()
            if len(raw)!=nbytes:raise ValueError('wrong frame memory size')
            records[which+'_sha256']=sha(raw)
        records['sprite_changed']=records['sprite_sha256']!=last_sprite
        records['palette_changed']=records['palette_sha256']!=last_palette
        last_sprite=records['sprite_sha256'];last_palette=records['palette_sha256']
        output.append(records)
    return {'schema':1,'source':'wwfsstaru7','capture_kind':'raw_mame_logical_cpu_memory',
            'capture_variant':'not_authenticated_until_rom_audit',
            'rom_expected_sha256':expected_rom_sha256,'rom_identity_verified':False,
            'source_timestamps':'emulator_claim_not_independently_replayed',
            'screen_flipped':'unknown','character_ids_verified':False,
            'original_pose_approved':False,'native_combat_certified':False,
            'frames':output,'total_frames':len(output),'capture_sha256':sha((folder/'manifest.ndjson').read_bytes())}

def main():
    ap=argparse.ArgumentParser();ap.add_argument('capture_folder');ap.add_argument('--out',required=True)
    ap.add_argument('--expected-frames',type=int);ap.add_argument('--expected-rom-sha256')
    a=ap.parse_args();out=Path(a.out).resolve()
    if out.exists():raise ValueError('refusing overwrite')
    r=validate(a.capture_folder,a.expected_rom_sha256,a.expected_frames)
    out.write_text(json.dumps(r,indent=2)+'\n');print('CP455 validated',r['total_frames'],'raw frames; actor certification remains false')
if __name__=='__main__':main()
