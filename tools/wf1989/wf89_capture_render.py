#!/usr/bin/env python3
"""Render authentic Technos sprite RAM snapshots with the CP423 Clang compositor.

Never infer actor ownership from raw tile ROMs. Input memory snapshots, not a
sprite montage, are required. Outputs preserve transparent sprite background.
"""
from __future__ import annotations
import argparse
import ctypes
import hashlib
import json
from pathlib import Path
import numpy as np
from PIL import Image

PIXELS=16*16
TILES=16384
RAM_BYTES=0x400
PALETTE_BYTES=0x300
WIDTH,HEIGHT=256,240

class DrawStats(ctypes.Structure):
    _fields_=[('packets',ctypes.c_uint32),('enabled',ctypes.c_uint32),
              ('tiles_drawn',ctypes.c_uint32),('pixels_drawn',ctypes.c_uint32)]
class Sprite(ctypes.Structure):
    _fields_=[('tile',ctypes.c_uint16),('bank',ctypes.c_uint8),
              ('flipx',ctypes.c_uint8),('flipy',ctypes.c_uint8),
              ('chain',ctypes.c_uint8),('enabled',ctypes.c_uint8),
              ('x',ctypes.c_int),('y',ctypes.c_int)]

def digest(p:Path)->str:
    return hashlib.sha256(p.read_bytes()).hexdigest()

def load_memory(path:Path,size:int,endian:str)->np.ndarray:
    raw=path.read_bytes()
    if len(raw)!=size:
        raise ValueError(f'{path.name} must be exactly {size} bytes; received {len(raw)}')
    arr=np.frombuffer(raw,dtype=('>u2' if endian=='big' else '<u2'))
    return np.ascontiguousarray(arr,dtype=np.uint16)

def load_tilebank(path:Path)->np.ndarray:
    with np.load(path,allow_pickle=False) as source:
        if 'tiles' not in source:raise ValueError('tile archive lacks `tiles` array')
        tiles=source['tiles']
    if tiles.shape!=(TILES,16,16) or tiles.dtype!=np.uint8 or np.any(tiles>15):
        raise ValueError('tile array must be 16384 x 16 x 16 uint8 4bpp indexes')
    return np.ascontiguousarray(tiles)

def render(tiles_path:Path,ram_path:Path,palette_path:Path,lib_path:Path,
           out:Path,word_order:str='big',flip_screen:bool=False)->dict:
    tiles=load_tilebank(tiles_path)
    ram=load_memory(ram_path,RAM_BYTES,word_order)
    palette=load_memory(palette_path,PALETTE_BYTES,word_order)
    rgba=np.zeros((HEIGHT,WIDTH,4),dtype=np.uint8)
    lib=ctypes.CDLL(str(lib_path.resolve()))
    u16=ctypes.POINTER(ctypes.c_uint16)
    u8=ctypes.POINTER(ctypes.c_uint8)
    lib.wf89_render_sprites.argtypes=(u16,ctypes.c_size_t,u16,ctypes.c_size_t,
        u8,ctypes.c_size_t,ctypes.c_int,u8,ctypes.c_uint,ctypes.c_uint,
        ctypes.POINTER(DrawStats))
    lib.wf89_render_sprites.restype=ctypes.c_int
    lib.wf89_sprite_decode.argtypes=(u16,ctypes.c_int,ctypes.POINTER(Sprite))
    lib.wf89_sprite_decode.restype=ctypes.c_int
    stats=DrawStats()
    result=lib.wf89_render_sprites(ram.ctypes.data_as(u16),len(ram),
        palette.ctypes.data_as(u16),len(palette),
        tiles.ctypes.data_as(u8),TILES,int(flip_screen),
        rgba.ctypes.data_as(u8),WIDTH,HEIGHT,ctypes.byref(stats))
    if result!=0:raise ValueError(f'native sprite renderer rejected snapshot: {result}')
    packets=[]
    for start in range(0,len(ram)-4,5):
        obj=Sprite()
        if lib.wf89_sprite_decode(ram[start:start+5].ctypes.data_as(u16),
                                  int(flip_screen),ctypes.byref(obj))!=0:
            raise RuntimeError('C decoder rejected packet')
        if obj.enabled:
            packets.append({'record_index':start//5,'sprite_tile_id':obj.tile,
                            'colour_bank':obj.bank,'chain_tiles':obj.chain,
                            'flip_x':bool(obj.flipx),'flip_y':bool(obj.flipy),
                            'screen_x':obj.x,'screen_y':obj.y})
    out.mkdir(parents=True,exist_ok=True)
    image=out/'reconstructed_sprites_only.png'
    Image.fromarray(rgba,'RGBA').save(image)
    report={'source':'WWF Superstars 1989 Technos RAM snapshot + ROM sprite bitplanes',
            'renderer':'Clang CP423 5-word sprite packet / xBGR444 palette contract',
            'canvas':[WIDTH,HEIGHT],'image':'reconstructed_sprites_only.png',
            'source_tile_archive_sha256':digest(tiles_path),
            'sprite_ram_snapshot_sha256':digest(ram_path),
            'palette_ram_snapshot_sha256':digest(palette_path),
            'byte_order':word_order,'flip_screen':bool(flip_screen),
            'sprite_records':stats.packets,'enabled_sprites':stats.enabled,
            'tiles_drawn':stats.tiles_drawn,'pixels_drawn':stats.pixels_drawn,
            'packets':packets,
            'source_of_snapshot':'user_provided_not_independently_authenticated',
            'wrestler_ownership':'unassigned','animation_timing':'unassigned',
            'native_collision_geometry':'unmeasured',
            'select_player_and_hud':'not_yet_reconstructed',
            'native_playable_wrestlers_added':0}
    (out/'frame_manifest.json').write_text(json.dumps(report,indent=2)+'\n')
    return report

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for flag in ('tiles','ram','palette','lib','out'):
        p.add_argument('--'+flag,required=True,type=Path)
    p.add_argument('--word-order',choices=('big','little'),default='big')
    p.add_argument('--flip-screen',action='store_true')
    args=p.parse_args()
    report=render(args.tiles,args.ram,args.palette,args.lib,args.out,
                  args.word_order,args.flip_screen)
    print(json.dumps({k:v for k,v in report.items() if k!='packets'},indent=2))
if __name__=='__main__':main()
