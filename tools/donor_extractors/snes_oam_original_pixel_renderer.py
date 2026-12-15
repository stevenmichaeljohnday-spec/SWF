#!/usr/bin/env python3
"""Reconstruct authentic 1993 SNES wrestler bodies directly from OAM, VRAM, CGRAM.

CLI: python snes_oam_original_pixel_renderer.py MEMORY_DUMP_FOLDER OUT.png --attr 0x60
MEMORY_DUMP_FOLDER contains oam_3600.bin (544 bytes), vram_3600.bin
(65536 bytes) and cgram_3600.bin (512 bytes), captured by Mesen Lua.
Verified NJPW 1993 OBJ base: VRAM byte offset 0xC000; OBJ sizes 16/32px.
No screenshots, interpolation, pixel invention or game-engine integration.
"""
from argparse import ArgumentParser
from pathlib import Path
from PIL import Image
import hashlib
import json
import numpy as np

def snes_rgb(word):
    return ((word & 31) * 255 // 31,
            ((word >> 5) & 31) * 255 // 31,
            ((word >> 10) & 31) * 255 // 31)

def tile4(vram, base, tile):
    off = (base + tile * 32) % 65536
    bits = np.zeros((8, 8), dtype=np.uint8)
    for row in range(8):
        p0, p1, p2, p3 = [
            vram[(off + delta) % 65536]
            for delta in (row * 2, row * 2 + 1, 16 + row * 2, 17 + row * 2)
        ]
        for col in range(8):
            mask = 1 << (7 - col)
            bits[row, col] = ((p0 & mask) > 0) + 2 * ((p1 & mask) > 0) + 4 * ((p2 & mask) > 0) + 8 * ((p3 & mask) > 0)
    return bits

def paste_clip(image, sub, x, y):
    l, t = max(0, x), max(0, y)
    r, b = min(image.width, x + sub.width), min(image.height, y + sub.height)
    if r > l and b > t:
        image.alpha_composite(sub.crop((l - x, t - y, r - x, b - y)), (l, t))

def reconstruct(memory_folder, frame=3600, attribute=0x60, base=0xC000):
    memory_folder = Path(memory_folder)
    oam = (memory_folder / f"oam_{frame}.bin").read_bytes()
    vram = (memory_folder / f"vram_{frame}.bin").read_bytes()
    cgram = (memory_folder / f"cgram_{frame}.bin").read_bytes()
    if (len(oam), len(vram), len(cgram)) != (544, 65536, 512):
        raise ValueError("Unexpected original SNES memory sizes")
    palettes = [snes_rgb(int.from_bytes(cgram[i*2:i*2+2], "little")) for i in range(256)]
    image = Image.new("RGBA", (256, 224), (0, 0, 0, 0))
    selected = []
    for i in range(128):
        x, y, tile, attr = oam[4*i:4*i+4]
        if attr != attribute or (x == 255 and y == 255):
            continue
        flags = (oam[512 + i//4] >> (2*(i%4))) & 3
        x += 256*(flags & 1)
        if x >= 256: x -= 512
        if 224 <= y < 255: y -= 256
        size = 32 if flags & 2 else 16
        if x < -size or y < -size or x >= 256 or y >= 224:
            continue
        indices = np.zeros((size, size), dtype=np.uint8)
        for yy in range(size // 8):
            for xx in range(size // 8):
                tile_no = (tile + yy*16 + xx) & 255
                raw = tile4(vram, (base + (attr & 1)*0x2000) % 65536, tile_no)
                indices[yy*8:yy*8+8, xx*8:xx*8+8] = raw
        if attr & 0x40: indices = indices[:, ::-1]
        if attr & 0x80: indices = indices[::-1, :]
        rgba = np.zeros((size, size, 4), dtype=np.uint8)
        palette_id = (attr >> 1) & 7
        for colour in range(1, 16):
            rgba[indices == colour, :3] = palettes[128 + 16*palette_id + colour]
            rgba[indices == colour, 3] = 255
        paste_clip(image, Image.fromarray(rgba, "RGBA"), x, y)
        selected.append(i)
    bounds = image.getchannel("A").getbbox()
    if not bounds:
        raise ValueError("No body in selected OAM attribute")
    return image.crop(bounds), selected

def main():
    ap = ArgumentParser(description=__doc__)
    ap.add_argument("memory_folder", type=Path)
    ap.add_argument("output_png", type=Path)
    ap.add_argument("--frame", type=int, default=3600)
    ap.add_argument("--attr", type=lambda v: int(v, 0), default=0x60)
    ap.add_argument("--base", type=lambda v: int(v, 0), default=0xC000)
    args = ap.parse_args()
    image, selected = reconstruct(args.memory_folder, args.frame, args.attr, args.base)
    args.output_png.parent.mkdir(parents=True, exist_ok=True)
    image.save(args.output_png)
    print(json.dumps({
        "output": str(args.output_png), "native_size": image.size,
        "original_oam_indices": selected,
        "sha256": hashlib.sha256(args.output_png.read_bytes()).hexdigest()
    }, indent=2))

if __name__ == "__main__":
    main()
