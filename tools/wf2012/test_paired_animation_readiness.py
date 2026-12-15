from pathlib import Path
from tempfile import TemporaryDirectory
import json
from paired_animation_readiness import audit

def test():
    with TemporaryDirectory() as td:
        p=Path(td);an=p/'an.json';manifest=p/'manifest.json';stages=p/'stages'
        an.write_text(json.dumps([
            {'id':1,'opposing_anim':2,'frame_sprite_ids':[10,11],'name':'Sample Attack'},
            {'id':2,'opposing_anim':1,'frame_sprite_ids':[20,21],'name':'Sample Victim'},
            {'id':3,'opposing_anim':-1,'frame_sprite_ids':[5],'name':'Idle'},
            {'id':4,'opposing_anim':5,'frame_sprite_ids':[30],'name':'Unilateral'},
            {'id':5,'opposing_anim':-1,'frame_sprite_ids':[31],'name':'None'}]))
        manifest.write_text(json.dumps({'actors':[
            {'source_character':'Alpha','stable_key':'alpha','proposed_slot':44},
            {'source_character':'Beta','stable_key':'beta','proposed_slot':45}]}))
        for who,poses in [('alpha',[10,11,20,21]),('beta',[10,11,20])]:
            d=stages/who;d.mkdir(parents=True)
            (d/'source_to_native_manifest.json').write_text(json.dumps([
                {'source_id':str(x),'pose':x,'status':'staged'} for x in poses]))
        rows=audit(an,manifest,stages)
        assert len(rows)==2
        assert rows[0]['both_complete'] and not rows[1]['both_complete']
        assert rows[1]['victim_missing_sprite_ids']==[21]
        assert all(not x['gameplay_certified'] and
                   not x['source_move_to_animation_link_verified'] for x in rows)
        print('CP416_PAIRED_SOURCE_COVERAGE_PASS')
if __name__=='__main__':test()
