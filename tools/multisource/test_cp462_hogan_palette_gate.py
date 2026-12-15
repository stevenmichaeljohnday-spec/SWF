"""CP462 synthetic parser and source-colour collision tests.

Actual 600-frame original-source demonstration is a separate private local run.
"""
import json,tempfile
from pathlib import Path
import cp462_hogan_palette_gate as gate

def fails(fn):
    try:fn()
    except ValueError:return
    raise AssertionError('corrupt source matching was accepted')

def test():
    header=Path(__file__).with_name('wf1989_treatment_d_data.h')
    text=header.read_text();m=gate.PALETTE_RE.search(text)
    assert m
    colors=['#'+a[:6] for a,b in gate.PAIR_RE.findall(m.group(1))]
    assert len(set(colors))==13
    padded=colors+[colors[0],colors[1],colors[2]]
    schema={'schema':'swf_cp461_source_timeline_v1','source_rom_sha256':gate.SOURCE_ROM,
      'source_frame_count':600,'source_palette_banks':[
        {'bank':i,'source_palette_rgb':padded if i==0 else ['#101010']*16}
        for i in range(16)],
      'bank_relative_pose_sequences':[{'palette_bank':i,
        'distinct_relative_geometry_states':29 if i==0 else 0,
        'relative_geometry_transitions':36 if i==0 else 0} for i in range(16)]}
    with tempfile.TemporaryDirectory() as t:
        path=Path(t)/'mock.json'
        def go(v):path.write_text(json.dumps(v));return gate.audit(header,path)
        ok=go(schema)
        assert ok['unique_source_color_count']==13 and not ok['native_gameplay_certified']
        wrong=json.loads(json.dumps(schema));wrong['source_palette_banks'][0]['source_palette_rgb'][0]='#121212'
        fails(lambda:go(wrong))
        wrong=json.loads(json.dumps(schema));wrong['source_palette_banks'][1]['source_palette_rgb']=list(padded)
        fails(lambda:go(wrong))
        wrong=json.loads(json.dumps(schema));wrong['source_rom_sha256']='0'*64
        fails(lambda:go(wrong))
        wrong=json.loads(json.dumps(schema));wrong['bank_relative_pose_sequences'][0]['relative_geometry_transitions']=35
        fails(lambda:go(wrong))
    print('CP462 synthetic source-palette identity and fail-closed proof contract PASS')

if __name__=='__main__':test()
