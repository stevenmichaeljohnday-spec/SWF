#!/usr/bin/env python3
"""Recover all 12 WWF European Rampage Tour Amiga source-colour sprite atlases.

Required: RNC1-decompressed 84,480-byte original Disk.2 graphics banks
in --banks directory (as produced by rnc1.py).
Optional --reference: independent original-colour Codetapper archival PNGs.
Zero image generation, alteration, interpolation, or speculative colours.
"""
import argparse
import hashlib
import json
from pathlib import Path

import numpy as np
from PIL import Image

MAP = {
    "000200": "macho_man",
    "00c600": "ultimate_warrior",
    "019000": "hulk_hogan",
    "025400": "bret_hitman_hart",
    "02fa00": "hawk",
    "03b200": "animal",
    "046a00": "earthquake",
    "052e00": "typhoon",
    "05e400": "knobbs",
    "067800": "sags",
    "071000": "ted_dibiase",
    "07c200": "irs",
}
# Published authentic palette cross-checked by exactly matching all 11 original
# Codetapper RGB source sheets, 168960/168960 pixels each, zero mismatches.
PALETTE = np.array([
    (255, 0, 255), (17, 51, 119), (34, 68, 170), (51, 136, 255),
    (170, 0, 0), (221, 34, 34), (221, 153, 119), (255, 170, 0),
    (204, 119, 0), (0, 68, 0), (255, 102, 221), (85, 119, 204),
    (204, 204, 204), (255, 255, 255), (0, 0, 0), (85, 51, 51)
], dtype=np.uint8)

WIDTH = 320
HEIGHT = 528
STRIDE = WIDTH // 8
BANK_BYTES = 4 * HEIGHT * STRIDE

def decode(data: bytes) -> np.ndarray:
    if len(data) != BANK_BYTES:
        raise ValueError(f"Expected {BANK_BYTES} source bytes, got {len(data)}")
    # Not row-interleaved: four contiguous ACBM-style 21120-byte bitplanes!
    planes = np.frombuffer(data, dtype=np.uint8).reshape(4, HEIGHT, STRIDE)
    bits = np.unpackbits(planes, axis=2, bitorder="big")
    index = np.zeros((HEIGHT, WIDTH), dtype=np.uint8)
    for plane in range(4):
        index |= bits[plane] << plane
    return PALETTE[index]

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--banks", type=Path, required=True,
                    help="Directory of original RNC1-decompressed Disk.2 .bin")
    ap.add_argument("--output", type=Path, required=True)
    ap.add_argument("--reference", type=Path, help="11 archival original-colour PNGs")
    args = ap.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    records = []
    for offset, name in MAP.items():
        matches = sorted(args.banks.glob(f"*Disk.2_offset_{offset}.bin"))
        if len(matches) != 1:
            raise ValueError(f"Missing or ambiguous original source bank at 0x{offset}")
        data = matches[0].read_bytes()
        rgb = decode(data)
        Image.fromarray(rgb, "RGB").save(args.output / f"{name}.png")
        entry = {
            "name": name, "offset": "0x" + offset, "unpacked_bytes": len(data),
            "original_bank_sha256": hashlib.sha256(data).hexdigest(),
            "decoded_rgb_sha256": hashlib.sha256(rgb.tobytes()).hexdigest(),
            "width": WIDTH, "height": HEIGHT
        }
        if args.reference and (args.reference / f"{name}.png").is_file():
            test = np.asarray(Image.open(args.reference / f"{name}.png").convert("RGB"))
            if test.shape != rgb.shape:
                raise ValueError(f"Wrong independent reference dimensions: {name}")
            difference = int(np.count_nonzero(np.any(test != rgb, axis=2)))
            if difference:
                raise ValueError(f"Pixel discrepancy in {name}: {difference} pixels")
            entry["independent_source_pixels_compared"] = WIDTH * HEIGHT
            entry["mismatching_pixels"] = difference
        records.append(entry)
    (args.output / "SOURCE_DISK_PIXEL_PROOF.json").write_text(
        json.dumps(records, indent=2) + "\n")
    print("Decoded banks:", len(records), "full sheets pixel-matched:",
          sum("mismatching_pixels" in row for row in records))

if __name__ == "__main__":
    main()
