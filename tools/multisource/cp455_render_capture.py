#!/usr/bin/env python3
"""CP455 original ROM + captured RAM native renderer. Never certifies move identities.
Palette MUST come from actual MAME's palette backing share, not guessed colours.
If input is a synthetic fixture, every output is labelled as synthetic.
"""
import argparse,ctypes,hashlib,json,zipfile
from pathlib import Path
from PIL import Image,ImageDraw
from cp455_validate_capture import validate

ROM_SHA='93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6'
CHIPS=('c951.114','24j4-0.115','24j5-0.116','c950.117','24j2-0.118','24j3-0.119')
class Part(ctypes.Structure):
 _fields_=[('tile',ctypes.c_uint16),('x',ctypes.c_int32),('y',ctypes.c_int32),('palette_bank',ctypes.c_uint8),('flipx',ctypes.c_uint8),('flipy',ctypes.c_uint8),('record_index',ctypes.c_uint16)]
class Frame(ctypes.Structure):
 _fields_=[('parts',Part*204),('count',ctypes.c_uint32),('enabled_records',ctypes.c_uint32),('disabled_records',ctypes.c_uint32),('source_ram_verified',ctypes.c_uint8)]

def render(capture,rom_path,library,out_dir,screen_flipped=None,fixture=False):
    capture=Path(capture);rom_path=Path(rom_path);out=Path(out_dir)
    if out.exists():raise ValueError('output already exists')
    if screen_flipped not in (0,1,None):raise ValueError('invalid screen flip')
    if screen_flipped is None:raise ValueError('screen flip unknown: explicitly select 0 or 1; result remains unverified')
    audit=validate(capture)
    if hashlib.sha256(rom_path.read_bytes()).hexdigest()!=ROM_SHA:
        raise ValueError('incorrect original user ROM source')
    with zipfile.ZipFile(rom_path) as z:
        if z.testzip() is not None:raise ValueError('corrupt source ROM archive')
        rom=b''.join(z.read(chip) for chip in CHIPS)
    if len(rom)!=0x200000:raise ValueError('incorrect sprite ROM region')
    dll=ctypes.CDLL(str(Path(library).resolve()))
    dll.wf1989_assemble_sprite_ram.argtypes=[ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.c_int,ctypes.POINTER(Frame)]
    dll.wf1989_assemble_sprite_ram.restype=ctypes.c_int
    dll.wf1989_render_sprite_indices.argtypes=[ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.POINTER(Frame),ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint16),ctypes.c_size_t]
    dll.wf1989_render_sprite_indices.restype=ctypes.c_int
    dll.wf1989_indices_to_rgba.argtypes=[ctypes.POINTER(ctypes.c_uint16),ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t]
    dll.wf1989_indices_to_rgba.restype=ctypes.c_int
    out.mkdir(parents=True);rom_buffer=(ctypes.c_uint8*len(rom)).from_buffer_copy(rom)
    summary=[]
    try:
        for i in range(audit['total_frames']):
            snap=(capture/f'sprite_{i:06d}.bin').read_bytes()
            pal=(capture/f'palette_{i:06d}.bin').read_bytes()
            raw=(ctypes.c_uint8*1024).from_buffer_copy(snap)
            colors=(ctypes.c_uint8*768).from_buffer_copy(pal)
            frame=Frame()
            if dll.wf1989_assemble_sprite_ram(raw,1024,screen_flipped,ctypes.byref(frame)):
                raise ValueError('native 68000 record assembly rejected source RAM')
            indices=(ctypes.c_uint16*(320*240))()
            if dll.wf1989_render_sprite_indices(rom_buffer,len(rom),ctypes.byref(frame),320,240,indices,320*240):
                raise ValueError('native ROM tile renderer failed')
            pixels=(ctypes.c_uint8*(320*240*4))()
            if dll.wf1989_indices_to_rgba(indices,320,240,colors,768,pixels,len(pixels)):
                raise ValueError('native captured-palette renderer failed')
            img=Image.frombytes('RGBA',(320,240),bytes(pixels))
            img.save(out/f'frame_{i:06d}.png')
            summary.append({'frame':i,'emulated_us':audit['frames'][i]['timestamp_us'],
                'sprite_ram_sha256':audit['frames'][i]['sprite_sha256'],'palette_ram_sha256':audit['frames'][i]['palette_sha256'],
                'sprite_parts':frame.count,'image_sha256':hashlib.sha256((out/f'frame_{i:06d}.png').read_bytes()).hexdigest()})
        result={'schema':1,'source':'user supplied Basic Fun ROM and frame RAM',
            'source_rom_sha256':ROM_SHA,'capture_sha256':audit['capture_sha256'],
            'screen_flipped_manually_provided':screen_flipped,
            'fixture':fixture,'original_emulated_gameplay_confirmed':False,
            'wrestler_pose_certified':False,'native_gameplay_certified':False,'frames':summary}
        (out/'source_audit.json').write_text(json.dumps(result,indent=2)+'\n')
        return result
    except BaseException:
        import shutil
        shutil.rmtree(out,ignore_errors=True)
        raise

if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('capture');ap.add_argument('--rom',required=True);ap.add_argument('--library',required=True);ap.add_argument('--out',required=True)
    ap.add_argument('--screen-flipped',type=int,choices=(0,1),required=True)
    ap.add_argument('--fixture',action='store_true')
    a=ap.parse_args();print('frames',len(render(a.capture,a.rom,a.library,a.out,a.screen_flipped,a.fixture)['frames']))
