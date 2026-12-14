#!/usr/bin/env python3
"""Index original WrestleFest 2012 shared move table into a safe review queue.

Source move IDs are *not* native 1991 move IDs. No semantic equivalence or
releasable gameplay mechanics are inferred from source names.
"""
import argparse
from pathlib import Path
import zipfile,hashlib,json,csv
from cp464_animation_coverage import array
EXPECTED_WRESTLE_STYLE_SHA256='7e193399dcda01ed693d8f984c3393418e42b8b018e5c194fa714df20d4f474a'

def index_moves(part1):
    with zipfile.ZipFile(part1) as z:
        paths=[n for n in z.namelist() if n.endswith('/Data/WSTable/WrestleStyleList.sml')]
        if len(paths)!=1:raise ValueError('WrestleStyleList source not unique')
        blob=z.read(paths[0])
        if hashlib.sha256(blob).hexdigest()!=EXPECTED_WRESTLE_STYLE_SHA256:raise ValueError('source move table hash differs')
        raw=array(blob.decode('utf-8-sig'),'SWrestleStyleInfo')
        if len(raw)!=95:raise ValueError('source move count differs')
        records=[]
        for item in raw:
            if 'ID' not in item or 'MoveName' not in item:raise ValueError('missing source original move ID/name')
            records.append({'original_source_move_id':int(item['ID']),'original_source_move_name':item['MoveName'],
                'source_game':'WrestleFest Premium 2012','original_1991_semantic_crosswalk':None,
                'duplicate_mechanic_decision':'REVIEW_REQUIRED','new_native_move_approved':False,
                'actor_specific_animation_override_authorized':False})
        if len({x['original_source_move_id'] for x in records})!=95:raise ValueError('source move ID collision')
        return {'schema':'swf_cp464_wf2012_shared_move_review_v1','original_move_definitions':95,
            'original_move_table_sha256':hashlib.sha256(blob).hexdigest(),
            'move_id_to_1991_native_crosswalk_verified':0,'duplicate_mechanic_reuse_confirmed':0,
            'source_table_only':True,'records':sorted(records,key=lambda v:v['original_source_move_id'])}

def main():
    p=argparse.ArgumentParser()
    p.add_argument('--part01',type=Path,required=True)
    p.add_argument('--out-json',type=Path,required=True)
    p.add_argument('--out-csv',type=Path,required=True)
    a=p.parse_args()
    if a.out_json.exists() or a.out_csv.exists():raise SystemExit('refusing to overwrite move source review evidence')
    result=index_moves(a.part01)
    a.out_json.write_text(json.dumps(result,indent=2)+'\n')
    with a.out_csv.open('w',newline='') as stream:
        writer=csv.DictWriter(stream,fieldnames=list(result['records'][0]))
        writer.writeheader();writer.writerows(result['records'])
    print('CP464 original shared move definitions queued for reuse review:',len(result['records']))
if __name__=='__main__':main()
