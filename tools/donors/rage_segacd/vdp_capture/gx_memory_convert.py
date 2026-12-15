#!/usr/bin/env python3
"""Convert raw little-endian Genesis Plus GX VRAM/CRAM snapshots into Sega VDP bus format.

GX internally stores each VRAM word as a host-native uint16 and each CRAM entry
as 9 packed bits (BBB GGG RRR) in a host-native uint16. The sprite renderer uses
big-endian original-bus VRAM words and canonical Sega CRAM bits.
"""
import argparse
import json
from pathlib import Path

def convert(vram,cram):
    if len(vram)!=65536 or len(cram)!=128:
        raise ValueError("VRAM must be 65536 bytes and CRAM must be 128 bytes")
    native=bytearray(65536)
    native[::2]=vram[1::2]
    native[1::2]=vram[::2]
    palette=bytearray(128)
    for i in range(64):
        packed=cram[2*i] | (cram[2*i+1]<<8)
        bus=((packed&0x1c0)<<3)|((packed&0x38)<<2)|((packed&7)<<1)
        palette[2*i:2*i+2]=bus.to_bytes(2,"big")
    return bytes(native),bytes(palette)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--vram-native",type=Path,required=True)
    p.add_argument("--cram-native",type=Path,required=True)
    p.add_argument("--out-prefix",type=Path,required=True)
    a=p.parse_args()
    v,c=convert(a.vram_native.read_bytes(),a.cram_native.read_bytes())
    a.out_prefix.parent.mkdir(parents=True,exist_ok=True)
    (a.out_prefix.parent/(a.out_prefix.name+".vram")).write_bytes(v)
    (a.out_prefix.parent/(a.out_prefix.name+".cram")).write_bytes(c)
    (a.out_prefix.parent/(a.out_prefix.name+".format.json")).write_text(json.dumps({
      "source":"Genesis Plus GX native little endian host VDP memory",
      "output":"canonical big endian VDP VRAM and CRAM bus",
      "sat_base":"use same-frame .meta.json satb value, never invent"},indent=2)+"\n")
    print("Converted native GX VRAM/CRAM into original Sega VDP bus encoding")
if __name__=="__main__":main()
