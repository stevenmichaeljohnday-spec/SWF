#!/usr/bin/env python3
"""CP504 original-pixel frame-ordinal geometry audit; NO time/role/sync inference.

All derived signals are measured at original source frame ordinals, *not* real-time
positions.  Bounding-box centers are a presentation QA signal, not body physics.
"""
import argparse,collections,csv,gzip,hashlib,json,math
from pathlib import Path

def rows(path):
    opener=gzip.open if str(path).endswith('.gz') else open
    with opener(path,'rt',newline='') as f:
        yield from csv.DictReader(f)

def bbox(f):
    return tuple(int(f[k]) for k in ('visible_bbox_x0','visible_bbox_y0','visible_bbox_x1','visible_bbox_y1'))

def center(box):
    x,y,r,b=box
    return ((x+r)/2,(y+b)/2)

def intersection_over_union(a,b):
    left=max(a[0],b[0]);top=max(a[1],b[1]);right=min(a[2],b[2]);bottom=min(a[3],b[3]); inter=max(0,right-left)*max(0,bottom-top)
    aa=(a[2]-a[0])*(a[3]-a[1]);bb=(b[2]-b[0])*(b[3]-b[1]);den=aa+bb-inter
    return inter/den if den else 0

def measure_sequence(frames, idx, role):
    assert frames
    frames=sorted(frames,key=lambda x:int(x['ordinal']))
    assert [int(f['ordinal']) for f in frames]==list(range(len(frames)))
    assert len({f['sprite_id'] for f in frames})==1
    measured=[];last=None;jumps=0;holds=0;blanks=0;touches=0;motion=0;zerooverlap=0;maxjump=0.0
    for f in frames:
        bb=bbox(f);blank=int(f['source_pixel_blank']);hold=int(f['pixel_holds_previous_frame']);ordinal=int(f['ordinal'])
        assert int(f['confirmed_real_source_pixels'])==1
        assert len(f['rgba_canvas_sha256'])==64 and all(ch in '0123456789abcdef' for ch in f['rgba_canvas_sha256'])
        assert blank in (0,1) and hold in (0,1)
        assert int(f['nontransparent_pixels'])>=0 and int(f['opaque_pixels'])<=int(f['nontransparent_pixels'])<=19600
        if blank:assert bb==(-1,-1,-1,-1) and int(f['nontransparent_pixels'])==0
        else:
            x,y,r,b=bb;assert 0<=x<r<=140 and 0<=y<b<=140
        # CP503 pixel holds should agree with content hash over the sequence.
        assert hold == int(last is not None and f['rgba_canvas_sha256']==last['rgba_canvas_sha256'])
        edge=int(not blank and (bb[0]==0 or bb[1]==0 or bb[2]==140 or bb[3]==140))
        displacement=0; overlap_ppm=-1
        if last is not None and not blank and not int(last['source_pixel_blank']):
            c1=center(bb);c0=center(bbox(last));d=math.hypot(c1[0]-c0[0],c1[1]-c0[1]);displacement=int(math.floor(d*1000+0.5));motion+=displacement;maxjump=max(maxjump,d)
            overlap_ppm=int(math.floor(intersection_over_union(bb,bbox(last))*1_000_000+0.5))
            if overlap_ppm==0:zerooverlap+=1
            if d>=35:jumps+=1  # review threshold in source canvas pixels, not error/certification
        measured.append({'candidate_index':idx,'stream':role,'sprite_id':f['sprite_id'],'ordinal':ordinal,'source_pixel_sha256':f['rgba_canvas_sha256'],'blank':blank,'held_from_previous':hold,'bounds_x0':bb[0],'bounds_y0':bb[1],'bounds_x1':bb[2],'bounds_y1':bb[3],'edge_touch':edge,'bbox_center_jump_millipixels':displacement,'bbox_iou_ppm':overlap_ppm,'original_alpha_pixels':int(f['nontransparent_pixels']),'geometry_review_jump_35px':int(displacement>=35000)})
        last=f;blanks+=blank;holds+=hold;touches+=edge
    return measured,{'frames':len(frames),'blank':blanks,'held':holds,'edge':touches,'jumps35':jumps,'no_overlap':zerooverlap,'motion_millipixels':motion,'maximum_jump_millipixels':int(math.floor(maxjump*1000+0.5))}

