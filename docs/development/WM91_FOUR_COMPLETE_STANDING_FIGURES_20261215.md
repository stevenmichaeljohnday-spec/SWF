# WWF WrestleMania 1991 Amiga — corrected original source pixel standing figures

**15 December 2026 — separate donor WIP. NOT approved for playable roster.**

## Asset archive — uploaded and independently verified on Google Drive

https://drive.google.com/file/d/1IKJGqZxI_GvK1qA-RtMSbDXRiNY44QEu/view

Filename: `SWF_WM91_Four_Original_Source_Standing_Sprites_WIP_2026-12-15.zip`
Size: 45,678 bytes. SHA256: `1b6e41d54d5a4ab5cd60807c848d9c2a0ff75ddb9ec852134f090057a9033f38`.
CRC archive check passed; server Drive metadata matches hash and size.

Four 32×64 indexed original-game standing-figure **candidates**, heads and boots intact, one per original recovered Disk2 bank, plus 5× inspection contact sheet, native C11 extractor, LLVM IR, independent Python verification/exporter and per-file hash manifest.

## Exact technical source and method

User's original Ocean Amiga 1991 archive:
https://drive.google.com/file/d/1ELuK0SnQz334QQa0yLZ-RO7b6uwbw_g3/view

Twelve independently verified decompressed original blocks:
https://drive.google.com/file/d/13MGD_HS-VSnHnXHlh2pqtTRvILQ498iC/view

Each of the 4 Disk2 wrestler graphics banks is 91,032 source bytes. Decode 4 bitplanes, 32-pixel source rows, 16 bytes/row, phase offset **24 source bytes**. The corrected figure uses upper original source rows **2521–2552** concatenated with lower original source rows **720–751**, yielding a coherent full-body 32×64 figure. No recolouring, resampling, painting or AI generation; palette-indexed source pixels preserved exactly, palette registers provisionally recovered at Disk1 `0x36bc`. Only the contact sheet uses 5× nearest-neighbour enlargement.

Native C11 extractor: `tools/donors/ocean_amiga/wrestlemania_1991/wm91_exact_standing.c`, strict local Clang build PASS, LLVM IR emission PASS, independent C-vs-Python original-bank 4/4 exact index byte identity PASS.

SHA256 of source-derived 2048 indexed pixels per bank:
1. Bank `0x000000`: `31db082cb7384464d56f8fed7aee82aadcc82e67ddbf95d3c6488036943aa9c9`
2. Bank `0x012c00`: `43b7c99bd90143bd2dc56e6faf1a8635283d089ba6f9bb0efff74e353e13652a`
3. Bank `0x024400`: `0c96f5489bb435b022610782e3c4d2d8c928fa07358da24b6b81e3364715a00c`
4. Bank `0x035c00`: `d76c0bad682e55cd3ae6beff31d063a9f34ad2f3daf5ad956e7f1e5f3af8f3f4`

Strict remote Clang/LLVM/sanitizer/Ghidra validation defined by `.github/workflows/wm91-sprite-source-recovery-ci.yml`. Ghidra analyzes **native C code symbols**, NOT original Amiga 68000 animation/frame tables.

## Unresolved acceptance gates — be accurate

Original 68000 in-game upper/lower pairing is not verified. The pairing is a **visually coherent source-derived candidate**, not a certified real original idle frame; wrestler identities and palette-to-bank assignments are also unverified. Do not invent names, claim 4 unique wrestler identifications or automatically import to SWF.

This corrected complete-front-facing contact supersedes the previously **rejected headless back-facing** sprite sheet. Retain previous decompressed sources, preserve approved six European Rampage Treatment C images, Golden Master, CP380 and Royal Rumble. No new main CP allocated.
