#!/usr/bin/env python3
"""CP462 read-only original Hogan palette-to-source-bank identification audit.

Matches the *original A-side input colours* of the approved Treatment D recipe,
not the approved D output colours. Never authorises D remapping or gameplay.
"""
from pathlib import Path
import argparse,json,re

SOURCE_ROM='93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6'
PALETTE_RE=re.compile(r'static\s+const\s+wf1989_color_pair\s+hogan_palette\[\]\s*=\s*\{(.*?)\};',re.S)
PAIR_RE=re.compile(r'\{\s*0x([0-9a-fA-F]{8})u\s*,\s*0x([0-9a-fA-F]{8})u\s*\}')

def audit(header_path:Path,report_path:Path)->dict:
    header=header_path.read_text();report=json.loads(report_path.read_text())
    match=PALETTE_RE.search(header)
    if not match:raise ValueError('canonical Treatment D Hogan recipe missing')
    pairs=PAIR_RE.findall(match.group(1))
    if len(pairs)!=13:raise ValueError('Hogan palette recipe changed from CP447 reference')
    source={('#'+a[:6]).upper() for a,_ in pairs}
    if len(source)!=13:raise ValueError('Hogan palette recipe source keys are duplicated')
    if report.get('schema')!='swf_cp461_source_timeline_v1' or report.get('source_rom_sha256')!=SOURCE_ROM or report.get('source_frame_count')!=600:
        raise ValueError('expected genuine CP460/461 source metadata')
    banks=report.get('source_palette_banks')
    if not isinstance(banks,list) or len(banks)!=16:raise ValueError('expected 16 hardware banks')
    perfect=[];overlap=[]
    for i,bank in enumerate(banks):
        if bank.get('bank')!=i or len(bank.get('source_palette_rgb',[]))!=16:
            raise ValueError('incomplete bank colour evidence')
        colors=set(x.upper() for x in bank['source_palette_rgb'])
        overlap.append({'bank':i,'shared_unique_source_colors':len(colors & source),'captured_unique_colors':len(colors)})
        if colors==source:perfect.append(i)
    if perfect!=[0]:raise ValueError('Hogan source palette is not uniquely captured in bank 0')
    seq=report['bank_relative_pose_sequences'][0]
    if seq['palette_bank']!=0 or seq['distinct_relative_geometry_states']!=29 or seq['relative_geometry_transitions']!=36:
        raise ValueError('Hogan source pose record evidence differs')
    return {'schema':'swf_cp462_hogan_capture_specific_palette_match_v1',
      'source_rom_sha256':SOURCE_ROM,'performer_id':'0x1989000000000015',
      'era_config_id':19890021,'name':'Hulk Hogan','captured_palette_bank':0,
      'palette_match_source_A_side':True,'unique_source_color_count':13,
      'captured_bank_slots':16,'other_palette_bank_matches':0,
      'source_geometry_states':29,'source_geometry_transitions':36,
      'capture_frames':600,'source_frame_time_us':17408,
      'palette_overlaps':overlap,
      'identity_scope':'CP460 attract-mode visual evidence and exact CP447 input-palette match; bank reuse elsewhere not excluded',
      'move_names_authenticated':False,'complete_animation_set_authenticated':False,
      'Treatment_D_unresolved_output_colors_approved':0,
      'native_gameplay_certified':False,'royal_rumble_modified':False}

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--treatment-header',required=True,type=Path)
    p.add_argument('--timeline',required=True,type=Path);p.add_argument('--out',required=True,type=Path)
    a=p.parse_args()
    if a.out.exists():p.error('will not overwrite existing source evidence')
    result=audit(a.treatment_header,a.timeline)
    a.out.write_text(json.dumps(result,indent=2)+'\n')
    print('CP462 palette evidence PASS:',result['unique_source_color_count'],'source colours -> bank',result['captured_palette_bank'])
