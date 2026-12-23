#!/usr/bin/env python3
"""CP396 provenance-aware, lossless extension of CP395's historical reference database.

SQLite is the only dependency. Existing tables and CP395 records are untouched.
Every curatorial assertion has a source reference, review state and optional notes.
This is an offline import/query facility, not an automated WWE scraper.
"""
import argparse
import datetime
import json
import pathlib
import sqlite3
import sys
from urllib.parse import urlparse

BASE = pathlib.Path(__file__).parent
SCHEMA = '''
PRAGMA foreign_keys = ON;
CREATE TABLE IF NOT EXISTS source_record (
  source_id TEXT PRIMARY KEY,
  url TEXT NOT NULL,
  publisher TEXT NOT NULL,
  kind TEXT NOT NULL CHECK(kind IN ('title_lineage','biography','event_result','other')),
  review_status TEXT NOT NULL CHECK(review_status IN ('discovered','reviewed','disputed')),
  checked_utc TEXT,
  note TEXT NOT NULL DEFAULT ''
);
CREATE TABLE IF NOT EXISTS wrestler_identity (
  identity_key TEXT PRIMARY KEY,
  display_name TEXT NOT NULL,
  cap0_identity INTEGER UNIQUE,
  approval_state TEXT NOT NULL DEFAULT 'pending' CHECK(approval_state IN ('pending','approved','rejected'))
);
CREATE TABLE IF NOT EXISTS identity_alias (
  identity_key TEXT NOT NULL REFERENCES wrestler_identity(identity_key),
  alias TEXT NOT NULL COLLATE NOCASE,
  source_id TEXT REFERENCES source_record(source_id),
  PRIMARY KEY (identity_key, alias)
);
CREATE INDEX IF NOT EXISTS alias_lookup ON identity_alias(alias COLLATE NOCASE);
CREATE TABLE IF NOT EXISTS gimmick_config (
  identity_key TEXT NOT NULL REFERENCES wrestler_identity(identity_key),
  config_key TEXT NOT NULL,
  promotion TEXT NOT NULL,
  gimmick_name TEXT NOT NULL,
  first_year INTEGER,
  last_year INTEGER,
  visual_reference_source TEXT REFERENCES source_record(source_id),
  november_1991_style INTEGER NOT NULL DEFAULT 1 CHECK(november_1991_style=1),
  artwork_approval TEXT NOT NULL DEFAULT 'pending' CHECK(artwork_approval IN ('pending','approved','rejected')),
  PRIMARY KEY (identity_key, config_key),
  CHECK(first_year IS NULL OR last_year IS NULL OR first_year <= last_year)
);
CREATE TABLE IF NOT EXISTS reign_reference (
  title_id TEXT NOT NULL,
  holder TEXT NOT NULL,
  start_date TEXT NOT NULL,
  source_id TEXT NOT NULL REFERENCES source_record(source_id),
  review_status TEXT NOT NULL CHECK(review_status IN ('seed','reviewed','disputed')),
  note TEXT NOT NULL DEFAULT '',
  PRIMARY KEY (title_id, holder, start_date, source_id)
);
CREATE TABLE IF NOT EXISTS team_identity (
  team_key TEXT PRIMARY KEY,
  display_name TEXT NOT NULL,
  source_id TEXT REFERENCES source_record(source_id)
);
CREATE TABLE IF NOT EXISTS team_membership (
  team_key TEXT NOT NULL REFERENCES team_identity(team_key),
  identity_key TEXT NOT NULL REFERENCES wrestler_identity(identity_key),
  start_year INTEGER,
  end_year INTEGER,
  PRIMARY KEY(team_key,identity_key)
);
CREATE TABLE IF NOT EXISTS source_claim (
  claim_key TEXT PRIMARY KEY,
  subject TEXT NOT NULL,
  claim TEXT NOT NULL,
  source_id TEXT NOT NULL REFERENCES source_record(source_id),
  review_status TEXT NOT NULL CHECK(review_status IN ('draft','reviewed','disputed')),
  note TEXT NOT NULL DEFAULT ''
);
'''

# Add only URLs already present in CP395's actual source table, no fabricated titles.
REFERENCES = {
    'alumni-directory': ('https://www.wwe.com/taxonomy/term/4462178','WWE','biography','discovered'),
    'superstar-directory': ('https://www.wwe.com/superstars','WWE','biography','reviewed'),
    'bret-profile': ('https://www.wwe.com/superstars/brethart','WWE','biography','reviewed'),
    'road-warriors-profile': ('https://www.wwe.com/superstars/road-warriors','WWE','biography','reviewed'),
    'summerslam-1991': ('https://www.wwe.com/shows/summerslam/1991/results','WWE','event_result','reviewed'),
}

