"""Reproducible exact-pixel standing candidate crop from verified Codetapper PNGs.
Input: original 320x528 PNGs and SOURCE_MANIFEST.json from the Drive checkpoint.
Only magenta (#ff00ff) is made transparent. No style/geometry conversion.
"""
import hashlib
import json
import sys
from pathlib import Path
from PIL import Image

def main(source: Path, target: Path) -> None:
    target.mkdir(parents=True, exist_ok=True)
    manifest=json.loads((source/"SOURCE_MANIFEST.json").read_text())
    for item in manifest:
        original=source/item["file"]
        blob=original.read_bytes()
        if hashlib.sha256(blob).hexdigest()!=item["sha256"]:
            raise ValueError("Source pixel verification failed: "+item["file"])
        im=Image.open(original).convert("RGBA")
        if im.size!=(320,528):
            raise ValueError("Unexpected source atlas geometry")
        # First row, second 32 x 44 cell: verified original-colour standing
        # pose candidate. Specific poses require owner visual acceptance.
        sprite=im.crop((32,0,64,44))
        pixels=sprite.load()
        for y in range(44):
            for x in range(32):
                if pixels[x,y][:3]==(255,0,255):
                    pixels[x,y]=(255,0,255,0)
        sprite.save(target/(original.stem+"_standing_candidate_32x44.png"))
    print("Candidate standing sprites:",len(manifest))

if __name__=="__main__":
    if len(sys.argv)!=3:
        raise SystemExit("usage: python3 stand_candidate_from_coloured_rips.py PNG_SOURCE_DIR OUT_DIR")
    main(Path(sys.argv[1]),Path(sys.argv[2]))
