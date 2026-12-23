#!/usr/bin/env python3
"""Generate private C data arrays from owned SML-derived JSON. Source-neutral tool only."""
import argparse,json
from pathlib import Path

def generate(moves,groups,out):
    m=json.loads(Path(moves).read_text());g=json.loads(Path(groups).read_text())
    ids=[i['ID'] for i in m]
    if len(ids)!=len(set(ids)):raise ValueError('duplicate move')
    parts=['#include "wf_move_library.h"',f'const wf_move wf_recovered_moves[{len(m)}] = {{']
    for x in m:
        parts.append('  {'+','.join(str(int(x[k])) for k in ('ID','StateID','TypeID','SubTypeID','EnergyDamage','MotionPowerDamage','Rare','AttackPosition'))+'},')
    parts+=['};',f'const wf_move_group wf_recovered_groups[{len(g)}] = {{']
    for x in g:
        count=x['list_count']
        if count<1 or count>4:raise ValueError('unsupported group count')
        keys=('attack_ids','energy_modifiers','motion_modifiers','score_weights')
        if any(len(x[k])!=count for k in keys):raise ValueError('invalid selection fields')
        if any(v not in ids for v in x['attack_ids']):raise ValueError('missing selected move')
        vec=['{'+','.join(str(int(i)) for i in (x[k]+[0]*(4-count)))+'}' for k in keys]
        parts.append('  {'+str(x['status_id'])+','+str(count)+','+','.join(vec)+'},')
    parts+=['};',f'const size_t wf_recovered_move_count = {len(m)};',f'const size_t wf_recovered_group_count = {len(g)};','']
    Path(out).write_text('\n'.join(parts))
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for name in ('moves','groups','out'):a.add_argument('--'+name,required=True)
    p=a.parse_args();generate(p.moves,p.groups,p.out)