def connect(db: pathlib.Path):
    db.parent.mkdir(parents=True, exist_ok=True)
    con = sqlite3.connect(db)
    con.execute('PRAGMA foreign_keys=ON')
    return con

def migrate(con):
    with con:
        con.executescript(SCHEMA)
        for key, (url, publisher, kind, reviewed) in REFERENCES.items():
            con.execute('INSERT OR IGNORE INTO source_record(source_id,url,publisher,kind,review_status) VALUES (?,?,?,?,?)',
                        (key,url,publisher,kind,reviewed))
        for tid,url in con.execute('SELECT id,url FROM title').fetchall():
            con.execute('INSERT OR IGNORE INTO source_record(source_id,url,publisher,kind,review_status,note) VALUES (?,?,?,?,?,?)',
                        ('lineage-'+tid,url,'WWE','title_lineage','discovered','CP395 seed, requires item-by-item verification'))
        for tid,holder,start in con.execute('SELECT title_id,holder,start FROM reign').fetchall():
            con.execute('INSERT OR IGNORE INTO reign_reference VALUES (?,?,?,?,?,?)',
                        (tid,holder,start,'lineage-'+tid,'seed','Original CP395 manual transcription; not newly independently reviewed'))
        for key,name in (('randy-savage','Randy Savage'),('bret-hart','Bret Hart'),
                         ('undertaker','The Undertaker'),('road-warrior-hawk','Road Warrior Hawk'),
                         ('road-warrior-animal','Road Warrior Animal')):
            con.execute('INSERT OR IGNORE INTO wrestler_identity(identity_key,display_name) VALUES(?,?)',(key,name))
        for ik,alias,sid in (('randy-savage','Macho Man',None),('randy-savage','Macho King',None),
                             ('bret-hart','Hit Man','bret-profile'),
                             ('road-warrior-hawk','Legion of Doom','road-warriors-profile'),
                             ('road-warrior-animal','Legion of Doom','road-warriors-profile')):
            con.execute('INSERT OR IGNORE INTO identity_alias VALUES (?,?,?)',(ik,alias,sid))
        con.execute("INSERT OR IGNORE INTO team_identity VALUES (?,?,?)",
                    ('legion-of-doom','The Legion of Doom','road-warriors-profile'))
        for ik in ('road-warrior-hawk','road-warrior-animal'):
            con.execute("INSERT OR IGNORE INTO team_membership(team_key,identity_key) VALUES (?,?)",
                        ('legion-of-doom',ik))
        for ck,subject,claim,source in (
            ('summerslam1991-bret-perfect','Bret Hart',
             'Bret Hart defeated Mr. Perfect for the WWF Intercontinental Championship at SummerSlam 1991.',
             'summerslam-1991'),
            ('summerslam1991-lod-nasty','Legion of Doom',
             'Legion of Doom defeated The Nasty Boys for the WWF World Tag Team Championship at SummerSlam 1991.',
             'summerslam-1991')):
            con.execute("INSERT OR IGNORE INTO source_claim (claim_key,subject,claim,source_id,review_status) VALUES (?,?,?,?,'reviewed')",
                (ck,subject,claim,source))
        for ik,config,promotion,gimmick,source in (
            ('randy-savage','wwf-macho-man','WWF','Macho Man',None),
            ('randy-savage','wwf-macho-king','WWF','Macho King',None),
            ('bret-hart','wwf-hitman','WWF','Bret Hart','bret-profile'),
            ('road-warrior-hawk','wwf-lod','WWF','Road Warrior Hawk','road-warriors-profile'),
            ('road-warrior-animal','wwf-lod','WWF','Road Warrior Animal','road-warriors-profile')):
            con.execute('''INSERT OR IGNORE INTO gimmick_config
                        (identity_key,config_key,promotion,gimmick_name,visual_reference_source)
                        VALUES(?,?,?,?,?)''',(ik,config,promotion,gimmick,source))

def asof(con, day):
    datetime.date.fromisoformat(day)
    result=[]
    for tid,url in con.execute('SELECT id,url FROM title ORDER BY id'):
        rows=con.execute('SELECT holder,start,end FROM reign WHERE title_id=? AND start<=? AND end>=? ORDER BY start,holder',
                         (tid,day,day)).fetchall()
        status = 'UNKNOWN' if not rows else 'TRANSITION_DAY' if len(rows)>1 else 'DATED_HOLDER'
        result.append({'title':tid,'date':day,'status':status,
                       'holders':[r[0] for r in rows], 'source':url,
                       'coverage':'partial','warning':'Date-only record: intra-day order not established' if len(rows)>1 else None})
    return result

