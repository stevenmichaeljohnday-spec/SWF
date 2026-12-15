#!/usr/bin/env python3
"""Extract native SNES sprite-plane figures from a Mesen 2 Sprite Viewer screenshot.

Requires Pillow. Uses only genuine source pixels, original palettes and
viewer-background transparency; no AI artwork or interpolated content.
Coordinates are for this verified AJPW capture (1280x900, 2x display).
"""
import argparse
import hashlib
import json
from pathlib import Path
from PIL import Image

VIEWER_BACKGROUND = {(102, 102, 102), (99, 82, 255)}
PLANE = (294, 37, 806, 485)
RECTS = {
    'gold_trunks_arms_up': (72, 78, 106, 138),
    'dark_pants_arms_up': (112, 78, 146, 140),
    'referee_back_standing': (170, 109, 202, 172),
}

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('source_png', type=Path)
    ap.add_argument('output_dir', type=Path)
    args = ap.parse_args()
    args.output_dir.mkdir(parents=True, exist_ok=True)
    shot = Image.open(args.source_png).convert('RGB')
    plane = shot.crop(PLANE).resize((256, 224), Image.Resampling.NEAREST)
    result = []
    for name, roi in RECTS.items():
        crop = plane.crop(roi).convert('RGBA')
        pixels = crop.load()
        for y in range(crop.height):
            for x in range(crop.width):
                if pixels[x, y][:3] in VIEWER_BACKGROUND:
                    pixels[x, y] = (0, 0, 0, 0)
        extent = crop.getchannel('A').getbbox()
        if extent is None:
            raise ValueError(f'No body pixels in extraction region {name}')
        crop = crop.crop(extent)
        path = args.output_dir / (name + '.png')
        crop.save(path)
        result.append({
            'image': path.name, 'pose': name,
            'size': list(crop.size), 'source_screenshot': args.source_png.name,
            'native_roi': list(roi),
            'sha256': hashlib.sha256(path.read_bytes()).hexdigest(),
        })
    (args.output_dir / 'manifest.json').write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps(result, indent=2))

if __name__ == '__main__':
    main()
