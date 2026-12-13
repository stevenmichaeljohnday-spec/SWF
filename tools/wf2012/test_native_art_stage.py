#!/usr/bin/env python3
"""Asset-free synthetic gate for 38-actor slot map and 88 pose canvases."""
import csv, json, tempfile,unittest
from pathlib import Path
from PIL import Image
from stage_native_2012_roster import stage

class TestNativeStage(unittest.TestCase):
    def test_all38_unique_slots_low_six_preserve_class_and_savage(self):
        with tempfile.TemporaryDirectory() as td:
            d=Path(td);banks=d/'banks';banks.mkdir()
            names=['00_Randy Savage']+[f'{i:02d}_Synth Wrestler' for i in range(37)]
            for i,name in enumerate(names):
                actor=banks/name;(actor/'textures').mkdir(parents=True)
                Image.new('RGBA',(3,4),((i*5)%256,10,45,255)).save(actor/'textures'/'0000.png')
                poses={str(k):{'texture_id':0,'x':128,'y':176,'clip_if_256x320_canvas':False} for k in range(88)}
                (actor/'source_poses.json').write_text(json.dumps(poses))
            mapping={str(k):k for k in range(88)}
            (d/'map.json').write_text(json.dumps(mapping))
            with (d/'approved.csv').open('w',newline='') as f:
                w=csv.DictWriter(f,fieldnames=['native_pose','first_pass','pack_imported'])
                w.writeheader()
                for k in range(88):w.writerow({'native_pose':k,'first_pass':1,'pack_imported':1})
            output=d/'out'
            result=stage(banks,d/'map.json',output,d/'approved.csv',{'00_Randy Savage'})
            self.assertEqual(result['actor_count'],38)
            self.assertEqual(result['within_native_capacity'],38)
            self.assertEqual(result['awaiting_capacity_expansion'],0)
            self.assertEqual({a['proposed_slot'] for a in result['actors']},set(range(44,76))|set(range(33,39)))
            self.assertTrue(all(a['proposed_slot'] not in range(39,44) for a in result['actors']))
            self.assertEqual(result['actors'][0]['source_character'],'00_Randy Savage')
            self.assertEqual(result['actors'][0]['proposed_slot'],44)
            rendered=list((output/'00_randy_savage'/'out').glob('pose_*.png'))
            self.assertEqual(len(rendered),88)
            self.assertEqual(sum(a['staged'] for a in result['actors']),1)
            with Image.open(rendered[0]) as im:
                self.assertEqual(im.size,(256,320))
                self.assertEqual(im.getpixel((128,176)),(0,10,45,255))
                self.assertEqual(im.getpixel((0,0)),(0,0,0,0))

if __name__=='__main__':unittest.main()
