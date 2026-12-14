#!/usr/bin/env python3
"""CP443 synthetic public tests: no proprietary source files in CI."""
import importlib.util
from pathlib import Path
import struct
import tempfile
import unittest

SPEC=importlib.util.spec_from_file_location('wf2012_animation_factory',Path(__file__).with_name('wf2012_animation_factory.py'))
mod=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(mod)

def fixture():
    def anim(i,name,ids,opp):
        return {'id':i,'name':name,'frame_count':len(ids),'frames':ids,
          'raw_frame_array':tuple(ids)+(-1,)*(24-len(ids)),
          'opposing_animation':opp,'x_offset':0.0,'facing':1.0,'opposing_facing':-1.0,
          'hurt_timing':-1.0,'bottom_layer':0,'upper_layer':0}
    clips=[anim(0,'Idle',(0,),-1),anim(1,'TestPaired',(1,2),2),
           anim(2,'TestVictim',(3,3),1),anim(3,'TestExternal',(0,),1001)]
    actors=[]
    for name in ('Alpha','Beta'):
        frames=[{'key':mod.sha((name+'\0'+'frame%d.sst'%i).encode())[:16],
          'x':-20.0+i,'y':25.0+i,'width':41,'height':50,
          'is_placeholder':i==2} for i in range(4)]
        actors.append({'name':name,'frames':frames})
    return clips,actors

class TestFactory(unittest.TestCase):
    def test_binary_fixture(self):
        c,a=fixture();data=mod.packed(c,a)
        self.assertEqual(data[:8],b'SWF43ANI')
        self.assertEqual(struct.unpack_from('<IIII',data,8),(2,2,4,4))
        self.assertEqual(len(data),24+4*144+2*(64+4*32))
        self.assertEqual(data[24+144+144+144:24+144+144+144+4],struct.pack('<I',3))
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'fixture.bin';p.write_bytes(data)
            self.assertEqual(p.read_bytes(),data)
    def test_untrusted_sml_refused(self):
        self.assertRaises(ValueError,mod.blocks,'<ARRAY|Sprite> 1\n')
        self.assertRaises(ValueError,mod.sprites,b'<ARRAY|Sprite> 1\n')
        invalid='<ARRAY|Sprite> 1\n {\n<U32|id> 0\n<STR|name> "../unsafe.sst"\n<F32|xoffset> 1.0\n<F32|yoffset> 2.0\n }'
        self.assertRaises(ValueError,mod.sprites,invalid.encode())
    def test_literal_1001_opponent_retained(self):
        c,a=fixture();self.assertEqual(c[3]['opposing_animation'],1001)
        self.assertEqual(a[0]['frames'][2]['is_placeholder'],True)

if __name__=='__main__': unittest.main()
