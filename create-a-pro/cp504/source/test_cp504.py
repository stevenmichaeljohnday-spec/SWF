#!/usr/bin/env python3
"""Direct unit tests of CP504 motion signal and source-backed integrity checks."""
import importlib.util,sys,unittest
from pathlib import Path
p=Path(__file__).with_name('build_motion_qa.py');spec=importlib.util.spec_from_file_location('cp504',p);module=importlib.util.module_from_spec(spec);sys.modules['cp504']=module;spec.loader.exec_module(module)

def frame(ordn,box,hashword='a',blank=0,held=0):
    x,y,r,b=box
    return {'ordinal':str(ordn),'sprite_id':'33','source_pixel_blank':str(blank),'pixel_holds_previous_frame':str(held),'rgba_canvas_sha256':hashword*64,'nontransparent_pixels':'0' if blank else str((r-x)*(b-y)),'opaque_pixels':'0' if blank else '10','confirmed_real_source_pixels':'1','visible_bbox_x0':str(x),'visible_bbox_y0':str(y),'visible_bbox_x1':str(r),'visible_bbox_y1':str(b)}
class TestMovement(unittest.TestCase):
    def test_half_pixel_centers_and_iou(self):
        self.assertEqual(module.center((2,4,7,9)),(4.5,6.5))
        self.assertEqual(module.intersection_over_union((0,0,10,10),(5,0,15,10)),1/3)
    def test_normal(self):
        seq=[frame(0,(1,1,11,11),'a'),frame(1,(2,1,12,11),'b'),frame(2,(2,1,12,11),'b',held=1)]
        per,stat=module.measure_sequence(seq,0,'in');self.assertEqual(stat['frames'],3);self.assertEqual(stat['held'],1)
        self.assertEqual([x['bbox_center_jump_millipixels'] for x in per],[0,1000,0])
        self.assertEqual(stat['jumps35'],0)
    def test_blank_and_no_overlap(self):
        seq=[frame(0,(0,0,4,4),'a'),frame(1,(60,60,70,70),'b'),frame(2,(-1,-1,-1,-1),'c',blank=1)]
        rec,stat=module.measure_sequence(seq,1,'counterpart');self.assertEqual(stat['no_overlap'],1)
        self.assertEqual(stat['jumps35'],1);self.assertEqual(stat['blank'],1);self.assertEqual(rec[2]['bbox_iou_ppm'],-1)
    def test_invalid_geometry(self):
        with self.assertRaises(AssertionError):module.measure_sequence([frame(0,(0,0,141,20),'a')],0,'in')
    def test_false_hold(self):
        with self.assertRaises(AssertionError):module.measure_sequence([frame(0,(1,1,11,11),'a'),frame(1,(1,1,11,11),'a',held=0)],0,'in')
    def test_missing_ordinal(self):
        with self.assertRaises(AssertionError):module.measure_sequence([frame(1,(1,1,11,11),'a')],0,'in')
    def test_bad_sha(self):
        with self.assertRaises(AssertionError):module.measure_sequence([frame(0,(1,1,11,11),'?')],0,'in')
    def test_source_does_not_introduce_timing(self):
        self.assertNotIn('frame_duration',module.measure_sequence([frame(0,(1,1,11,11))],0,'in')[0][0]);self.assertNotIn('fps',module.measure_sequence([frame(0,(1,1,11,11))],0,'in')[0][0])
if __name__=='__main__':unittest.main()
