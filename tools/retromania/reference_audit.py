#!/usr/bin/env python3
"""Read-only GameMaker data.win metadata audit. No donor assets or code exported."""
import argparse
import hashlib
import json
from pathlib import Path
import struct

def u32(data, pos):
    if pos < 0 or pos + 4 > len(data):
        raise ValueError("truncated integer")
    return struct.unpack_from("<I", data, pos)[0]

def chunks(data):
    if len(data) < 8 or data[:4] != b"FORM" or u32(data, 4) != len(data)-8:
        raise ValueError("invalid FORM header")
    pos, out = 8, []
    while pos < len(data):
        if pos + 8 > len(data):
            raise ValueError("truncated chunk")
        tag = data[pos:pos+4]
        size = u32(data, pos+4)
        if not all(32 <= c <= 126 for c in tag) or pos+8+size > len(data):
            raise ValueError("invalid chunk tag or bounds")
        out.append((tag.decode("ascii"), pos+8, size))
        pos += 8+size
    return out

def symbols(data, layout):
    hits = [c for c in layout if c[0] == "STRG"]
    if len(hits) != 1:
        raise ValueError("STRG chunk absent or ambiguous")
    _, start, size = hits[0]
    count = u32(data, start)
    if count > 1000000 or start + 4 + 4*count > start+size:
        raise ValueError("STRG table bounds")
    names = []
    for i in range(count):
        off = u32(data, start+4+4*i)
        if not start <= off <= start+size-4:
            raise ValueError("STRG offset outside chunk")
        n = u32(data, off)
        if n > 8192 or off+4+n > start+size:
            continue
        try:
            name = data[off+4:off+4+n].rstrip(b"\0").decode("utf-8")
        except UnicodeDecodeError:
            continue
        if name:
            names.append(name)
    return names, count

def audit(data):
    layout = chunks(data)
    names, declared = symbols(data, layout)
    states = sorted({s for s in names if s.startswith("gml_Script_state_wrestler_") and len(s) < 150})
    selected = {
        "kickout": ["kick_out"],
        "pin": ["_pin", "_pinned", "sunset_flip_pin", "dogpile_pin"],
        "reversal": ["reversal"],
        "cage": ["cage"],
        "grapple": ["grapple"],
        "wrestlefest": ["wrestlefest"],
    }
    evidence = {}
    for family, terms in selected.items():
        matched = [s for s in states if any(t in s.lower() for t in terms)]
        evidence[family] = {"symbol_count": len(matched), "examples": matched[:20]}
    return {
        "format": "GameMaker FORM",
        "byte_count": len(data),
        "sha256": hashlib.sha256(data).hexdigest(),
        "chunks": [{"tag": tag, "bytes": size} for tag,_,size in layout],
        "declared_strings": declared,
        "decoded_strings": len(names),
        "wrestler_state_symbol_count": len(states),
        "mechanics": evidence,
        "evidence_level": "symbol names, not verified runtime mechanics",
        "limitations": "no input-window, animation timing, damage, collision or recovery certification"
    }

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("file", type=Path)
    p.add_argument("--out", type=Path)
    args = p.parse_args()
    report = json.dumps(audit(args.file.read_bytes()), indent=2)
    if args.out:
        args.out.write_text(report+"\n", encoding="utf-8")
    else:
        print(report)

if __name__ == "__main__":
    main()
