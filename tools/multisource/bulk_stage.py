#!/usr/bin/env python3
"""CP442: lossless, source-aware multi-game batch art/feature staging.

Works exclusively on private, user-supplied 2012 SST archives and 1989
source-verified stage archives, plus text-only RetroMania symbolic evidence.
Never invents move IDs, native sprites, frame cadence or wrestler identities.
"""
from __future__ import annotations
import argparse
import hashlib
import io
import json
import re
import struct
import zipfile
from collections import Counter, defaultdict
from pathlib import Path
from PIL import Image, ImageDraw

SOURCE_2012 = "wf2012"
SOURCE_1989 = "superstars1989"
SOURCE_RETRO = "retromania"
SST_FIXED = 276
MAX_SST_SIDE = 2048
CATEGORIES = (
    ("presentation", ("victory", "intro", "taunt", "entrance", "celebrat", "pose")),
    ("tag", ("tag ", "tag(", "tagin", "tagout", "tag_", "tag in", "tag out")),
    ("weapon", ("weapon", "chair", "bat", "table")),
    ("kickout_pin", ("kickout", "kick_out", "pinbreak", "pin_break", "sunsetpin")),
    ("submission", ("submission", "headlock", "lock", "clutch", "hold", "camel", "scorpion", "sharpshooter")),
    ("reversal", ("reversal", "reverse", "counter", "anti restrain", "escape")),
    ("locomotion", ("walk", "run", "airborne", "idle", "stance", "tired", "jump", "turn", "climb")),
    ("aerial", ("diving", "dropkick", "splash", "elbow", "moonsault", "frog", "missile", "suicide")),
    ("grapple_throw", ("slam", "suplex", "driver", "bomb", "buster", "neckbreak", "backbreak", "drop", "tombstone", "attack")),
    ("strike", ("kick", "punch", "chop", "clothesline", "lariat", "uppercut", "forearm", "headbutt", "stomp")),
)
RETRO_STATES = [
    ("gml_Script_state_wrestler_kick_out", "kickout_pin"),
    ("gml_Script_state_wrestler_pin", "kickout_pin"),
    ("gml_Script_state_wrestler_pinned", "kickout_pin"),
    ("gml_Script_state_wrestler_sunset_flip_pin", "kickout_pin"),
    ("gml_Script_state_wrestler_wrestlefest_dogpile_pin", "kickout_pin"),
    ("gml_Script_state_wrestler_performing_reversal_irish_whip", "reversal"),
    ("gml_Script_state_wrestler_climb_cage", "environment"),
    ("gml_Script_state_wrestler_hit_cage", "environment"),
    ("gml_Script_state_wrestler_on_cage", "environment"),
    ("gml_Script_state_wrestler_performing_cage_slam", "environment"),
    ("gml_Script_state_wrestler_grapple_cobra_clutch", "submission"),
]


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def classify(name: str) -> str:
    normalized = re.sub(r"[^a-z0-9]+", " ", name.lower())
    compact = normalized.replace(" ", "")
    for category, fragments in CATEGORIES:
        if any(fragment in normalized or fragment.replace(" ", "") in compact for fragment in fragments):
            return category
    return "unclassified"


def group_name(name: str) -> str:
    stem = Path(name).stem
    stem = re.sub(r"(?:\s*\(\s*\d+\s*\)|[_\- ]+\d{1,3})$", "", stem)
    stem = re.sub(r"\s+", " ", stem.replace("_", " ")).strip()
    return stem.lower()


INDEX_MASK_128 = bytes.maketrans(bytes(range(256)), bytes(x & 127 for x in range(256)))

def decode_sst(data: bytes) -> Image.Image:
    if len(data) < SST_FIXED or data[:6] != b"\0tss\1\0":
        raise ValueError("invalid SST signature/size")
    variant = int.from_bytes(data[6:8], "little")
    if variant not in (0x4B6D, 0x0068):
        raise ValueError("unsupported SST subtype")
    width, height = struct.unpack_from("<II", data, 8)
    if not width or not height or width > MAX_SST_SIDE or height > MAX_SST_SIDE:
        raise ValueError("invalid SST dimensions")
    if struct.unpack_from("<H", data, 16)[0] != 0x43:
        raise ValueError("unsupported SST colour format")
    if len(data) != SST_FIXED + width * height:
        raise ValueError("SST payload geometry mismatch")
    colors = struct.unpack_from("<128H", data, 20)
    rgba_palette = [((v >> 12 & 15)*17, (v >> 8 & 15)*17,
                     (v >> 4 & 15)*17, (v & 15)*17) for v in colors]
    # C CP399 decoder uses index & 127. Keep source pixel positions untouched.
    # CP399 equivalent &127 palette lookup, Pillow performs 4-channel conversion in C.
    indexed = Image.frombytes("P", (width, height), data[SST_FIXED:].translate(INDEX_MASK_128))
    rgba_palette = bytes(component for pixel in (rgba_palette + [(0,0,0,0)] * 128)
                         for component in pixel)
    indexed.putpalette(rgba_palette, rawmode="RGBA")
    return indexed.convert("RGBA")


