#!/usr/bin/env python3
"""Crosscheck original Golden Master WF_TRACE against native combat tap CSV.

Existing WF_TRACE exposes low bytes only for move/reaction IDs; mask these
for comparison, never invent information about source-side donor behaviour.
"""
import argparse
import csv
import re
from pathlib import Path
TRACE=re.compile(r'^tr f(\d+) o(\d+) ')
FIELDS={'st':3,'mv':4,'rc':5,'hp2':6,'pn':8,'op':9,'pin':10}
HEXA={'st','mv','rc'}

def read_trace(path):
    previous={};deltas=[];frames=set()
    with Path(path).open() as stream:
        for line in stream:
            match=TRACE.match(line)
            if not match:continue
            tick=int(match.group(1))+1;slot=int(match.group(2))
            fields={}
            for token in line.strip().split():
                if '=' not in token:continue
                key,value=token.split('=',1)
                if key in FIELDS:fields[key]=int(value,16 if key in HEXA else 10)
            if len(fields)!=len(FIELDS):
                raise ValueError(f'incomplete native trace tick={tick} slot={slot}')
            frames.add(tick)
            if slot in previous:
                old=previous[slot]
                for key,kind in FIELDS.items():
                    if old[key]!=fields[key]:
                        deltas.append((tick,slot,kind,old[key],fields[key]))
            previous[slot]=fields
    return deltas,frames

def read_events(path):
    events=[]
    with Path(path).open() as stream:
        for row in csv.DictReader(stream):
            key=int(row['kind'])
            if key not in FIELDS.values():continue
            item=[int(row[x]) for x in ('frame','slot','kind','old','new')]
            if key in (4,5):item[3]&=255;item[4]&=255
            if item[3]!=item[4]:events.append(tuple(item))
    return events

def verify(event_csv,trace_file):
    expected,frames=read_trace(trace_file)
    actual=[item for item in read_events(event_csv) if item[0]>1]
    if sorted(expected)!=sorted(actual):
        missing=set(expected)-set(actual);extra=set(actual)-set(expected)
        raise AssertionError(f'Native trace divergence: missing={list(missing)[:10]}, extra={list(extra)[:10]}')
    if not frames:raise AssertionError('No independent native traces')
    return {'trace_frames':len(frames),'crosschecked_deltas':len(expected),
            'first_frame':min(frames),'last_frame':max(frames)}

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('events');parser.add_argument('trace')
    args=parser.parse_args()
    print('CP496_TRACE_INDEPENDENT_PASS:',verify(args.events,args.trace))
