# WWF WrestleMania 1991 Amiga — FIRST ACTUAL SOURCE-DERIVED WRESTLER SPRITES

**15 December 2026 | independent donor extraction | NOT integrated or yet approved.**

## Delivered (not diagnostics)

**24 transparent indexed native-resolution full-body pose candidates**, 4 original recovered source banks × 6 source-derived upper-body poses, exported as 32 × 69 px palette-indexed PNGs. There is a visual 4 × 6 contact sheet and a per-sprite pixel SHA256/part mapping CSV.

**Verified consolidated sprite asset ZIP**:
https://drive.google.com/file/d/11NX1N_kuYORXHoQ7dH6574Nb6X9kZUSL/view
File ID `11NX1N_kuYORXHoQ7dH6574Nb6X9kZUSL`; size **68,203 bytes**, SHA256 **`92a3ac98b391f76a3482b868d448ae82078b192feb43ddc4c42a3ceebf8e8acb`**. 29 ZIP files, CRC verified. Google Drive metadata independently confirms exact size and SHA256. ZIP has the 24 transparent PNG sprites, contact sheet, source-only extraction scripts, strict native Clang pixel decoder and source provenance.

**Original source archive (12 verified blocks)**:
https://drive.google.com/file/d/13MGD_HS-VSnHnXHlh2pqtTRvILQ498iC/view

## Critical extraction discovery

Previous 16 × 16 tile and 48 × 48 picture assumptions fragmented actual original wrestler artwork. For the four 91,032-byte decrunched original **Disk.2** banks (packed source offsets `0x000000`, `0x012C00`, `0x024400`, `0x035C00`), true candidate graphics layout was found:

- 4 bitplanes, 32 pixels across, four bytes per plane per scanline; 16 source bytes per 32-pixel row.
- 24-byte initial phase offset (observed, **NOT proven to be an original header**).
- 158 × 36-row source parts in each bank (632 source parts total), each containing original indexed pixels.
- Verified local independent **C11/Clang vs NumPy source pixel bit-identity** across ALL FOUR 158-part banks:
  - bank0 source indices SHA256 `c53e360225407e31f839a3f8f89c5c3a805e6e7079136533f09707ccf4c4939d3`
  - bank1 `d3dceeb0ae0a489a49e84fde423a386fa6c3851e96e518859def7fc3fff9d640`
  - bank2 `70adc966d1339c15bf6551379c6f04082b85ccc491da10c8c7dbe15c523c4605`
  - bank3 `e73252c016d1fce951a0d06777ad5348e9947e0244654625e3948b32f88fe8fc`
- Original 12-bit Amiga colour register table found in original Disk.1 at `0x36BC`:
  `000 fff 555 777 999 77f f00 500 555 009 753 975 d95 db9 dd9 0dd`.
- Exported sprite PNGs preserve original **4-bit pixel indices**. Each uses the literal recovered register table mapped to 8-bit RGB, no generated colours, resampling or artistic painting. Transparent index 0.
- Source-only visual assembly: choose authentic upper parts `70, 71, 79, 81, 86, 93`, same source lower legs part `20`, overlay 3 pixels for continuity. Distinct source-only upper poses, **not 24 verified original frame animations**. Do not claim frame pairings and palette-to-bank assignment are faithful to original 68000 game runtime until traced.

**Extremely important:** All 24 PNGs contain source-derived ORIGINAL ART PIXELS ONLY, but the **choice of which original upper part goes with which original lower part has not yet been confirmed in the original game**. Similarly original palette table has been recovered from original disk, but whether it maps to each of these four sprite banks at runtime is unconfirmed. Bank→actual named wrestler mapping is also unverified. Do not assign guessed names or integrate playable characters.

## Reproducible code

- `tools/donors/ocean_amiga/wrestlemania_1991/wm91_unpack.c` (original reverse-LZ source decoder, previously validated).
- `tools/donors/ocean_amiga/wrestlemania_1991/wm91_native_parts.c` (strict C11 bitplane extractor).
- `tools/donors/ocean_amiga/wrestlemania_1991/wm91_candidate_sprites.py` (24 transparent indexed PNG rebuilds and real-source palette).
- Strict Clang 17 `-Wall -Wextra -Werror -Wconversion -Wshadow -pedantic` native pixel parser build PASS locally, LLVM IR emitted PASS.
- Existing successful Clang/LLVM/Ghidra native **decompressor** workflow https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49568479261 . This earlier Ghidra verification does **not** establish the original Amiga 68000 animation geometry.
- Native 32×36 sprite test run / GitHub CI is separate from that earlier decoder test.

## Next technical gate

1. Trace the **original 68000 source animation-frame / two-body-half correlation table** to certify upper/lower pairings, and confirm color register assignment for each bank. Current 3-pixel candidate overlap is empirical, not a verified authoring dimension.
2. Establish bank-to-wrestler name mapping via original code/runtime visual evidence (do **not** assume bank = wrestler identity).
3. Owner visually reviews authentic, source-derived figures. Only after that, apply approved WrestleFest geometry scaling and optional pixel-level artistic treatment.
4. Keep the source-only sprites in the **donor Sprite Factory WIP**, no automatic playable roster import. Retain European Rampage Treatment C six unchanged; protect Golden Master, CP380 and Royal Rumble.

This work is a separate donor development branch, **not** a new main Super WrestleFest CP.