def search(con,phrase):
    term='%'+phrase.replace('%','\\%').replace('_','\\_')+'%'
    identities=con.execute('''SELECT DISTINCT i.identity_key,i.display_name,i.approval_state
        FROM wrestler_identity i LEFT JOIN identity_alias a ON i.identity_key=a.identity_key
        WHERE i.display_name LIKE ? ESCAPE '\\' OR a.alias LIKE ? ESCAPE '\\'
        ORDER BY i.display_name''',(term,term)).fetchall()
    titles=con.execute('''SELECT title_id,holder,start,end FROM reign WHERE holder LIKE ? ESCAPE '\\'
        ORDER BY start''',(term,)).fetchall()
    return {'identities':[dict(zip(('key','name','art_approval'),r)) for r in identities],
            'reigns':[dict(zip(('title','holder','start','end'),r)) for r in titles]}

def validate_url(url):
    p=urlparse(url)
    if p.scheme!='https' or not p.netloc or p.username or p.password:
        raise ValueError('Only absolute HTTPS source URLs accepted')
    return url

def import_jsonl(con,path):
    """Atomic, explicit reviewed-claim import. No guessed data or auto-approval."""
    records=[]
    for line_num,line in enumerate(path.read_text(encoding='utf-8').splitlines(),1):
        if not line.strip():continue
        try: item=json.loads(line)
        except json.JSONDecodeError as e:raise ValueError(f'line {line_num}: {e}') from e
        if not isinstance(item,dict) or item.get('kind') not in ('source','claim'):
            raise ValueError(f'line {line_num}: unsupported record kind')
        records.append(item)
    # Validate first, write all in one transaction; no partial import.
    with con:
        for item in records:
            if item['kind']=='source':
                if item['review_status'] not in ('discovered','reviewed','disputed'):
                    raise ValueError('Invalid review status')
                con.execute('''INSERT INTO source_record(source_id,url,publisher,kind,review_status,checked_utc,note)
                    VALUES (?,?,?,?,?,?,?) ON CONFLICT(source_id) DO UPDATE SET
                    url=excluded.url,publisher=excluded.publisher,kind=excluded.kind,
                    review_status=excluded.review_status,checked_utc=excluded.checked_utc,note=excluded.note''',
                    (item['source_id'],validate_url(item['url']),item['publisher'],item['source_kind'],
                     item['review_status'],item.get('checked_utc'),item.get('note','')))
            elif item['kind']=='claim':
                if item['review_status'] not in ('draft','reviewed','disputed'):
                    raise ValueError('Invalid claim status')
                con.execute('''INSERT INTO source_claim(claim_key,subject,claim,source_id,review_status,note)
                    VALUES(?,?,?,?,?,?) ON CONFLICT(claim_key) DO UPDATE SET
                    subject=excluded.subject,claim=excluded.claim,source_id=excluded.source_id,
                    review_status=excluded.review_status,note=excluded.note''',
                    (item['claim_key'],item['subject'],item['claim'],item['source_id'],
                     item['review_status'],item.get('note','')))
    return len(records)

def audit(con):
    return {'original_titles':con.execute('SELECT count(*) FROM title').fetchone()[0],
            'original_reigns':con.execute('SELECT count(*) FROM reign').fetchone()[0],
            'sources':con.execute('SELECT count(*) FROM source_record').fetchone()[0],
            'source_verified':con.execute("SELECT count(*) FROM source_record WHERE review_status='reviewed'").fetchone()[0],
            'reigns_pending_review':con.execute("SELECT count(*) FROM reign_reference WHERE review_status='seed'").fetchone()[0],
            'identities':con.execute('SELECT count(*) FROM wrestler_identity').fetchone()[0],
            'gimmicks_awaiting_art_approval':con.execute("SELECT count(*) FROM gimmick_config WHERE artwork_approval='pending'").fetchone()[0],
            'team_memberships':con.execute('SELECT count(*) FROM team_membership').fetchone()[0],
            'reviewed_historical_claims':con.execute("SELECT count(*) FROM source_claim WHERE review_status='reviewed'").fetchone()[0]}

def main():
    p=argparse.ArgumentParser()
    p.add_argument('--db',type=pathlib.Path,default=BASE/'reference.sqlite')
    subs=p.add_subparsers(dest='command',required=True)
    for c in ('migrate','audit'):subs.add_parser(c)
    for c in ('asof','search','import'):
        subs.add_parser(c).add_argument('value')
    args=p.parse_args()
    con=connect(args.db)
    if args.command=='migrate':migrate(con);print(json.dumps(audit(con),indent=2))
    if args.command=='audit':print(json.dumps(audit(con),indent=2))
    if args.command=='asof':print(json.dumps(asof(con,args.value),indent=2))
    if args.command=='search':print(json.dumps(search(con,args.value),indent=2))
    if args.command=='import':print(import_jsonl(con,pathlib.Path(args.value)),'items imported')
if __name__=='__main__':main()
