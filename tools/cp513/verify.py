"""Verify the private archives without modifying them. Run from their directory."""
import hashlib
import json
from pathlib import Path
from zipfile import ZipFile

def check(data, spec):
    if len(data) != spec["bytes"] or hashlib.sha256(data).hexdigest() != spec["sha256"]:
        raise ValueError(spec.get("name", spec.get("path", "master")))

registry = json.loads((Path(__file__).resolve().parents[2] / "docs/cp512/FINAL_MASTER_PARTS.json").read_text())
delta = Path("SWF_CP513_Consolidated_WIP.zip")
if hashlib.sha256(delta.read_bytes()).hexdigest() != "976903747eededa55fb5b1a79e120ec65fbcdd26bb1f0e7519fd3527cd8b3608":
    raise ValueError("CP513")
with ZipFile(delta) as z:
    if z.testzip():
        raise ValueError("CP513 CRC")
    embedded = json.loads(z.read("CP512_FINAL_PARTS.json"))
for key in ("archive", "bytes", "sha256"):
    if embedded[key] != registry[key]:
        raise ValueError(key)
digest = hashlib.sha256()
for spec, expected in zip(registry["parts"], embedded["parts"], strict=True):
    if any(spec[k] != expected[k] for k in ("name", "bytes", "sha256")):
        raise ValueError(spec["name"])
    part = Path(spec["name"]).read_bytes()
    check(part, spec)
    digest.update(part)
    print(spec["name"], spec["sha256"])
if digest.hexdigest() != registry["sha256"]:
    raise ValueError("part order")
master = Path("master.zip")
check(master.read_bytes(), registry)
with ZipFile(master) as z:
    files = json.loads(z.read("MANIFEST.json"))["files"]
    for entry in files:
        check(z.read(entry["path"]), entry)
    print("PASS CP512", registry["bytes"], digest.hexdigest(), len(files), "manifest entries")
print("PASS CP513", hashlib.sha256(delta.read_bytes()).hexdigest())
