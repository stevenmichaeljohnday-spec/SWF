"""Generate a synthetic tiny modern GameMaker resource; zero donor code/data."""
from pathlib import Path
from struct import pack
from subprocess import run
import argparse

def chunk(tag, payload):
    return tag.encode('ascii') + pack('<I', len(payload)) + payload

# Each chunk generated in a two-pass layout to establish absolute ptrs.
strg = bytearray(pack('<I', 2)+b'\0'*8)
name1 = 4+8+4
strg += pack('<I', 21)+b'spr_TestKickOutOfPin\0'
name2 = len(strg)+4
strg += pack('<I', 10)+b'test_group\0'
# Correct lengths refer to actual bytes; values in the STRG record itself are only metadata.
strg[12:16] = pack('<I', len(b'spr_TestKickOutOfPin'))
strg[len(strg)-len(b'test_group\0')-4:len(strg)-len(b'test_group\0')] = pack('<I',len(b'test_group'))
# Chunk placements start at offset 8.
base_strg=16
base_tpag=base_strg+len(strg)+8
base_sprt=base_tpag+4+4+22+8
base_txtr=base_sprt+4+4+88+4+4+8
base_tgin=base_txtr+4+4+28+8
name_ptr=base_strg+name1
group_name_ptr=base_strg+name2
page_ptr=base_tpag+8
sprite_ptr=base_sprt+8
group_ptr=base_tgin+12
strg[4:8]=pack('<I',name_ptr);strg[8:12]=pack('<I',group_name_ptr)
tpag=pack('<II',1,page_ptr)+pack('<11H',2,3,30,48,4,8,30,48,64,64,0)
sprite=bytearray(88+4+4)
sprite[0:4]=pack('<I',name_ptr)
sprite[4:12]=pack('<II',64,64)
sprite[84:88]=pack('<I',1)
sprite[88:92]=pack('<I',page_ptr)
sprt=pack('<II',1,sprite_ptr)+sprite
txtr=pack('<II',1,base_txtr+8)+bytes(28)
grp=pack('<9I',group_name_ptr,0,0,2,0,0,0,0,0)+pack('<II',1,0)
tgin=pack('<II',1,1)+pack('<I',group_ptr)+grp
chunks=chunk('STRG',strg)+chunk('TPAG',tpag)+chunk('SPRT',sprt)+chunk('TXTR',txtr)+chunk('TGIN',tgin)
# Assert pointer arithmetic and strict baseline before emitting.
assert base_tpag==16+len(strg)+8
assert base_sprt==base_tpag+len(tpag)+8
assert base_txtr==base_sprt+len(sprt)+8
assert base_tgin==base_txtr+len(txtr)+8
assert group_ptr==base_tgin+12
assert sprite_ptr==base_sprt+8
p=Path(__file__).parent/'synthetic_modern_sprt_tpag.win'
p.write_bytes(b'FORM'+pack('<I',len(chunks))+chunks)
print('created fixture',str(p),p.stat().st_size)
