# WWF WrestleMania (1991 Ocean Amiga): four original Disk.2 indexed banks — 15 Dec 2026

**State:** original source-pixel extraction completed; **NO complete wrestler idle frames validated**. This is an independent donor workstream, not a Super WrestleFest mainline CP.

## Actual new extraction

The earlier four supposed standing sprites must remain rejected. They combined unverified upper/lower pieces and used a palette table that was not established as the active gameplay palette.

Four genuine independent 91,032-byte backward-LZ bank outputs from the original Disk.2, each recovered from verified compressed input, have now been processed using a **Clang-built four-plane Amiga source-pixel decoder**. The implementation is `tools/donors/ocean_amiga/wrestlemania_1991/wm91_planar16.c`.

Each 8 input bytes form four consecutive big-endian 16-bit plane words and decode to **16 original palette-index pixels**. Decoding starts at **offset 0**; the old 24-byte skip was an experimental frame-alignment assumption, not a recovered file header. First 24 bytes themselves contain structured Amiga bitplane words, not a demonstrated metadata header. Runtime palette/character identity must not be inferred from this.

Each bank yields **182,064 untouched indexed pixels / 11,379 scanlines**; all four were independently compared bit-for-bit with a separate NumPy implementation.

| Disk.2 offset | Decompressed SHA256 | Indexed SHA256 |
|---|---|---|
| 0x000000 | 79fb3fab8a9e5097dfab9e75f37760b5213e294fe376c3c4c3ea786de64dc1bf | 5baec2764008d5cf9f98dc9ed383d85652ba2cfe8b28f02ed97d3acad82c2e2c |
| 0x012c00 | d766e64199a6b54749b32909563ef665199c5eed54616fa58047042cb44dceb5 | 2162b70015dd7bb9ea59ab915ed9e54a6d327d9090b2041f9624415107c2c80c |
| 0x024400 | 3045398a971320aea71f10ad8c1f806ec541eae231fe203768dfc1e5d07a71c2 | 3a3a0439569484b0cd8680bf11ef3d0059f5982ddba61d34b93e27360a2a4521 |
| 0x035c00 | 5668919c8da5f603b93c8385ec47149e02325764c810b2a9eea2e991fff7e0a8 | 8854f1144fa3e6092014d8ea0189462ab135b7aa8d4100b2b7347b969e833d9b |

Drive archive of actual indexed pixels, diagnostic inventories, source & emitted LLVM IR:
https://drive.google.com/file/d/1OW-ynPjMKdUY884e8eRyIpjBmgy8u51o/view

## Mandatory next gate

Use the original **68000 frame/layout tables and runtime palette** to recover actual assembled standing frames and identify Hulk Hogan, the Ultimate Warrior and the British Bulldog against original game screenshots. The four raw banks alone do not establish those placements or identities. Diagnostic 72-row inventory groupings are not confirmed frames. No sprite should be added to the approved Sprite folder until it is an identifiable full-body original-palette frame. Do not run Ghidra on only a surrogate C scanner and describe it as Amiga-game analysis. Remote GitHub is a public repository and the original commercially copyrighted game disks are **not** to be committed there. Source archive remains private in the owner's Google Drive.

Protected: Golden Master, CP380, Royal Rumble, previously accepted European Rampage sprites. No integration work.
