#!/usr/bin/env python3
"""Fail-closed evidence acceptance for one independent wrestler sprite.

Acceptance requires exact source, staged image, native pak, native frame, and
engine regression evidence. This validates provenance, not anatomical quality.
"""
import argparse
import hashlib
import json
from pathlib import Path


def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def validate(record, root):
    errors = []
    files = record.get("files")
    if not isinstance(files, dict):
        return ["files section missing"]
    for kind in ("source", "staged", "reference", "package", "native_frame",
                 "native_log", "gameplay_log", "regression_log"):
        item = files.get(kind, {})
        path = root / item.get("path", "")
        expected = item.get("sha256")
        if not isinstance(expected, str) or len(expected) != 64 or not path.is_file():
            errors.append(f"{kind} missing or missing digest")
        elif digest(path) != expected:
            errors.append(f"{kind} checksum mismatch")
    if errors:
        return errors
    pose = record.get("pose")
    if not isinstance(pose, int) or not 0 <= pose < 1024 or record.get("wrestler") != 12:
        return ["invalid Savage pose identity"]
    if record.get("visual_reviewed") is not True or len(record.get("visual_review_note", "")) < 24:
        errors.append("explicit anatomical visual review missing")
    with (root / files["native_frame"]["path"]).open("rb") as fh:
        if fh.read(3) != b"P6\n":
            errors.append("native screenshot is not engine PPM")
    log = (root / files["native_log"]["path"]).read_text(errors="replace")
    if f"wrestler=12 pose={pose} " not in log or "IDENTITY BLOCK" in log:
        errors.append("native pose missing or identity blocked")
    if "package: wrestler 12 poses loaded from pak" not in log:
        errors.append("native package not loaded")
    gameplay = (root / files["gameplay_log"]["path"]).read_text(errors="replace")
    if "engine: 4800 frames" not in gameplay or "IDENTITY BLOCK" in gameplay:
        errors.append("4,800-frame gameplay smoke not verified")
    regression = (root / files["regression_log"]["path"]).read_text(errors="replace")
    if "selftest: 1200 frames digest 74c7ed06cbd31352" not in regression:
        errors.append("original engine regression digest mismatch")
    if record.get("status") != "proposed_for_acceptance":
        errors.append("wrong candidate review state")
    return errors


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("manifest", type=Path)
    parser.add_argument("--root", type=Path, default=Path("."))
    args = parser.parse_args()
    try:
        errors = validate(json.loads(args.manifest.read_text()), args.root)
    except (OSError, ValueError, TypeError) as exc:
        errors = [str(exc)]
    print(json.dumps({"accepted": not errors, "errors": errors}, indent=2))
    return 0 if not errors else 1


if __name__ == "__main__":
    raise SystemExit(main())
