#!/usr/bin/env python3
"""CP508: source-order, native-RGBA nearest-neighbour art stage using approved 25 body geometries.
Original source stays external and immutable. Validates every original frame SHA before conversion.
Does NOT invent paired roles, source timing, or game runtime assets.
"""
import argparse,ctypes,csv,hashlib,json,sys
from pathlib import Path
from PIL import Image,ImageDraw

SIZE=140
CANVAS=224
COLS=8
class Layout(ctypes.Structure):
    _fields_=[('source_w',ctypes.c_uint32),('source_h',ctypes.c_uint32),('canvas_w',ctypes.c_uint32),('canvas_h',ctypes.c_uint32),('scale_x_q16',ctypes.c_uint32),('scale_y_q16',ctypes.c_uint32),('source_pivot_x',ctypes.c_int32),('source_pivot_y',ctypes.c_int32),('canvas_pivot_x',ctypes.c_int32),('canvas_pivot_y',ctypes.c_int32)]

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--source',required=True)
    ap.add_argument('--geometry',required=True)
    ap.add_argument('--library',required=True)
    ap.add_argument('--output',required=True)
    ap.add_argument('--limit',type=int,default=0)
    args=ap.parse_args()
    source_dir=Path(args.source);dest=Path(args.output);dest.mkdir(parents=True,exist_ok=True)
    reference=json.loads((source_dir/'source_sheets.json').read_text())
    profile={r['group']:r for r in csv.DictReader(Path(args.geometry).open())}
    assert len(profile)==25
    lib=ctypes.CDLL(args.library);fn=lib.swf508_transform_rgba
    fn.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p,ctypes.c_size_t,ctypes.POINTER(Layout)];fn.restype=ctypes.c_int
    manifest=[];frames=0;examples=[];bad_original=0;clipped=0
    by_group={}
    for row in profile.values():
        sx=round(int(row['target_width'])/int(row['source_width'])*65536)
        sy=round(int(row['target_height'])/int(row['source_height'])*65536)
        by_group[row['group']]={'x_q16':sx,'y_q16':sy,'source_visible_dimensions':[int(row['source_width']),int(row['source_height'])],'approved_target_dimensions':[int(row['target_width']),int(row['target_height'])],'build_profile':row['build_profile'],'billed_measurements_provisional':[int(row['provisional_inches']),int(row['provisional_lb'])]}
    entries=reference['sheets'][:args.limit or None]
    for idx,sheet in enumerate(entries):
        group=sheet['actor_group'];assert group in by_group,(group,sheet['file'])
        src=Image.open(source_dir/sheet['file']).convert('RGBA')
        rows=src.height//SIZE
        out=Image.new('RGBA',(COLS*CANVAS,rows*CANVAS))
        meta=[]; sx=by_group[group]['x_q16'];sy=by_group[group]['y_q16']
        cfg=Layout(SIZE,SIZE,CANVAS,CANVAS,sx,sy,60,124,112,180)
        buffer=ctypes.create_string_buffer(CANVAS*CANVAS*4)
        for frame in sheet['frame_layout']:
            xx,yy=frame['x'],frame['y'];crop=src.crop((xx,yy,xx+SIZE,yy+SIZE));raw=crop.tobytes()
            digest=hashlib.sha256(raw).hexdigest()
            if digest!=frame['sha256']:
                bad_original+=1;raise RuntimeError('CP506 source frame hash mismatch '+sheet['file']+' '+str(frame))
            ok=fn(raw,len(raw),buffer,len(buffer),ctypes.byref(cfg))
            if not ok:raise RuntimeError('native converter failed '+sheet['file'])
            img=Image.frombytes('RGBA',(CANVAS,CANVAS),buffer.raw)
            bbox=img.getchannel('A').getbbox()
            if bbox is not None and (bbox[0]==0 or bbox[1]==0 or bbox[2]==CANVAS or bbox[3]==CANVAS):clipped+=1
            x=(xx//SIZE)*CANVAS;y=(yy//SIZE)*CANVAS
            out.paste(img,(x,y));frames+=1
            meta.append({'lane':frame['lane'],'ordinal':frame['ordinal'],'x':x,'y':y,'original_rgba_sha256':digest,'visible_bbox':bbox})
            if len(examples)<50 and len(examples)%2==0 and frame['lane']==1:
                examples.append((group,img.copy()))
        out_file=dest/sheet['file'];out.save(out_file,compress_level=2)
        manifest.append({'file':sheet['file'],'source_candidate':sheet['candidate'],'actor_group':group,'source_stem':sheet['source_stem'],'width':out.width,'height':out.height,'original_frame_order':True,'lane_roles_verified':False,'original_animation_timing_verified':False,'scale_x_q16':sx,'scale_y_q16':sy,'frames':meta})
        if (idx+1)%100==0:print('SWF508_SHEETS',idx+1,'FRAMES',frames,flush=True)
    report={'status':'APPROVED_STANDING_PHYSICAL_GEOMETRY_PROPAGATED_TO_SOURCE_SEQUENCE_CANDIDATES','approved_build_geometry':True,'original_palette':'unchanged','source_timing':'not recovered','paired_wrestler_synchronization':'not certified','runtime_playable_integration':False,'source_art_immutable':True,'sheet_count':len(manifest),'source_frame_count':frames,'original_source_hash_mismatches':bad_original,'edge_touching_output_frames_review':clipped,'per_group':by_group}
    (dest/'approved_geometry_source_order_manifest.json').write_text(json.dumps(manifest,separators=(',',':'))+'\n')
    (dest.parent/'approved_geometry_conversion_report.json').write_text(json.dumps(report,indent=2)+'\n')
    print('SWF508_APPROVED_GEOMETRY_CONVERSION_PASS',len(manifest),'sheets',frames,'frames','edge_touching',clipped)
if __name__=='__main__':main()