def build(candidates,source_frames):
    by=collections.defaultdict(list)
    for f in source_frames:
        idx=int(f['candidate_index']);role=f['role_name_hint'];assert role in ('in','counterpart')
        by[(idx,role)].append(f)
    out=[];frames=[];covered=set()
    for expected,c in enumerate(candidates):
        assert int(c['candidate_index'])==expected
        assert c['role_confirmed_from_animation']=='false' and c['frame_timing_synchronised']=='false' and c['cross_wrestler_pair_confirmed']=='false'
        idx=expected; streams={}
        for role,idkey,countkey in [('in','recipient_sprite_id','recipient_frames'),('counterpart','performer_sprite_id','performer_frames')]:
            key=(idx,role);covered.add(key);seq=by[key]
            assert len(seq)==int(c[countkey])
            assert len({int(f['sprite_id']) for f in seq})==1 and int(seq[0]['sprite_id'])==int(c[idkey])
            sampled,stats=measure_sequence(seq,idx,role);frames.extend(sampled);streams[role]=stats
        a,b=streams['in'],streams['counterpart'];n=a['frames']+b['frames']
        flags=[]
        if a['frames']!=b['frames']:flags.append('unequal_frame_count')
        if a['blank']+b['blank']:flags.append('transparent_frame')
        if a['held']+b['held']:flags.append('repeated_source_frame')
        if a['jumps35']+b['jumps35']:flags.append('bbox_center_jump_review')
        if a['edge']+b['edge']:flags.append('edge_touch_review')
        if a['no_overlap']+b['no_overlap']:flags.append('nonoverlapping_consecutive_bbox')
        out.append({'candidate_index':idx,'actor_group':c['actor_group'],'move_stem':c['move_stem'],'in_sprite_id':c['recipient_sprite_id'],'counterpart_sprite_id':c['performer_sprite_id'],'in_frames':a['frames'],'counterpart_frames':b['frames'],'total_frames':n,'in_blank':a['blank'],'counterpart_blank':b['blank'],'in_held':a['held'],'counterpart_held':b['held'],'in_edge_touches':a['edge'],'counterpart_edge_touches':b['edge'],'in_bbox_jumps35':a['jumps35'],'counterpart_bbox_jumps35':b['jumps35'],'in_nonoverlap':a['no_overlap'],'counterpart_nonoverlap':b['no_overlap'],'in_max_bbox_center_jump_millipixels':a['maximum_jump_millipixels'],'counterpart_max_bbox_center_jump_millipixels':b['maximum_jump_millipixels'],'qa_flags':';'.join(flags),'source_pixels_verified':1,'move_roles_verified':0,'animation_timing_verified':0,'pair_synchronisation_verified':0})
    assert len(covered)==len(by)
    return out,frames

def write_csv(path,records):
    with path.open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(records[0]));w.writeheader();w.writerows(records)

def main():
    p=argparse.ArgumentParser();p.add_argument('--candidates',required=True,type=Path);p.add_argument('--frames',required=True,type=Path);p.add_argument('--cp503-report',required=True,type=Path);p.add_argument('--out',required=True,type=Path);a=p.parse_args();a.out.mkdir(parents=True,exist_ok=True)
    source_candidates=list(rows(a.candidates));source_frames=list(rows(a.frames));upstream=json.loads(a.cp503_report.read_text());assert len(source_candidates)==upstream['candidate_count']==846 and len(source_frames)==upstream['source_frame_records']==11541
    assert hashlib.sha256(a.candidates.read_bytes()).hexdigest()==upstream['input_candidates_sha256']
    csv_data=gzip.decompress(a.frames.read_bytes()) if str(a.frames).endswith('.gz') else a.frames.read_bytes();assert hashlib.sha256(csv_data).hexdigest()==upstream['source_pixel_evidence_sha256']
    candidates,geometry=build(source_candidates,source_frames);assert len(geometry)==11541
    write_csv(a.out/'candidate_motion_qa.csv',candidates);write_csv(a.out/'source_ordinal_geometry.csv',geometry)
    with (a.out/'motion_qa_native.tsv').open('w') as f:
        for c in candidates:
            keys=('candidate_index','in_sprite_id','counterpart_sprite_id','in_frames','counterpart_frames','in_blank','counterpart_blank','in_held','counterpart_held','in_edge_touches','counterpart_edge_touches','in_bbox_jumps35','counterpart_bbox_jumps35','source_pixels_verified','move_roles_verified','animation_timing_verified','pair_synchronisation_verified')
            f.write('\t'.join(str(c[k]) for k in keys)+'\n')
    report={'candidate_count':len(candidates),'source_frames':len(geometry),'actor_groups':len({x['actor_group'] for x in candidates}),'move_name_stems':len({x['move_stem'] for x in candidates}),'frames_blank':sum(x['blank'] for x in geometry),'adjacent_source_frame_holds':sum(x['held_from_previous'] for x in geometry),'source_frames_touching_canvas_edge':sum(x['edge_touch'] for x in geometry),'bbox_jumps35px':sum(x['geometry_review_jump_35px'] for x in geometry),'nonoverlapping_consecutive_bbox':sum(x['bbox_iou_ppm']==0 for x in geometry),'unequal_frame_count_candidates':sum(int(x['in_frames']!=x['counterpart_frames']) for x in candidates),'candidates_without_any_qa_flags':sum(not x['qa_flags'] for x in candidates),'candidates_with_blank_frames':sum('transparent_frame' in x['qa_flags'] for x in candidates),'candidates_with_large_bbox_jumps':sum('bbox_center_jump_review' in x['qa_flags'] for x in candidates),'source_name_only_move_candidates':len(candidates),'role_authentication':0,'timing_authentication':0,'pair_synchronisation_authentication':0,'cp503_frame_csv_sha256':upstream['source_pixel_evidence_sha256'],'original_candidates_sha256':upstream['input_candidates_sha256']}
    for name in ('candidate_motion_qa.csv','source_ordinal_geometry.csv','motion_qa_native.tsv'):
        report[name+'_sha256']=hashlib.sha256((a.out/name).read_bytes()).hexdigest()
    (a.out/'report.json').write_text(json.dumps(report,indent=2,sort_keys=True)+'\n')
    print(json.dumps(report,sort_keys=True))
if __name__=='__main__':main()
