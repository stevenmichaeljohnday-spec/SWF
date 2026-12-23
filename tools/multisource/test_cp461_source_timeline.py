"""CP461 synthetic contract tests; never claims authentic animation certification.

Private CP460 600-frame validation is performed separately with exact ROM SHA.
"""
import copy
import json
import tempfile
from pathlib import Path
from unittest.mock import patch
import cp461_source_timeline as module

def expect_reject(call, label):
    try:
        call()
    except ValueError:
        return
    raise AssertionError(label)

def run():
    assert len(module.frame_records(bytes(1024))) == 0
    expect_reject(lambda: module.frame_records(bytes(1023)), 'wrong sprite size accepted')
    assert module.rgb444(0x0123) == '#332211'
    with tempfile.TemporaryDirectory(prefix='swf461_') as td:
        tmp=Path(td);src=tmp/'capture';src.mkdir()
        rom=tmp/'private-test-only.zip';rom.write_bytes(b'not a real source ROM')
        for i in range(4):
            sprite=bytearray(1024)
            # Two bank-0 parts, translated together on successive frames;
            # exact relative pose signature remains unchanged.
            for record,x in [(0,100+i*4),(1,116+i*4)]:
                off=10*record
                sprite[off+2:off+4]=(1).to_bytes(2,'big')
                sprite[off+6:off+8]=(record+20).to_bytes(2,'big')
                sprite[off+8:off+10]=(240-x).to_bytes(2,'big')
            if i==3:
                sprite[6:8]=(99).to_bytes(2,'big')
            (src/f'sprite_{i:06}.bin').write_bytes(sprite)
            (src/f'palette_{i:06}.bin').write_bytes(bytes(768))
        hdr={'schema':1,'type':'header','driver':'wwfsstaru7','capture_tool':'cp455_mame_capture.lua',
             'clock':'emulated_time_us','sprite_bytes':1024,'palette_bytes':768}
        frames=[{'type':'frame','index':i,'emulated_us':17000+i*17408,
                 'sprite_file':f'sprite_{i:06}.bin','palette_file':f'palette_{i:06}.bin'} for i in range(4)]
        records=[hdr,*frames,{'type':'footer','total_frames':4}]
        write=lambda data:(src/'manifest.ndjson').write_text('\n'.join(json.dumps(v) for v in data)+'\n')
        write(records)
        with patch.object(module,'EXPECTED_ROM',module.sha256(rom.read_bytes())):
            report=module.scan(src,rom,tmp/'result.json')
            assert report['source_frame_count']==4
            assert report['distinct_palette_ram_states']==1
            assert report['frame_rate_estimate_hz']>57
            assert report['bank_relative_pose_sequences'][0]['distinct_relative_geometry_states']==2
            assert report['bank_relative_pose_sequences'][0]['relative_geometry_transitions']==1
            assert report['bank_relative_pose_sequences'][0]['sequences'][0]['duration_frames']==3
            assert not report['interpretation']['wrestler_identities_assigned']
            assert not report['interpretation']['hogan_nine_treatment_d_colors_resolved']
            assert report['interpretation']['wrestler_factory_animations_approved']==0
            expect_reject(lambda: module.scan(src,rom,tmp/'result.json'),'overwrite accepted')
            wrong=copy.deepcopy(records);wrong[2]['index']=7
            write(wrong)
            expect_reject(lambda: module.scan(src,rom,tmp/'bad.json'),'frame reorder accepted')
            write(records)
            (src/'sprite_000001.bin').write_bytes(b'broken')
            expect_reject(lambda: module.scan(src,rom,tmp/'bad.json'),'corrupt RAM accepted')
        expect_reject(lambda: module.scan(src,rom,tmp/'bad.json'),'wrong source SHA accepted')
    print('CP461 PASS: relative pose durations, four synthetic frames, corruptions, identity and source gates')

if __name__=='__main__':
    run()
