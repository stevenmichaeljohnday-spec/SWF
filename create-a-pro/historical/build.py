import sqlite3, pathlib, argparse, datetime
ROOT=pathlib.Path(__file__).parent
SOURCES={'wwf':'https://www.wwe.com/titlehistory/wwe-championship','ic':'https://www.wwe.com/titlehistory/intercontinental-championship','tag':'https://www.wwe.com/titlehistory/world-tag-team-championship','mdm':'https://www.wwe.com/classics/titlehistory/million-dollar-championship','wcw':'https://www.wwe.com/titlehistory/wcw-world-championship'}
ROWS='''wwf|Ultimate Warrior|1990-04-01|1991-01-19
wwf|Sgt. Slaughter|1991-01-19|1991-03-24
wwf|Hulk Hogan|1991-03-24|1991-11-27
wwf|Undertaker|1991-11-27|1991-12-03
wwf|Hulk Hogan|1991-12-03|1991-12-04
wwf|Ric Flair|1992-01-19|1992-04-05
wwf|Randy Savage|1992-04-05|1992-09-01
ic|Mr. Perfect|1990-11-19|1991-08-26
ic|Bret Hart|1991-08-26|1992-01-17
ic|The Mountie|1992-01-17|1992-01-19
ic|Roddy Piper|1992-01-19|1992-04-05
ic|Bret Hart|1992-04-05|1992-08-29
tag|The Hart Foundation|1990-08-27|1991-03-24
tag|The Nasty Boys|1991-03-24|1991-08-26
tag|The Legion of Doom|1991-08-26|1992-02-07
tag|Money, Inc.|1992-02-07|1992-07-20
mdm|The Million Dollar Man|1989-03-04|1991-08-26
mdm|Virgil|1991-08-26|1991-11-24
mdm|The Million Dollar Man|1991-11-24|1992-02-07
wcw|Ric Flair|1991-01-11|1991-07-01
wcw|Lex Luger|1991-07-14|1992-02-29
wcw|Sting|1992-02-29|1992-07-12'''
def build():
 c=sqlite3.connect(ROOT/'reference.sqlite'); c.executescript('''DROP TABLE IF EXISTS reign; DROP TABLE IF EXISTS title; DROP TABLE IF EXISTS performer; DROP TABLE IF EXISTS appearance; CREATE TABLE title(id TEXT PRIMARY KEY,url TEXT NOT NULL,coverage TEXT NOT NULL); CREATE TABLE reign(title_id TEXT REFERENCES title(id),holder TEXT,start TEXT,end TEXT,PRIMARY KEY(title_id,holder,start)); CREATE INDEX reign_dates ON reign(title_id,start,end); CREATE TABLE performer(id TEXT PRIMARY KEY,name TEXT,profile_url TEXT,height_inches INTEGER,weight_lb INTEGER); CREATE TABLE appearance(id TEXT PRIMARY KEY,performer_id TEXT REFERENCES performer(id),gimmick TEXT,era TEXT,reference_url TEXT,art_approval TEXT DEFAULT 'pending' CHECK(art_approval IN ('pending','approved','rejected')));'''); c.executemany('INSERT INTO title VALUES (?,?,?)',[(k,v,'partial seed; gaps unknown') for k,v in SOURCES.items()]); c.executemany('INSERT INTO reign VALUES (?,?,?,?)',[r.split('|') for r in ROWS.splitlines()]); c.execute('INSERT INTO performer VALUES (?,?,?,?,?)',('undertaker','Undertaker','https://www.wwe.com/superstars/undertaker',82,309)); c.commit(); return c
def snapshot(c,date):
 datetime.date.fromisoformat(date)
 return c.execute('SELECT t.id,COALESCE(r.holder,\'UNKNOWN\'),t.url FROM title t LEFT JOIN reign r ON t.id=r.title_id AND r.start<=? AND r.end>=? ORDER BY t.id,r.start',(date,date)).fetchall()
if __name__=='__main__':
 p=argparse.ArgumentParser(); p.add_argument('command',choices=['build','snapshot','search']); p.add_argument('value',nargs='?'); a=p.parse_args(); c=build() if a.command=='build' else sqlite3.connect(ROOT/'reference.sqlite');
 if a.command=='snapshot':
  for r in snapshot(c,a.value): print(*r,sep=' | ')
 elif a.command=='search':
  for r in c.execute('SELECT r.*,t.url FROM reign r JOIN title t ON t.id=r.title_id WHERE holder LIKE ? ORDER BY start',('%'+a.value+'%',)): print(*r,sep=' | ')
