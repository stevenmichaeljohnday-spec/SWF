#!/usr/bin/env python3
"""Generate source-specific private C move-library constants for ALL wrestlers.
Publishes only a generator, never donor values to the public repository.
"""
import argparse,json
from pathlib import Path
from audit_2012_collection import parse_array

def build(root,original_move_json,out):
    report=json.loads((root/'collection_report.json').read_text())
    moves=json.loads(original_move_json.read_text())
    ids={int(m['ID']) for m in moves}
    lines=['#include "wf_move_library.h"',f'const wf_move wf_2012_moves[{len(moves)}] = {{']
    fields=('ID','StateID','TypeID','SubTypeID','EnergyDamage','MotionPowerDamage','Rare','AttackPosition')
    for m in moves:lines.append('  {'+','.join(str(int(m[k])) for k in fields)+'},')
    characters=report['characters']
    lines+=['};',f'const wf_move_group wf_2012_roster_groups[{len(characters)}][9] = {{']
    refs=0
    for character in characters:
        groups=json.loads((root/'selections'/(character['source_character']+'.json')).read_text())
        if len(groups)!=9:raise ValueError('expected nine source groups')
        lines.append('  {')
        for g in groups:
            n=int(g['ListCount'])
            if not 1<=n<=4:raise ValueError('invalid group count')
            vals=[int(g[f'Attack{k}']) for k in range(1,n+1)]
            if any(a not in ids for a in vals):raise ValueError('missing move definition')
            refs+=n
            arrays=[vals]
            for name in ('EDamage','MDamage','Score'):
                arrays.append([int(g[f'{name}{k}']) for k in range(1,n+1)])
            padded=['{'+','.join(str(v) for v in vls+[0]*(4-n))+'}' for vls in arrays]
            lines.append('    {'+str(int(g['StatusID']))+','+str(n)+','+','.join(padded)+'},')
        lines.append('  },')
    lines+=['};',f'const size_t wf_2012_roster_count = {len(characters)};','']
    out.write_text('\n'.join(lines))
    return len(characters),refs
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--registry',type=Path,required=True)
    p.add_argument('--moves',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
    a=p.parse_args();print('Generated roster move bank:',build(a.registry,a.moves,a.out))
