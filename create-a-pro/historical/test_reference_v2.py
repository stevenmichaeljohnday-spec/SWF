import datetime
import importlib.util
import json
import pathlib
import shutil
import sqlite3
import tempfile
import unittest

ROOT=pathlib.Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('refv2',ROOT/'reference_v2.py')
ref=importlib.util.module_from_spec(spec);spec.loader.exec_module(ref)

class ReferenceTests(unittest.TestCase):
 def setUp(self):
  self.temp=tempfile.TemporaryDirectory()
  self.db=pathlib.Path(self.temp.name)/'db.sqlite'
  shutil.copy(ROOT/'reference.sqlite',self.db)
  self.con=ref.connect(self.db)
  ref.migrate(self.con)
 def tearDown(self):
  self.con.close();self.temp.cleanup()
 def test_preserve_existing(self):
  a=ref.audit(self.con)
  self.assertEqual(a['original_titles'],5)
  self.assertEqual(a['original_reigns'],22)
  self.assertEqual(a['reigns_pending_review'],22)
  self.assertEqual(a['gimmicks_awaiting_art_approval'],5)
  self.assertEqual(a['team_memberships'],2)
  self.assertEqual(a['reviewed_historical_claims'],2)
  ref.migrate(self.con)
  self.assertEqual(ref.audit(self.con),a)
 def test_intervals(self):
  records={r['title']:r for r in ref.asof(self.con,'1991-11-15')}
  self.assertEqual(records['wwf']['holders'],['Hulk Hogan'])
  self.assertEqual(records['tag']['holders'],['The Legion of Doom'])
  transition={r['title']:r for r in ref.asof(self.con,'1991-11-27')}
  self.assertEqual(transition['wwf']['status'],'TRANSITION_DAY')
  self.assertEqual(len(transition['wwf']['holders']),2)
  gap={r['title']:r for r in ref.asof(self.con,'1991-12-15')}
  self.assertEqual(gap['wwf']['status'],'UNKNOWN')  # not certified vacancy
  with self.assertRaises(ValueError):ref.asof(self.con,'1991-02-30')
 def test_permanent_identity(self):
  x=ref.search(self.con,'Macho')
  self.assertEqual([r['key'] for r in x['identities']],['randy-savage'])
  self.assertEqual(ref.search(self.con,'Perfect')['reigns'][0]['holder'],'Mr. Perfect')
 def test_atomic_import(self):
  f=pathlib.Path(self.temp.name)/'items.jsonl'
  items=[dict(kind='source',source_id='new',url='https://www.wwe.com/superstars/undertaker',publisher='WWE',source_kind='biography',review_status='discovered'),
         dict(kind='source',source_id='bad',url='http://invalid.test',publisher='WWE',source_kind='biography',review_status='reviewed')]
  f.write_text('\n'.join(json.dumps(i) for i in items))
  with self.assertRaises(ValueError):ref.import_jsonl(self.con,f)
  self.assertEqual(self.con.execute("SELECT count(*) FROM source_record WHERE source_id='new'").fetchone()[0],0)
  f.write_text(json.dumps(items[0]))
  self.assertEqual(ref.import_jsonl(self.con,f),1)
  self.assertEqual(self.con.execute("SELECT count(*) FROM source_record WHERE source_id='new'").fetchone()[0],1)
 def test_no_auto_approval(self):
  self.assertEqual(self.con.execute("SELECT COUNT(*) FROM gimmick_config WHERE artwork_approval!='pending'").fetchone()[0],0)

if __name__=='__main__':unittest.main()
