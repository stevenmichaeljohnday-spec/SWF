#!/usr/bin/env python3
"""Run Genesis Plus GX libretro core headlessly to test original VDP capture.
Without a ROM path uses a self-generated tiny original test cartridge.
No WWE graphics, BIOS or commercial ROMs are bundled.
Usage: python3 probe_libretro_headless.py core.so output_dir [game.cue]
"""
import argparse
import json
import ctypes as C
import os
import struct
import sys
from PIL import Image
import numpy as np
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
BUTTONS={"B":0,"Y":1,"SELECT":2,"START":3,"UP":4,"DOWN":5,"LEFT":6,"RIGHT":7,"A":8,"X":9,"L":10,"R":11}

def read_input_schedule(path):
    if path is None:return []
    values=json.loads(Path(path).read_text())
    if not isinstance(values,list):raise ValueError("Expected JSON list of input events")
    result=[]
    for event in values:
        begin=int(event["start"]);end=int(event["end"])
        if begin<1 or end<=begin:raise ValueError("Input frames must be 1-based [start,end)")
        names=event["buttons"]
        if not isinstance(names,list) or any(b not in BUTTONS for b in names):
            raise ValueError("Unknown controller button")
        result.append((begin,end,{BUTTONS[b] for b in names}))
    return result

def run(core_path,output_dir,rom_path=None,frames=5,schedule=None,capture_interval=60,screen_interval=120,quiet=False):
    output_dir.mkdir(parents=True,exist_ok=True)
    bios_dir=output_dir/"system";bios_dir.mkdir(exist_ok=True)
    if rom_path is None:
        rom_path=output_dir/"fixture.bin"
        synthetic_idle_rom(rom_path)
    os.environ["RAGE_VDP_CAPTURE_DIR"]=str(output_dir)
    os.environ["RAGE_VDP_FIRST_FRAME"]="1"
    os.environ["RAGE_VDP_INTERVAL"]=str(capture_interval)
    lib=C.CDLL(str(core_path))
    active=set()
    schedule=schedule or []
    frame_index=[0]
    video_info={'pixel_format':0,'frames':0,'input_reads':0}
    @VIDEO
    def video_refresh(data,width,height,pitch):
        video_info['frames']+=1
        idx=frame_index[0]
        if not idx or not data or not screen_interval or idx%screen_interval:
            return
        if width<1 or height<1 or pitch<width*2:return
        rows=np.frombuffer(C.string_at(data,height*pitch),dtype=np.uint8).reshape(height,pitch)
        if video_info['pixel_format']==1:
            rgba=rows[:,:width*4].copy().view('<u4').reshape(height,width)
            rgb=np.stack(((rgba>>16)&255,(rgba>>8)&255,rgba&255),axis=-1).astype(np.uint8)
        else:
            v=rows[:,:width*2].copy().view('<u2').reshape(height,width)
            if video_info['pixel_format']==2:
                rgb=np.stack((((v>>11)&31)*255//31,((v>>5)&63)*255//63,(v&31)*255//31),axis=-1).astype(np.uint8)
            else:
                rgb=np.stack((((v>>10)&31)*255//31,((v>>5)&31)*255//31,(v&31)*255//31),axis=-1).astype(np.uint8)
        Image.fromarray(rgb,'RGB').save(output_dir/f'screen_{idx:08d}.png')
    @ENV
    def environment(cmd,data):
        if cmd in (9,31,30):
            C.cast(data,C.POINTER(C.c_char_p))[0]=str(bios_dir).encode()
            return True
        if cmd==10:
            video_info['pixel_format']=C.cast(data,C.POINTER(C.c_int))[0]
            return video_info['pixel_format'] in (0,1,2)
        if cmd==(51|0x10000):return True  # GET_INPUT_BITMASKS
        if cmd==15:return False
        if cmd==52:
            C.cast(data,C.POINTER(C.c_uint))[0]=1
            return True
        if cmd==18:return True
        if cmd==17:
            C.cast(data,C.POINTER(C.c_bool))[0]=False
            return True
        return False
    @STATE
    def input_state(port,device,index,button):
        if port!=0 or device!=1 or index!=0:return 0
        if active:video_info['input_reads']+=1
        if button==256:return sum(1<<b for b in active)
        return int(button in active)
    callbacks=(environment,video_refresh,SAMPLE(lambda *_:None),
               BATCH(lambda _,n:n),POLL(lambda:None),input_state)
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
        lib.retro_set_controller_port_device.argtypes=[C.c_uint,C.c_uint]
        lib.retro_set_controller_port_device(0,1)
        for frame in range(1,frames+1):
            active.clear()
            for begin,end,keys in schedule:
                if begin<=frame<end:active.update(keys)
            frame_index[0]=frame
            lib.retro_run()
            if not quiet and (frame<=5 or frame%120==0 or frame==frames):print("frame",frame,flush=True)
        print("active_frame_input_reads:",video_info['input_reads'],flush=True)
        lib.retro_unload_game()
    lib.retro_deinit()
    return okay
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("core",type=Path)
    p.add_argument("output",type=Path)
    p.add_argument("rom",type=Path,nargs="?")
    p.add_argument("--frames",type=int,default=5)
    p.add_argument("--input-script",type=Path)
    p.add_argument("--capture-every",type=int,default=60)
    p.add_argument("--screen-every",type=int,default=120)
    p.add_argument("--quiet",action="store_true")
    args=p.parse_args()
    if args.frames<1 or args.frames>200000:p.error("frames must be 1..200000")
    schedule=read_input_schedule(args.input_script)
    sys.exit(0 if run(args.core.resolve(),args.output.resolve(),
                      args.rom.resolve() if args.rom else None,
                      args.frames,schedule,args.capture_every,args.screen_every,args.quiet) else 1)
