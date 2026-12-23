#!/usr/bin/env python3
"""Private ROM -> native C 68000 assembly -> original indexed pixels lab.
The RAM records are SYNTHETIC. Image is never called an authentic pose.
"""
import ctypes,hashlib,json,sys,zipfile,random
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
sys.path.insert(0,str(Path(__file__).resolve().parent))
from wf1989_sprite_trace import Frame

ROM_ZIP_SHA='93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6'
NAMES=('c951.114','24j4-0.115','24j5-0.116','c950.117','24j2-0.118','24j3-0.119')

def main(archive,library,destination):
    ap=Path(archive)
    if hashlib.sha256(ap.read_bytes()).hexdigest()!=ROM_ZIP_SHA:raise ValueError('incorrect source ROM')
    with zipfile.ZipFile(ap) as z:raw=b''.join(z.read(n) for n in NAMES)
    if len(raw)!=0x200000:raise ValueError('unexpected gfx region')
    lib=ctypes.CDLL(str(Path(library).resolve()))
    lib.wf1989_assemble_sprite_ram.argtypes=[ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.c_int,ctypes.POINTER(Frame)]
    lib.wf1989_assemble_sprite_ram.restype=ctypes.c_int
    lib.wf1989_render_sprite_indices.argtypes=[ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t,ctypes.POINTER(Frame),ctypes.c_uint32,ctypes.c_uint32,ctypes.POINTER(ctypes.c_uint16),ctypes.c_size_t]
    lib.wf1989_render_sprite_indices.restype=ctypes.c_int
    # Fixed, clearly synthetic registers, made to exercise 2-tile chains,
    # colour bank selection, position and transparency. No wrestlers assigned.
    spr=bytearray(1024)
    tile_ids=[0,2,4,6,8,10,12,14,480,482,484,486,488,490,492,494,
              960,962,964,966,968,970,972,974]
    for i,tile in enumerate(tile_ids):
        x=12+(i%8)*37;y=63+(i//8)*57
        sx=(256-(x+16))&511;sy=(256-(y+16))&511
        w1=((i%16)<<4)|3|(8 if sx>=256 else 0)|(4 if sy>=256 else 0)
        w2=(tile>>8)&63;w3=tile&255
        vals=(sy&255,w1,w2,w3,sx&255)
        for k,v in enumerate(vals):spr[10*i+2*k:10*i+2*k+2]=v.to_bytes(2,'big')
    rbuf=(ctypes.c_uint8*1024).from_buffer_copy(spr)
    frame=Frame();rc=lib.wf1989_assemble_sprite_ram(rbuf,1024,0,ctypes.byref(frame))
    if rc or frame.count!=len(tile_ids)*2:raise ValueError('native assembly failed')
    width,height=320,240
    pixels=(ctypes.c_uint16*(width*height))()
    rom=(ctypes.c_uint8*len(raw)).from_buffer_copy(raw)
    rc=lib.wf1989_render_sprite_indices(rom,len(raw),ctypes.byref(frame),width,height,pixels,width*height)
    if rc:raise ValueError('native ROM renderer failed')
    # Diagnostic palette ONLY; original xBGR444 palette RAM not yet captured.
    rgb=bytearray(width*height*3)
    for i,v in enumerate(pixels):
        if v==65535:colour=(35,39,48)
        else:
            bank=(v-128)//16;pen=(v-128)%16
            c=pen*16
            colour=(c,c,c) # grayscale avoids pretending original palette RGB
        rgb[i*3:i*3+3]=bytes(colour)
    image=Image.frombytes('RGB',(width,height),bytes(rgb))
    d=ImageDraw.Draw(image)
    d.rectangle([1,2,318,24],fill=(18,20,26))
    d.text((8,7),'CP454 / RAW ROM + TEST RAM',fill=(237,238,241))
    d.rectangle([1,214,318,238],fill=(18,20,26))
    d.text((8,221),'NOT ORIGINAL MATCH / NOT A WRESTLER POSE',fill=(237,238,241))
    path=Path(destination);image.resize((960,720),Image.Resampling.NEAREST).save(path)
    summary={'source_rom_sha256':ROM_ZIP_SHA,'image_sha256':hashlib.sha256(path.read_bytes()).hexdigest(),
     'source_tiles_used':len(tile_ids)*2,'sprite_ram_records':len(tile_ids),
     'sprite_ram_fixture':'synthetic_test_only','palette':'diagnostic_grayscale',
     'authentic_wrestler_pose':False,'animation_timing_recovered':False,'native_renderer':'clang C11'}
    path.with_suffix('.json').write_text(json.dumps(summary,indent=2))
    print(json.dumps(summary,indent=2))

if __name__=='__main__':main(*sys.argv[1:])
