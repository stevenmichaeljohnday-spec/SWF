# Verified Ocean Amiga donor extraction — 15 December 2026

**Independent Sprite Factory research workstream.** No main-timeline checkpoint number, playable-roster addition, or protected-master modification.

## Consolidated package — Google Drive

- [Source-derived donor graphics, indexing data, evidence and tools](https://drive.google.com/file/d/1vl9gM6icPQjY0Y6JTfiNAx1i5KW2Qugl/view)
- Exact file ID: `1vl9gM6icPQjY0Y6JTfiNAx1i5KW2Qugl`
- Size: **8,469,763 bytes**
- SHA-256: `847c4e42bf7aa0621ad38b61a33a1c6bf103e44d73b269f57f507168cbb695da`.
- Google Drive upload succeeded; Drive metadata and SHA-256 readback exactly match the locally verified ZIP; 100 ZIP entries and archive integrity check passed.
- First file inside ZIP: `START_HERE.md`; also read `SHA256SUMS.txt`, `inventory/rnc_inventory.csv`, source tools, 44 decoded bins, and visual contact sheets.
- This is explicitly **WIP**; do not certify palette, frame boundaries or wrestler mapping.

## European Rampage — source recovery evidence

Original: 1992 Ocean Amiga `WWFEuropeanRampageTour_v1.1_1298.lha` on Drive ID `187HxkQPNPMATvuORSTMlGXvpCqifwVTH`.

- Extracted two WHDLoad disk data images.
- Recovered **44 / 44 RNC method-1 compressed blocks** (both packed and unpacked CRC16 PASS).
- Original decompressed bytes: **3,142,975** across 44 exact .bin files.
- **12 source graphic banks**, 84,480 bytes each, from Disk.2; raw row-interleaved four-bitplane 320x528 diagnostic images and original source pixel-index rasters archived.
- Original asset pixel content untouched. Grayscale preview palette only; never described as recovered original RGB12.
- Provisional grid crops are **diagnostic candidates**, not confirmed animation frames or player identities.

## WrestleMania — independent state

Original: **1991 Ocean Amiga** `WWFWrestleMania_v1.0_0205.lha` on Drive ID `1ELuK0SnQz334QQa0yLZ-RO7b6uwbw_g3`. NOT Midway's digitised 1995 arcade title.

- Two 814,080-byte disk image files extracted.
- No RNC1 signatures detected. Separate planar diagnostic surveys stored in ZIP.
- Genuine individual WrestleMania standing sprites / animations **not yet decoded**.

## GitHub source and proof

- [Independent branch](https://github.com/stevenmichaeljohnday-spec/SWF/tree/donor-amiga-ocean-20261215)
- [Clang/LLVM/Ghidra workflow success](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49552227800), source commit `edb7974c77d5d2c2344af7cb4b62427d7ada61da`.
- Both `clang-llvm` and `ghidra` jobs **SUCCESS**, including checksum-pinned official Ghidra 12.2 download, headless native `rnc_crc` scanner structural check, Clang compilation, LLVM IR emission, independently generated CRC16 test fixture and sanitizer smoke.
- **Scope distinction:** Fresh remote Ghidra proves the donor metadata scanner was successfully analysed. It does **not** prove Ghidra disassembly of the actual Amiga game binaries. No original game binary was published to the public GitHub repository.
- Tested recovery Python, Clang sources, native verification logs and all 44 CRC inventories are in the Drive ZIP; source-based GitHub code in `tools/donors/ocean_amiga/`.
- Concurrent SWF master development: [PR #37](https://github.com/stevenmichaeljohnday-spec/SWF/pull/37). Latest source registry is authoritative about timeline progress. Do not allocate conflicting CP numbers.

## Next technical milestones

1. Determine actual bitplane stride, alpha/mask data, original palette registers and frame boundaries of the 12 European Rampage banks with runtime/genuine source verification.
2. Recover a precise wrestler-name to source-bank map and separate idle/movement/combat frames.
3. Reverse engineer the WrestleMania 1991 source-disk data layout and recover CRC-/runtime-verifiable wrestler graphics.
4. Produce true-colour source-correct contact sheets for user approval; apply neither Rage geometry nor playable roster integration without approval.

**Golden Master, CP380 Arcade Master, and Royal Rumble all protected and unchanged.**