def scale41(n: int) -> int:
    return max(1, (n * 41 + 50) // 100)


def validate_archive_name(name: str) -> None:
    p = Path(name)
    if p.is_absolute() or ".." in p.parts or "\\" in name:
        raise ValueError("unsafe archive path")


def stage_2012(source_zip: Path | bytes, actor: str, private_out: Path,
               emit_frames: bool, source_label: str | None = None,
               bundle: zipfile.ZipFile | None = None):
    rows, groups, errors, previews = [], defaultdict(list), [], []
    with zipfile.ZipFile(io.BytesIO(source_zip) if isinstance(source_zip,bytes) else source_zip) as z:
        for member in sorted(z.infolist(), key=lambda m: m.filename.casefold()):
            if member.is_dir():
                continue
            validate_archive_name(member.filename)
            if not member.filename.lower().endswith(".sst"):
                errors.append({"source": member.filename, "reason": "unexpected source type"})
                continue
            payload = z.read(member)
            try:
                source_image = decode_sst(payload)
            except (ValueError, MemoryError) as exc:
                errors.append({"source": member.filename, "reason": str(exc)})
                continue
            width, height = source_image.size
            family = classify(member.filename)
            g = group_name(member.filename)
            slug = hashlib.sha256((actor + "\0" + member.filename).encode("utf-8")).hexdigest()[:16]
            relative = f"private-wf2012/frames/{slug}.png"
            row = {"source": SOURCE_2012, "asset": member.filename,
                   "asset_sha256": digest(payload), "source_dimensions": [width, height],
                   "scale_percent": 41, "staged_dimensions": [scale41(width), scale41(height)],
                   "candidate_family": family, "sequence_key": g,
                   "evidence": "decoded_source_pixels", "native_move_id": None,
                   "native_playable": False, "timing_certified": False,
                   "actor": actor, "source_archive": source_label or source_zip.name,
                   "private_frame_path": relative if (emit_frames or bundle) else None,
                   "private_frame_bundle": Path(bundle.filename).name if bundle else None}
            rows.append(row)
            groups[g].append(member.filename)
            if emit_frames or bundle:
                # Nearest-neighbour source pixels, never AI or interpolated pixels.
                staged = source_image.resize((scale41(width), scale41(height)), Image.Resampling.NEAREST)
                if emit_frames:
                    target = private_out / relative
                    target.parent.mkdir(parents=True, exist_ok=True)
                    staged.save(target, "PNG", optimize=True)
                if bundle:
                    png = io.BytesIO()
                    staged.save(png, "PNG", optimize=False)
                    bundle.writestr(relative, png.getvalue(), compress_type=zipfile.ZIP_STORED)
                if len(previews) < 40 and (len(rows) == 1 or len(rows) % 12 == 0):
                    previews.append((member.filename, staged.copy()))
    if errors:
        raise ValueError(f"SST batch contains {len(errors)} rejected files: {errors[:5]}")
    return rows, groups, previews


def stage_1989(source_zip: Path, private_out: Path):
    actors, native_paks, crops = [], [], []
    with zipfile.ZipFile(source_zip) as z:
        for i, (name, slot, original) in enumerate([
            ("Andre the Giant", 20, "original-1989-source/andre_original_49x102.png"),
            ("Hulk Hogan", 21, "original-1989-source/hogan_original_44x87.png"),
        ]):
            data = z.read(original)
            image = Image.open(io.BytesIO(data)).convert("RGBA")
            packpath = "native-paks/%d_%s.pak" % (slot, "Andre" if slot == 20 else "Hogan_dual_palette")
            pack = z.read(packpath)
            actors.append({"source": SOURCE_1989, "actor": name, "candidate_slot": slot,
                           "source_rgba_dimensions": list(image.size),
                           "source_asset_sha256": digest(data),
                           "source_art_reviewed": True, "native_pack_present": True,
                           "source_animation_sequences_complete": False,
                           "native_playable": False, "palette_strategy": "source-original single bank" if slot==20 else "source-original dual-bank"})
            native_file = private_out / "private-wf1989" / "wrestlers" / f"{slot:02d}.pak"
            native_file.parent.mkdir(parents=True, exist_ok=True)
            native_file.write_bytes(pack)
            source_image = private_out / "private-wf1989" / "source" / Path(original).name
            source_image.parent.mkdir(parents=True, exist_ok=True)
            source_image.write_bytes(data)
            native_paks.append({"actor": name, "slot": slot, "pack_sha256": digest(pack),
                                "size": len(pack), "private_pack_path": str(native_file.relative_to(private_out)),
                                "full_animation_sequence": False, "native_playable": False})
            crops.append((name, image))
        cp435 = z.read("predecessor/SWF_CP435_Superstars_Bulk_Native_Source_Intake.zip")
        with zipfile.ZipFile(io.BytesIO(cp435)) as prior:
            manifest = json.loads(prior.read("source-intake/cp435_source_intake_manifest.json"))
            for row in manifest["actors"]:
                if not any(a["actor"].casefold() == row["name"].casefold() for a in actors):
                    actors.append({"source": SOURCE_1989, "actor": row["name"],
                                   "candidate_slot": row["candidate_slot"],
                                   "source_art_reviewed": False, "native_pack_present": False,
                                   "source_animation_sequences_complete": False,
                                   "native_playable": False,
                                   "reason": "source poses not authenticated"})
    return actors, native_paks, crops


def retro_evidence(optional_data_win: Path | None):
    if optional_data_win is None:
        return ([{"source": SOURCE_RETRO, "source_symbol": symbol,
                 "candidate_family": family, "evidence": "recovered GameMaker symbol only",
                 "native_move_id": None, "native_playable": False,
                 "source_timing_measured": False} for symbol, family in RETRO_STATES],
                "CP419 prior reviewed symbol-name catalogue only")
    # Bounded STRG walk, same format as the CP419 read-only audit. Never run the donor.
    data = optional_data_win.read_bytes()
    if not 8 <= len(data) <= 300_000_000 or data[:4] != b"FORM" or struct.unpack_from("<I",data,4)[0] != len(data)-8:
        raise ValueError("invalid GameMaker FORM input")
    chunks = []
    cursor = 8
    while cursor < len(data):
        if cursor+8 > len(data): raise ValueError("truncated GameMaker chunk")
        tag = data[cursor:cursor+4]
        length = struct.unpack_from("<I",data,cursor+4)[0]
        if cursor+8+length > len(data): raise ValueError("out of range GameMaker chunk")
        chunks.append((tag,cursor+8,length))
        cursor += 8+length
    strg = [(s,n) for t,s,n in chunks if t==b"STRG"]
    if len(strg)!=1: raise ValueError("missing/ambiguous STRG chunk")
    off,n=strg[0]
    if n<4: raise ValueError("invalid STRG")
    count=struct.unpack_from("<I",data,off)[0]
    if count > 1_000_000 or off+4+4*count > off+n: raise ValueError("bad STRG count")
    names=set()
    for i in range(count):
        ptr=struct.unpack_from("<I",data,off+4+4*i)[0]
        if ptr < off or ptr + 4 > off+n: raise ValueError("bad STRG offset")
        length=struct.unpack_from("<I",data,ptr)[0]
        if length > 8192 or ptr+4+length > off+n: continue
        try: symbol=data[ptr+4:ptr+4+length].rstrip(b"\0").decode("utf-8")
        except UnicodeDecodeError: continue
        if symbol.startswith("gml_Script_state_wrestler_") and len(symbol)<150:
            names.add(symbol)
    family_keywords = (("kickout_pin", ("pin","kick_out","kickout","pinned")),
                       ("reversal", ("reversal", "counter")),
                       ("environment", ("cage", "table", "weapon", "ring")),
                       ("submission", ("clutch", "hold", "submission", "lock")),
                       ("locomotion", ("walk", "run", "climb", "move")),
                       ("grapple_throw", ("grapple", "throw", "slam", "suplex")),
                       ("strike", ("kick", "punch", "strike")),
                       ("presentation", ("taunt", "victory")))
    rows=[]
    for symbol in sorted(names):
        low=symbol.lower()
        family=next((cat for cat,keys in family_keywords if any(t in low for t in keys)),"unclassified")
        rows.append({"source":SOURCE_RETRO, "source_symbol":symbol, "candidate_family":family,
                     "evidence":"original GameMaker STRG decoded; runtime semantics unverified",
                     "native_move_id":None,"native_playable":False,"source_timing_measured":False})
    return rows,"raw GameMaker STRG metadata audited, not gameplay execution"


def make_sheet(private_out: Path, samples: list, crops: list):
    # Conventional original-pixel contact sheet (not generated or invented art).
    size = (8 * 176, 6 * 175)
    sheet = Image.new("RGB", size, (25, 27, 33))
    draw = ImageDraw.Draw(sheet)
    items = [(f"1989 {label}", im) for label, im in crops] + [(f"2012 {label}", im) for label, im in samples]
    for idx, (name, im) in enumerate(items[:48]):
        x,y = (idx%8)*176, (idx//8)*175
        im.thumbnail((154, 134), Image.Resampling.NEAREST)
        if im.mode != "RGBA": im=im.convert("RGBA")
        sheet.paste(im, (x+(176-im.width)//2, y+2), im)
        draw.text((x+4,y+142), name[:25], fill=(245,245,245))
    out = private_out / "cp442_original_source_contact_sheet.png"
    sheet.save(out, "PNG")
    return out



def key64(text: str) -> int:
    return int.from_bytes(hashlib.sha256(text.encode("utf-8")).digest()[:8], "big") or 1

FAMILY_CODES = {name: number for number, name in enumerate(
    ("locomotion", "strike", "grapple_throw", "aerial", "submission", "reversal",
     "kickout_pin", "tag", "weapon", "environment", "presentation", "unclassified", "artwork"), 1)}

def emit_native_bulk_tsv(dest: Path, frames, actors, retro):
    lines=["# CP442 source staging only. No native gameplay acceptance claim."]
    def add(src,actor,asset,family,evidence,scale,width,height):
        lines.append("\t".join(str(x) for x in (
            src,FAMILY_CODES[family],evidence,scale,width,height,
            key64(f"{src}:{actor}"),key64(f"{src}:{actor}:{asset}"),0)))
    for row in frames:
        add(4,row["actor"],row["asset"],row["candidate_family"],2,
            row["scale_percent"],*row["staged_dimensions"])
    for row in actors:
        ready=row["source_art_reviewed"]
        add(2,row["actor"],"reviewed_source_pose" if ready else "identity_only",
            "artwork" if ready else "unclassified", (2|4|32) if ready else 1,
            100 if ready else 0,
            *(row["source_rgba_dimensions"] if ready else (0,0)))
    for row in retro:
        add(5,"GameMaker global mechanic catalogue",row["source_symbol"],
            row["candidate_family"],1,0,0,0)
    dest.write_text("\n".join(lines)+"\n",encoding="utf-8")

def build(args):
    args.output.mkdir(parents=True, exist_ok=True)
    args.private.mkdir(parents=True, exist_ok=True)
    if len(args.wf2012)!=len(args.actor):
        raise ValueError("one explicit actor name required for each direct 2012 archive")
    frames=[]; groups={}; samples=[]; archive_refs=[]
    bundle_path=args.private/"CP442_2012_41percent_all_38.zip"
    bundle=zipfile.ZipFile(bundle_path,"w",allowZip64=True) if getattr(args,"emit_zip",False) else None
    def add_archive(source_zip,actor,source_label,source_hash):
        if not actor or any(x["actor"]==actor for x in archive_refs):
            raise ValueError("invalid/duplicate source actor label")
        these,by_name,sampled=stage_2012(source_zip,actor,args.private,args.emit_frames,source_label,bundle)
        frames.extend(these)
        groups[actor]={name: members for name,members in sorted(by_name.items())}
        samples.extend(sampled[:max(0,40-len(samples))])
        archive_refs.append({"actor":actor,"source_archive":source_label,
                             "archive_sha256":source_hash,"decoded_sst_files":len(these),
                             "animation_name_groups":len(by_name)})
    for source_zip, actor in zip(args.wf2012,args.actor):
        add_archive(source_zip,actor,source_zip.name,digest(source_zip.read_bytes()))
    for part in args.part:
        with zipfile.ZipFile(part) as outer:
            for member in sorted(outer.infolist(),key=lambda m:m.filename.casefold()):
                if not member.filename.endswith("/wrestler.zip"):
                    continue
                validate_archive_name(member.filename)
                parent=Path(member.filename).parent.name
                # Source folder includes an editorial tier prefix (00_, 01_, ...).
                # Preserve literal actor spelling; never infer from gameplay roster.
                actor=re.sub(r"^\d{2}_", "", parent)
                payload=outer.read(member)
                add_archive(payload,actor,part.name+":"+member.filename,digest(payload))
    if bundle:
        bundle.close()
        if len(frames)!=len(zipfile.ZipFile(bundle_path).namelist()):
            raise ValueError("incomplete private frame bundle")
    superstars, packs, crops = stage_1989(args.wf1989, args.private)
    retro,retro_detail = retro_evidence(args.retro_data_win)
    summary = {
        "schema": "swf.cp442.wholesale.v1", "mode": "source_provenance_only_not_native_gameplay",
        "source_2012": {"archives":archive_refs,"source_frames_decoded":len(frames),
                        "source_frames_bundled":len(frames) if bundle else 0,
                        "source_frame_bundle":bundle_path.name if bundle else None,
                        "sequence_groups":sum(len(v) for v in groups.values()),
                        "family_counts":dict(sorted(Counter(x["candidate_family"] for x in frames).items())),
                        "source_scale_percent":41},
        "source_1989": {"archive_sha256":digest(args.wf1989.read_bytes()),
                        "candidate_actors":len(superstars),
                        "verified_source_art_actors":sum(x["source_art_reviewed"] for x in superstars),
                        "verified_native_pack_files":len(packs), "complete_independent_playable_actors":0},
        "source_retro": {"named_symbols_in_this_reviewed_catalogue":len(retro),
                         "source_detail":retro_detail,
                         "declared_full_state_symbols_from_CP419":403,
                         "full_2012_and_retro_catalogues_not_claimed_from_partial_input":True},
        "native_content_newly_playable":False,
        "protected_gold_master_modified":False,"protected_cp380_modified":False,
        "royal_rumble_modified":False,
    }
    (args.output/"batch_summary.json").write_text(json.dumps(summary,indent=2,sort_keys=True)+"\n")
    (args.output/"wf2012_frame_index.json").write_text(json.dumps(frames,indent=2)+"\n")
    (args.output/"wf2012_sequence_groups.json").write_text(json.dumps(groups,indent=2)+"\n")
    (args.output/"wf1989_bulk_actors.json").write_text(json.dumps(superstars,indent=2)+"\n")
    (args.output/"wf1989_native_packages.json").write_text(json.dumps(packs,indent=2)+"\n")
    (args.output/"retro_reviewed_symbols.json").write_text(json.dumps(retro,indent=2)+"\n")
    emit_native_bulk_tsv(args.output / "wf_bulk_stage.tsv",frames,superstars,retro)
    (args.output/"source_capabilities.json").write_text(json.dumps({
        "schema":"swf.bulk-capability-catalogue.v1",
        "1989_art":superstars,"2012_animation_assets":frames,"retromania_symbolic_states":retro,
        "note":"Capability categories are search groupings only. Native gameplay requires independently verified mappings."
    },indent=2)+"\n")
    if args.emit_frames or bundle:
        make_sheet(args.private, samples, crops)
    print(json.dumps(summary,indent=2))
    return summary


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--wf2012",type=Path,action="append",default=[],help="repeat once per source wrestler")
    p.add_argument("--actor",action="append",default=[],help="explicit actor identity paired to --wf2012")
    p.add_argument("--wf1989",type=Path,required=True)
    p.add_argument("--output",type=Path,required=True)
    p.add_argument("--private",type=Path,required=True)
    p.add_argument("--emit-frames",action="store_true")
    p.add_argument("--emit-zip",action="store_true",help="bundle all 41% sprite PNGs into one private ZIP; avoids 23339 filesystem writes")
    p.add_argument("--retro-data-win",type=Path,help="optional original RetroMania data.win for 403-state STRG scan")
    p.add_argument("--part",type=Path,action="append",default=[],help="repeat original 2012 extracted app ZIP parts for all wrestler subarchives")
    build(p.parse_args())

if __name__=="__main__":
    main()
