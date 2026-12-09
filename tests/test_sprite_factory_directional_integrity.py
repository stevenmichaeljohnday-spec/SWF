"""Copy-on-write sprite pose integrity tests (no proprietary assets)."""
import copy
import json
import tempfile
import unittest
from pathlib import Path
from tools.sprite_factory_directional_integrity import check


class DirectionalIntegrityTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        root = Path(self.temp.name)
        self.source = root / 'source'
        self.candidate = root / 'candidate'
        for folder in (self.source, self.candidate):
            folder.mkdir()
        old = {'poses': {'92': {'own': [{'tile': 3}], 'own_f': [{'tile': 3}]}}, 'victions': {}}
        record = dict(tile=4, x=16, y=48, flipx=0, flipy=0, chain=0, pal=0)
        flipped = dict(record, x=-16, flipx=1)
        new = copy.deepcopy(old)
        new['poses']['314'] = {'own': [record], 'own_f': [flipped]}
        (self.source / 'poses.json').write_text(json.dumps(old))
        (self.candidate / 'poses.json').write_text(json.dumps(new))
        (self.candidate / 'tiles.json').write_text(json.dumps({'tiles': [3,4]}))

    def mutate(self, callback):
        f = self.candidate / 'poses.json'
        data = json.loads(f.read_text())
        callback(data)
        f.write_text(json.dumps(data))

    def test_valid_addition_keeps_original_and_symmetry(self):
        self.assertEqual(check(self.source, self.candidate, [314]), [])

    def test_original_pose_mutation_blocked(self):
        self.mutate(lambda x: x['poses']['92'].update({'bad': True}))
        self.assertIn('existing poses changed', '\n'.join(check(self.source, self.candidate, [314])))

    def test_mirrored_record_drift_blocked(self):
        self.mutate(lambda x: x['poses']['314']['own_f'][0].update(x=-15))
        self.assertIn('invalid mirror', '\n'.join(check(self.source, self.candidate, [314])))

    def test_invented_second_pose_blocked(self):
        self.mutate(lambda x: x['poses'].update({'315': copy.deepcopy(x['poses']['314'])}))
        self.assertIn('new pose keys', '\n'.join(check(self.source, self.candidate, [314])))

    def test_unpacked_tile_blocked(self):
        self.mutate(lambda x: x['poses']['314']['own'][0].update(tile=999))
        self.assertIn('not in packed tile inventory', '\n'.join(check(self.source, self.candidate, [314])))

    def test_absent_poses_blocked(self):
        self.assertTrue(check(self.source, self.candidate, [315]))


if __name__ == '__main__':
    unittest.main()
