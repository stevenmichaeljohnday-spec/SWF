#!/usr/bin/env python3
"""Materialise original-pixel RetroMania 140x140 clips as separate, untimed rows.
This is NOT a paired-wrestler animation synchroniser or approved SWF conversion.
"""
import argparse
import ctypes
import hashlib
import json
import re
from pathlib import Path
from PIL import Image

class Pair(ctypes.Structure):
    _fields_=[('candidate',ctypes.c_uint32),('source_in_sprite',ctypes.c_uint32),('source_counterpart_sprite',ctypes.c_uint32),('source_in_frames',ctypes.c_uint32),('source_counterpart_frames',ctypes.c_uint32)]

def main():
    a=argparse.ArgumentParser()
    a.add_argument('--library',required=True); a.add_argument('--bank',required=True)
    a.add_argument('--index',required=True);a.add_argument('--manifest',required=True)
    a.add_argument('--output',required=True);a.add_argument('--actor')
    a.add_argument('--mode',choices=['all','one-per-actor'],default='all')
    a.add_argument('--columns',type=int,default=8)
    args=a.parse_args()
    if not 1<=args.columns<=16:raise SystemExit('columns must be between 1 and 16')
    lib=ctypes.CDLL(args.library)
    lib.swf506_open.argtypes=[ctypes.c_char_p,ctypes.c_char_p];lib.swf506_open.restype=ctypes.c_void_p
    lib.swf506_find.argtypes=[ctypes.c_void_p,ctypes.c_char_p,ctypes.c_char_p,ctypes.POINTER(Pair)];lib.swf506_find.restype=ctypes.c_int
    lib.swf506_frame.argtypes=[ctypes.c_void_p,ctypes.POINTER(Pair),ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p,ctypes.c_uint32];lib.swf506_frame.restype=ctypes.c_int
    lib.swf506_close.argtypes=[ctypes.c_void_p]
    ctx=lib.swf506_open(args.bank.encode(),args.index.encode())
    if not ctx:raise SystemExit('native library refused original bank/index')
    try:
        entries=json.loads(Path(args.manifest).read_text())['pairs']
        found=set();output=Path(args.output);output.mkdir(parents=True,exist_ok=True)
        catalogue=[];frames=0
        for e in entries:
            actor=e['actor']
            if args.actor and actor!=args.actor:continue
            if args.mode=='one-per-actor' and actor in found:continue
            pair=Pair()
            if not lib.swf506_find(ctx,actor.encode(),e['source_stem'].encode(),ctypes.byref(pair)):
                raise RuntimeError('missing source-name lookup: '+actor+'/'+e['source_stem'])
            assert pair.candidate==e['candidate'] and pair.source_in_frames==e['count_in'] and pair.source_counterpart_frames==e['count_other']
            inrows=(pair.source_in_frames+args.columns-1)//args.columns
            otherrows=(pair.source_counterpart_frames+args.columns-1)//args.columns
            sheet=Image.new('RGBA',(args.columns*140,(inrows+otherrows)*140))
            pixel=ctypes.create_string_buffer(140*140*4)
            sheetframes=[]
            for lane,count,row_offset in [(0,pair.source_in_frames,0),(1,pair.source_counterpart_frames,inrows)]:
                for ordinal in range(count):
                    if not lib.swf506_frame(ctx,ctypes.byref(pair),lane,ordinal,pixel,len(pixel)):
                        raise RuntimeError('frame retrieval failed')
                    rgba=pixel.raw
                    x=(ordinal%args.columns)*140;y=(row_offset+ordinal//args.columns)*140
                    sheet.paste(Image.frombytes('RGBA',(140,140),rgba),(x,y))
                    sheetframes.append({'lane':lane,'ordinal':ordinal,'x':x,'y':y,'sha256':hashlib.sha256(rgba).hexdigest()})
                    frames+=1
            name=f"{pair.candidate:04d}_{re.sub('[^A-Za-z0-9_-]','_',actor)}_{re.sub('[^A-Za-z0-9_-]','_',e['source_stem'])}.png"
            sheet.save(output/name,compress_level=3)
            catalogue.append({'file':name,'candidate':pair.candidate,'actor_group':actor,'source_stem':e['source_stem'],'frame_rows':{'source_in':inrows,'source_other':otherrows},'role_authentication':False,'timing_authentication':False,'frame_layout':sheetframes})
            found.add(actor)
        (output/'source_sheets.json').write_text(json.dumps({'format':'Original RetroMania source-pixel grids; NOT retimed or approved conversion','sheet_count':len(catalogue),'original_frames':frames,'sheets':catalogue},indent=2)+'\n')
        print(f'SWF506_ORIGINAL_SPRITE_SHEETS_PASS sheets={len(catalogue)} source_frames={frames}')
    finally:lib.swf506_close(ctx)
if __name__=='__main__':main()
