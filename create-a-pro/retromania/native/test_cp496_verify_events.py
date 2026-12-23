#!/usr/bin/env python3
"""CP496 independent native trace verifier synthetic mismatch regression."""
from pathlib import Path
from tempfile import TemporaryDirectory
from cp496_verify_events import verify
with TemporaryDirectory() as temp:
    root=Path(temp);events=root/'fixture.csv';trace=root/'fixture.log'
    events.write_text("""frame,slot,kind,old,new,wrestler,opponent,partner,state,move,reaction
6,0,3,1,5,3,2,2,5,7,0
6,0,4,0,7,3,2,2,5,7,0
6,0,8,-1,2,3,2,2,5,7,0
6,2,5,0,3,9,0,0,0,0,3
6,2,6,100,92,9,0,0,0,0,3
6,2,7,0,4,9,0,0,0,0,3
6,2,10,0,1,9,0,0,0,0,3
""")
    trace.write_text("""tr f0004 o0 st=0001 mv=00 rc=00 pn=-1 hp2=0 pin=0 op=2
tr f0004 o2 st=0000 mv=00 rc=00 pn=0 hp2=100 pin=0 op=0
tr f0005 o0 st=0005 mv=07 rc=00 pn=2 hp2=0 pin=0 op=2
tr f0005 o2 st=0000 mv=00 rc=03 pn=0 hp2=92 pin=1 op=0
""")
    assert verify(events,trace)['crosschecked_deltas']==6
    events.write_text(events.read_text().replace('6,2,6,100,92','6,2,6,100,91'))
    try:verify(events,trace)
    except AssertionError:pass
    else:raise AssertionError('corrupted native health accepted')
print('CP496 PASS independent native trace and corruption refusal')
