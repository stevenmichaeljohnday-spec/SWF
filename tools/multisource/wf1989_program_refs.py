#!/usr/bin/env python3
"""Read-only, hash-gated Basic Fun M68000 absolute-address reference audit.
Only identifies plausible operand references. NOT function or frame decoding.
"""
import argparse,hashlib,json,zipfile
from pathlib import Path

ROM_SHA='fd51466c3e3be7312f08a708fad7e5923f5ff103bc93600f073924c3b7b56f96'
ARCHIVE_SHA='93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6'
TARGETS={'sprite_ram_base':0x100000,'palette_ram_base':0x140000}
# 68k known instruction encodings; accept only safe exact preceding opcode.
EXACT={0x41f9:'LEA abs.l,A0',0x43f9:'LEA abs.l,A1',
       0x45f9:'LEA abs.l,A2',0x47f9:'LEA abs.l,A3',
       0x49f9:'LEA abs.l,A4',0x4bf9:'LEA abs.l,A5',
       0x4df9:'LEA abs.l,A6',0x4ff9:'LEA abs.l,A7',
       0x203c:'MOVE.L imm,D0',0x223c:'MOVE.L imm,D1',
       0x243c:'MOVE.L imm,D2',0x263c:'MOVE.L imm,D3',
       0x283c:'MOVE.L imm,D4',0x2a3c:'MOVE.L imm,D5',
       0x2c3c:'MOVE.L imm,D6',0x2e3c:'MOVE.L imm,D7'}

def run(archive):
    path=Path(archive)
    if hashlib.sha256(path.read_bytes()).hexdigest()!=ARCHIVE_SHA:
        raise ValueError('unverified recovered Basic Fun ROM source')
    with zipfile.ZipFile(path) as z:
        even=z.read('24ac-06.34');odd=z.read('24ad-07.35')
    if len(even)!=0x20000 or len(odd)!=0x20000:raise ValueError('wrong main CPU chip sizes')
    data=bytearray(0x40000);data[::2]=even;data[1::2]=odd
    assert hashlib.sha256(data).hexdigest()==ROM_SHA
    found={}
    for label,addr in TARGETS.items():
        target=addr.to_bytes(4,'big');matches=[]
        for i in range(2,len(data)-4,2):
            if data[i:i+4]!=target:continue
            op=int.from_bytes(data[i-2:i],'big')
            if op in EXACT:
                matches.append(dict(operand_at=hex(i),instruction_at=hex(i-2),
                     opcode=hex(op),disassembly_opcode_only=EXACT[op],
                     context_hex=data[max(0,i-8):i+8].hex()))
        found[label]={'address':hex(addr),'aligned_immediate_address_anchors':matches}
    return dict(source='Basic Fun wwfsstaru7',maincpu_sha256=ROM_SHA,
        cpu='Motorola M68000 (even/odd ROM interleaving)',
        inspection_only=True,verified_function_control_flow=False,
        animation_schedule_recovered=False,anchors=found)

if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('archive');ap.add_argument('out')
    a=ap.parse_args();Path(a.out).write_text(json.dumps(run(a.archive),indent=2))
