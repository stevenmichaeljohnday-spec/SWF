from __future__ import annotations
import hashlib
import json
import tempfile
import unittest
from pathlib import Path
from PIL import Image
from wf89_bulk_source_stage import ROSTER,InvalidSource,build,validate_manifest,pose_tiles,source_colors,tile_palette_plan

class BulkFactoryTests(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root=Path(self.tmp.name)
        self.source=self.root/'src';self.source.mkdir()
        self.index=self.root/'intake.json'
        self.out=self.root/'build'
        self.manifest={'schema':'swf.wf89.cp435.source-intake.v1','actors':[
            {'name':n,'candidate_slot':20 if n=='Andre the Giant' else 21+i,
             'body_class':'giant' if n=='Andre the Giant' else 'standard',
             'source_pose':None,'source_rgba_sha256':None,'source_reviewed':False}
            for i,n in enumerate(ROSTER)]}
    def save(self):self.index.write_text(json.dumps(self.manifest))
    def add(self,index,count=15,filename='pose.png'):
        im=Image.new('RGBA',(49,102),(0,0,0,0))
        for k in range(count):
            x,y=((k%3)*17,k//3) if count>15 else (k%49,k//49)
            im.putpixel((x,y),((k%16)*17,(k//16)*17,0,255))
        if count>256:raise RuntimeError('test invalid')
        src=self.source/filename;im.save(src)
        a=self.manifest['actors'][index]
        a.update(source_pose=filename,source_rgba_sha256=hashlib.sha256(im.tobytes()).hexdigest(),
                 source_reviewed=True,review_note='Reviewed original captured actor pixels')
        return im
    def test_all_eight_present_even_if_original_source_missing(self):
        self.save();r=build(self.index,self.source,self.out)
        self.assertEqual((r['roster_total'],r['source_missing'],r['independent_playable_wrestlers']),(8,8,0))
        self.assertFalse((self.out/'mods').exists())
    def test_unmodified_original_pixel_stage_and_no_portraits(self):
        self.add(7,15);self.save();r=build(self.index,self.source,self.out)
        self.assertEqual(r['lossless_native_poses_staged'],1)
        self.assertEqual(r['source_missing'],7)
        a=self.out/'mods'/'superstars89_bulk'/'wrestlers'/'20'
        self.assertTrue((a/'sheet.png').is_file())
        self.assertFalse((self.out/'mods'/'superstars89_bulk'/'hud').exists())
        self.assertFalse((self.out/'mods'/'superstars89_bulk'/'select').exists())
        self.assertTrue(json.loads((a/'wrestler.json').read_text())['not_complete'])
        self.assertEqual(json.loads((a/'tiles.json').read_text())['count'],1)
    def test_21_color_original_staged_across_two_native_banks(self):
        self.add(0,21);self.save();r=build(self.index,self.source,self.out)
        self.assertEqual(r['multibank_blocked'],0)
        self.assertEqual(r['multibank_native_poses_staged'],1)
        self.assertTrue(r['actors'][0]['original_1989_pixels_preserved'])
        self.assertTrue(r['actors'][0]['native_pose_staged'])
        art=self.out/'mods'/'superstars89_bulk'/'wrestlers'/'21'
        primary=json.loads((art/'palette.json').read_text())['pens']
        secondary=json.loads((art/'palette2.json').read_text())['pens']
        self.assertEqual(len(primary),16)
        self.assertEqual(len(secondary),16)
        records=json.loads((art/'poses.json').read_text())['poses']['0']['own']
        self.assertTrue(any(x['pal']>>4==1 for x in records))
    def test_greedy_multi_bank_tile_plan_never_certifies_native(self):
        source=self.add(0,21)
        plan=tile_palette_plan(source)
        self.assertGreaterEqual(plan['required_banks_by_greedy_plan'],2)
        self.assertTrue(all(n<=15 for n in plan['bank_opaque_colors']))
        self.assertFalse(plan['native_multi_bank_rendering_certified'])
        self.assertFalse(plan['source_pixels_modified'])
    def test_original_source_sha_drift_rejected(self):
        self.add(7);self.manifest['actors'][7]['source_rgba_sha256']='0'*64
        self.save()
        with self.assertRaisesRegex(InvalidSource,'SHA drift'):build(self.index,self.source,self.out)
        self.assertFalse(self.out.exists())
    def test_original_actor_ownership_review_required(self):
        self.add(7);self.manifest['actors'][7]['source_reviewed']=False
        self.save()
        with self.assertRaisesRegex(InvalidSource,'ownership'):build(self.index,self.source,self.out)
    def test_duplicate_candidate_slot_rejected(self):
        self.manifest['actors'][1]['candidate_slot']=self.manifest['actors'][2]['candidate_slot']
        self.save()
        with self.assertRaisesRegex(InvalidSource,'slots'):build(self.index,self.source,self.out)
    def test_eight_identity_order_rejected_if_swapped(self):
        a=self.manifest['actors'];a[0],a[1]=a[1],a[0]
        self.save()
        with self.assertRaisesRegex(InvalidSource,'roster'):build(self.index,self.source,self.out)
    def test_outside_file_path_rejected(self):
        self.manifest['actors'][7].update(source_pose='../evil.png',source_reviewed=True,
                                          source_rgba_sha256='0'*64,review_note='Reviewed actor source case')
        self.save()
        with self.assertRaisesRegex(InvalidSource,'outside root'):build(self.index,self.source,self.out)
    def test_no_overwrite(self):
        self.out.mkdir();self.save()
        with self.assertRaisesRegex(InvalidSource,'destination exists'):build(self.index,self.source,self.out)
    def test_transparency_and_palette_not_repainted(self):
        im=Image.new('RGBA',(49,102),(0,0,0,0))
        for i in range(15):im.putpixel((i*3,i*6),((i%15)*17,0,0,255))
        colors=source_colors(im)
        sheet,pens,recs=pose_tiles(im,colors,20,8)
        self.assertTrue(len(recs)>0)
        self.assertEqual(len(pens),16)
        im.putpixel((0,0),(1,2,3,128))
        with self.assertRaisesRegex(InvalidSource,'partial opacity'):source_colors(im)

if __name__=='__main__':unittest.main()