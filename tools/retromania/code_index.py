#!/usr/bin/env python3
"""Read-only GameMaker CODE size/symbol cross-index. Exports NO bytecode."""
import argparse
import json
from pathlib import Path
import struct
from reference_audit import chunks, u32

CANDIDATES = (
    "state_wrestler_kick_out", "state_wrestler_pin",
    "state_wrestler_pinned", "state_wrestler_sunset_flip_pin",
    "state_wrestler_wrestlefest_dogpile_pin",
    "state_wrestler_climb_cage", "state_wrestler_hit_cage",
    "state_wrestler_on_cage", "state_wrestler_performing_cage_slam",
    "state_wrestler_performing_reversal_irish_whip",
    "scr_returnStartingPinBreakoutPoints", "scr_knockDownSetRecovery",
    "scr_AICheckForDogpile",
)
def read_index(data):
    layout = chunks(data)
    code = [x for x in layout if x[0] == "CODE"]
    strg = [x for x in layout if x[0] == "STRG"]
    if len(code) != 1 or len(strg) != 1:
        raise ValueError("CODE or STRG chunk missing or ambiguous")
    _, start, length = code[0]
    _, string_start, string_length = strg[0]
    stop = start + length
    count = u32(data, start)
    if count > 1000000 or start+4+4*count > stop:
        raise ValueError("CODE table bounds")
    found = {}
    for i in range(count):
        record = u32(data, start+4+i*4)
        if record < start+4+4*count or record+20 > stop:
            raise ValueError("CODE record pointer outside chunk")
        nameptr, byte_len, _, rel, _ = struct.unpack_from("<IIIiI", data, record)
        byte_start = record+12+rel
        if byte_len > length or byte_start < start or byte_start+byte_len > stop:
            raise ValueError("CODE bytecode bounds")
        if not string_start <= nameptr < string_start+string_length:
            raise ValueError("CODE name pointer outside STRG")
        name = data[nameptr:min(nameptr+180,string_start+string_length)].split(b"\0",1)[0]
        try:
            decoded=name.decode("utf-8")
        except UnicodeDecodeError:
            continue
        if decoded.startswith("gml_Script_") and any(x in decoded for x in CANDIDATES):
            found[decoded] = {
                "compiled_bytecode_bytes": byte_len,
                "code_address": hex(byte_start),
            }
    return {
        "total_code_records": count,
        "matched_script_records": len(found),
        "selected_compiled_scripts": dict(sorted(found.items())),
        "qualifier": "Compiled bytecode presence and size; not validated execution or timing."
    }
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("data_win",type=Path)
    p.add_argument("--out",type=Path)
    args=p.parse_args()
    result=json.dumps(read_index(args.data_win.read_bytes()),indent=2)
    if args.out:
        args.out.write_text(result+"\n",encoding="utf-8")
    else:
        print(result)
if __name__=="__main__":
    main()
