# Ocean WWF European Rampage — 12 original-game-source wrestler atlases recovered

**Independent donor workstream, 15 December 2026.** Status: **all 12 authentic original-colour 320×528 source sprite atlases recovered and 12 native 32×44 standing pose candidates assembled. Visual owner acceptance is pending. Not integrated into Super WrestleFest.**

## Authoritative consolidated Drive package

**Download** https://drive.google.com/file/d/1pD2igdgHIKDbgc285JaBW8_1CcebXrYe/view

- File: `SWF_European_Rampage_12_Direct_Disk_Sprite_Master_2026-12-15.zip`
- Exact Drive file ID: `1pD2igdgHIKDbgc285JaBW8_1CcebXrYe`
- **3,981,720 bytes**, SHA-256 **`fa3b3ac4e2a1fee1b75edb4006b712ee50a5988715246a00774eca3e239ab45b`**, **108 entries**, ZIP CRC/integrity check PASS.
- **Drive server metadata SHA-256 and size independently read back and verified** against the uploaded archive.
- Top-level `START_HERE.md`, `SHA256SUMS.txt`, `EUROPEAN_RAMPAGE_12_NATIVE_SOURCE_STANDING_SPRITES.png`, `EUROPEAN_RAMPAGE_12_NATIVE_ANIMATION_ATLASES.png`.
- `12_original_disk_decoded_full_atlases/`: 12 source-accurate pixel atlases at 320×528.
- `12_native_standing_32x44_RGBA/`: 12 original-pixel crops, native source 32×44, magenta key transparency only; review sheet displays 4× nearest-neighbour.
- `12_original_decompressed_graphics_banks/`: all 12 original 84,480-byte source graphics banks.
- `44_RNC_DECOMPRESSED_ORIGINAL_SOURCE_BLOCKS/`: all 44 CRC16-proven original decompressed buffers.
- `independent_original_colour_reference_11/`: untouched 11 reference PNGs from Codetapper and original URLs/SHA manifest.
- `reproduction/`: Python RNC1 and ACBM image decoders, Clang native 4-plane decoder, LLVM IR, and contact-sheet generator.
- `inventory/`: RNC block addresses and CRC verification.
- Exact supplementary 11-wrestler prior archive: https://drive.google.com/file/d/1r1DjEt2LtgElRIESPR6Pn_LjFzNFR6LG/view

## Direct game-disk proof

Source `WWFEuropeanRampageTour_v1.1_1298.lha` Drive ID `187HxkQPNPMATvuORSTMlGXvpCqifwVTH`, SHA-256 `8e21f854ca3f8d95b00f59c2d9e21a3e9b25f3c073b1ffbb8c122f5ced4e3cc4`.

Recovered **44/44** RNC1 blocks, verified packed and unpacked CRC16, 3,142,975 source bytes recovered. Twelve independent original Wrestler source banks each **84,480 bytes = 320 × 528 × 4 / 8**, with **four entire contiguous Amiga bitplanes, NOT row-interleaved bitplanes**. The earlier grayscale data was incorrectly displayed because of that layout error and is now superseded.

The 16-entry palette was recovered against authentic published original-colour WWF European Rampage sheets; for **all 11 independently published original Codetapper character images**, our disk-decoded corresponding image has **0 / 168,960 RGB pixel differences**. This independently validates both genuine source art content and palette. The twelfth bank at `0x046a00` contains original pixel text **EARTHQUAKE**, identifying an additional twelfth wrestler absent from that reference set. No fabricated, generative, reconstructed character designs, or non-original costumes.

| Source Disk.2 RNC offset | Full original wrestler sprite sheet |
|---|---|
| `0x000200` | Randy Savage |
| `0x00c600` | Ultimate Warrior |
| `0x019000` | Hulk Hogan |
| `0x025400` | Bret Hart |
| `0x02fa00` | Road Warrior Hawk |
| `0x03b200` | Road Warrior Animal |
| `0x046a00` | Earthquake |
| `0x052e00` | Typhoon |
| `0x05e400` | Brian Knobbs |
| `0x067800` | Jerry Sags |
| `0x071000` | Ted DiBiase |
| `0x07c200` | IRS |

The 32×44 standing crop is x=32,y=0,width=32,height=44 of each original source atlas. Full 320×528 atlases retain multi-cell original animation artwork, not yet frame-tagged or timed. **Do not claim 120 discrete complete frames per sprite just because 10×12 atlas cells are present.**

## Reproduce

- Python source: `tools/donors/ocean_amiga/decode_original_12.py`, or `reproduction/decode_banks_portable.py` inside the ZIP:
  `python3 decode_original_12.py --banks PATH_TO_44_RNC_BIN_FILES --output ORIGINAL_COLOUR_12 --reference PATH_TO_11_REFERENCE_PNGS`
- Clang/LLVM C: `tools/donors/ocean_amiga/decode_acbm4.c`:
  `clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic decode_acbm4.c -o decode_acbm4`
  `clang -std=c11 -O2 -S -emit-llvm decode_acbm4.c -o decode_acbm4.ll`
  `./decode_acbm4 ORIGINAL_84480_BYTES_BANK.bin output.ppm`
- Native C decoder separately tested with ASan/UBSan and independent Python pixel comparison (0 source RGB errors).
- Clang/LLVM/Ghidra 12.2 remote metadata decoder inspection **SUCCESS**: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49552227800
- Independently published original-colour reference download and source manifest **SUCCESS**: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49554314380 .
- Ghidra headless success covers compiled RNC scanner structure, **not** original Amiga game 68000 disassembly. Do not overclaim.
- Codetapper provenance: https://codetapper.com/amiga/rips/wwf-european-rampage-tour/

## Non-goals and outstanding work

**WWF WrestleMania (1991 Ocean Amiga)** still requires its own actual visual sprite-bank recovery. Its different data/loader structure was not successfully decoded in this milestone; no unrelated Midway 1995/1996 wrestler graphics may substitute.

European Rampage needs per-frame segmentation, original animation timing/sequence mapping, native mask and pose semantics. Original source sprite geometry and colours are preserved; WrestleFest conversion geometry and art treatment have not been applied or approved. Await user's independent visual acceptance.

**Protected:** Golden Master CP125, CP380 Arcade Master, Royal Rumble; main development branch/PR #37 untouched. **No main timeline checkpoint number assigned.** GitHub separate branch: `donor-amiga-ocean-20261215`. Further repository changes must remain in this donor branch.
