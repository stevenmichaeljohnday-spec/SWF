#!/usr/bin/env python3
"""CP457: fail-closed capture/session audit over CP455 raw MAME snapshot format.

This certifies only source archive integrity and immutable RAM frame consistency.
It intentionally NEVER certifies running game, player identity, collision,
animation semantic labels or artwork treatment from a manifest alone.
"""
import argparse
import hashlib
import json
import re
import zipfile
from pathlib import Path

EXPECTED_ROM_SHA = "93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6"
CHIP_LAYOUT = {
    "24ac-06.34":131072,
    "24ad-07.35":131072,
    "24ab-0.12":32768,
    "24a9-0.46":131072,
    "24j8-0.45":131072,
    "24aa-0.58":131072,
    "c951.114":524288,
    "24j4-0.115":262144,
    "24j5-0.116":262144,
    "c950.117":524288,
    "24j2-0.118":262144,
    "24j3-0.119":262144,
    "24j7-0.113":262144,
    "24j6-0.112":262144,
}
NAME = re.compile(r"(sprite|palette)_([0-9]{6})\.bin\Z")

def digest(data):
    return hashlib.sha256(data).hexdigest()

def audit_rom(path):
    path = Path(path)
    if not path.is_file() or path.is_symlink():
        raise ValueError("ROM path absent or symlink")
    sha = digest(path.read_bytes())
    if sha != EXPECTED_ROM_SHA:
        raise ValueError("source ROM SHA mismatch; refusing unrelated/modified source")
    with zipfile.ZipFile(path) as z:
        files = {i.filename: i for i in z.infolist()}
        if set(files) != set(CHIP_LAYOUT):
            raise ValueError("incorrect ROM members")
        if any(files[k].file_size != n for k,n in CHIP_LAYOUT.items()):
            raise ValueError("incorrect source chip lengths")
        if z.testzip() is not None:
            raise ValueError("source ROM has bad ZIP CRC")
        chips = {name:{"size":len(z.read(name)), "sha256":digest(z.read(name)),
                       "crc32":f"{files[name].CRC:08x}"} for name in sorted(CHIP_LAYOUT)}
    return {"rom_variant":"basic_fun_wwe17", "rom_archive_sha256":sha,
            "chip_count":len(chips), "chips":chips,
            "mame_original_set_match":False}

def audit_capture(directory, rom_path, expected_frames=None):
    root=Path(directory).resolve()
    if not root.is_dir():raise ValueError("capture directory missing")
    rom=audit_rom(rom_path)
    manifest=root/'manifest.ndjson'
    if manifest.is_symlink() or not manifest.is_file():raise ValueError("manifest absent/symlink")
    raw=manifest.read_bytes()
    if len(raw)>500000 or not raw.endswith(b"\n") or b"\r" in raw:
        raise ValueError("invalid or incomplete capture manifest")
    entries=[json.loads(line) for line in raw.decode("utf-8").splitlines()]
    if len(entries)<3:raise ValueError("manifest missing header/frames/footer")
    header=entries[0]
    contract={"schema":1,"type":"header","driver":"wwfsstaru7",
              "sprite_address":"0x100000","sprite_bytes":1024,
              "palette_address":"0x140000","palette_bytes":768,
              "clock":"emulated_time_us"}
    if any(header.get(k)!=v for k,v in contract.items()) or header.get("screen_flipped") is not None:
        raise ValueError("invalid source capture header")
    frames=entries[1:-1]
    if len(frames)>3600 or not frames or (expected_frames is not None and len(frames)!=expected_frames):
        raise ValueError("incorrect frame count")
    if entries[-1].get("type")!="footer" or entries[-1].get("total_frames")!=len(frames):
        raise ValueError("capture footer missing")
    prior=-1;prev_sprite=None;prev_pal=None;results=[];changed=0;palette_changed=0;nonempty=0
    for i,frame in enumerate(frames):
        if frame.get("type")!="frame" or type(frame.get("index")) is not int or frame["index"]!=i:
            raise ValueError("frame reordering")
        stamp=frame.get("emulated_us")
        if type(stamp) is not int or stamp<=prior:raise ValueError("nonmonotonic/invalid timestamps")
        prior=stamp
        raw_snapshots={}
        for kind,nbytes in (("sprite",1024),("palette",768)):
            name=frame.get(kind+"_file")
            if type(name)!=str or not NAME.fullmatch(name) or name!=f"{kind}_{i:06d}.bin":
                raise ValueError("unsafe frame file name")
            p=root/name
            if p.is_symlink() or not p.is_file() or p.stat().st_size!=nbytes:
                raise ValueError("missing, symlink or incorrect-size RAM frame")
            raw_snapshots[kind]=p.read_bytes()
        sprite=raw_snapshots["sprite"];palette=raw_snapshots["palette"]
        if any(sprite[j+3]&1 for j in range(0,1020,10)):
            nonempty+=1
        sd=digest(sprite);pd=digest(palette)
        sc=(prev_sprite is not None and sd!=prev_sprite)
        pc=(prev_pal is not None and pd!=prev_pal)
        changed+=sc;palette_changed+=pc
        results.append({"frame":i,"emulated_us":stamp,"sprite_sha256":sd,
            "palette_sha256":pd,"sprite_changed":sc,"palette_changed":pc})
        prev_sprite=sd;prev_pal=pd
    # Deliberately no claim MAME ran; the manifest and content could be mocked.
    return {"schema":1,"checkpoint":"CP457","source_rom":rom,
       "capture_dir":"external_supplied_source","capture_manifest_sha256":digest(raw),
       "frame_count":len(frames),"sprite_change_transitions":changed,
       "palette_change_transitions":palette_changed,
       "frames_with_enabled_sprite_records":nonempty,
       "timestamps_source":"manifest_claim_unverified","original_mame_run_certified":False,
       "source_sprite_pose_certified":False,"artistically_approved_treatment_d":False,
       "independent_gameplay_certified":False,"frames":results}

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("--capture",required=True,type=Path)
    ap.add_argument("--rom",required=True,type=Path)
    ap.add_argument("--out",required=True,type=Path)
    ap.add_argument("--expected-frames",type=int)
    a=ap.parse_args()
    if a.out.exists():raise ValueError("refusing report overwrite")
    output=audit_capture(a.capture,a.rom,a.expected_frames)
    a.out.write_text(json.dumps(output,indent=2)+"\n")
    print(f"Validated {output['frame_count']} snapshots; original gameplay certification remains false")

if __name__=="__main__":main()
