#!/usr/bin/env python3
"""Run Genesis Plus GX libretro core headlessly to test original VDP capture.
Without a ROM path uses a self-generated tiny original test cartridge.
No WWE graphics, BIOS or commercial ROMs are bundled.
Usage: python3 probe_libretro_headless.py core.so output_dir [game.cue]
"""
import ctypes as C
import os
import struct
import sys
from pathlib import Path

class GameInfo(C.Structure):
    _fields_=[("path",C.c_char_p),("data",C.c_void_p),("size",C.c_size_t),("meta",C.c_char_p)]
ENV=C.CFUNCTYPE(C.c_bool,C.c_uint,C.c_void_p)
VIDEO=C.CFUNCTYPE(None,C.c_void_p,C.c_uint,C.c_uint,C.c_size_t)
SAMPLE=C.CFUNCTYPE(None,C.c_int16,C.c_int16)
BATCH=C.CFUNCTYPE(C.c_size_t,C.c_void_p,C.c_size_t)
POLL=C.CFUNCTYPE(None)
STATE=C.CFUNCTYPE(C.c_int16,C.c_uint,C.c_uint,C.c_uint,C.c_uint)
def synthetic_idle_rom(path):
    r=bytearray(0x10000)
    r[0:4]=struct.pack(">I",0xff0000)
    r[4:8]=struct.pack(">I",0x200)
    r[0x100:0x110]=b"SEGA MEGA DRIVE "
    r[0x110:0x120]=b"SEGACD RESEARCH  "
    r[0x180:0x18e]=b"GM 00000000-00"
    r[0x1f0:0x1f3]=b"U  "
    r[0x200:0x202]=bytes((0x60,0xfe))
    path.write_bytes(r)
def run(core_path,output_dir,rom_path=None,frames=5):
    output_dir.mkdir(parents=True,exist_ok=True)
    bios_dir=output_dir/"system";bios_dir.mkdir(exist_ok=True)
    if rom_path is None:
        rom_path=output_dir/"fixture.bin"
        synthetic_idle_rom(rom_path)
    os.environ["RAGE_VDP_CAPTURE_DIR"]=str(output_dir)
    os.environ["RAGE_VDP_FIRST_FRAME"]="1"
    os.environ["RAGE_VDP_INTERVAL"]="1"
    lib=C.CDLL(str(core_path))
    @ENV
    def environment(cmd,data):
        if cmd in (9,31,30):
            C.cast(data,C.POINTER(C.c_char_p))[0]=str(bios_dir).encode()
            return True
        if cmd==10:return True
        if cmd==15:return False
        if cmd==52:
            C.cast(data,C.POINTER(C.c_uint))[0]=1
            return True
        if cmd==18:return True
        if cmd==17:
            C.cast(data,C.POINTER(C.c_bool))[0]=False
            return True
        return False
    callbacks=(environment,VIDEO(lambda *_:None),SAMPLE(lambda *_:None),
               BATCH(lambda _,n:n),POLL(lambda:None),STATE(lambda *_:0))
    names=("retro_set_environment","retro_set_video_refresh",
           "retro_set_audio_sample","retro_set_audio_sample_batch",
           "retro_set_input_poll","retro_set_input_state")
    for name,cb in zip(names,callbacks):
        fn=getattr(lib,name);fn.argtypes=[type(cb)];fn.restype=None
        fn(cb)
    lib.retro_init.argtypes=[];lib.retro_init.restype=None
    lib.retro_load_game.argtypes=[C.POINTER(GameInfo)];lib.retro_load_game.restype=C.c_bool
    lib.retro_run.argtypes=[];lib.retro_run.restype=None
    lib.retro_unload_game.argtypes=[];lib.retro_unload_game.restype=None
    lib.retro_deinit.argtypes=[];lib.retro_deinit.restype=None
    lib.retro_init()
    info=GameInfo(path=str(rom_path).encode(),data=None,size=0,meta=None)
    okay=bool(lib.retro_load_game(C.byref(info)))
    print("loaded_game:",okay,flush=True)
    if okay:
        for frame in range(frames):
            lib.retro_run()
            print("frame",frame+1,flush=True)
        lib.retro_unload_game()
    lib.retro_deinit()
    return okay
if __name__=="__main__":
    core=Path(sys.argv[1]).resolve()
    out=Path(sys.argv[2]).resolve()
    rom=Path(sys.argv[3]).resolve() if len(sys.argv)>3 else None
    sys.exit(0 if run(core,out,rom) else 1)
