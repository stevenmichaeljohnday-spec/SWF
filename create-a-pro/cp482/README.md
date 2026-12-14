# Super WrestleFest CP482 — four-bank RetroMania asset-stripping checkpoint

**Source:** user-supplied RetroMania 2025.09.12 files, recovered across `RetroMania_Part_001.zip` to `RetroMania_Part_009.zip` and cross-referenced to `data.win` (SHA256 `f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10`). Remaining parts 010–011 are redistributable runtime installers, not the assets sought for this checkpoint. No source executable or donor texture is committed to public GitHub.

## Four source banks

1. **Wrestler Factory**: all 25 named character atlas groups, 50 source texture pages, 15,944 sprite sequences, 128,439 indexed frames. `retro_wrestler_factory_index.csv`, `retro_wrestler_groups.csv`, and source-idle geometry proof. Character textures have been extracted locally and linked by the original texture IDs, archive part, dimensions and SHA256. Original frame order/rectangles retained. No blanket resize into SWF or artistic acceptance.
2. **Move Factory**: 403 genuine named `state_wrestler_*` script identifiers from the GameMaker `SCPT` table (source code semantics not decompiled); 99 move-property categories and 2,671 property rows from `move_properties.json`; all character sprite sequences indexed as independent candidate motion sources. Paired timing, native hitboxes, move-trigger mappings and event semantics remain unverified. No damage/momentum figures installed in SWF.
3. **Arena Library**: 27 arena/environment atlas groups, 46 `ROOM` names (28 arena-like names, includes possible alternative/client ring scenes), 340 `OBJT` names and 24 original atlas thumbnails for source proof. Ring, cage, rope and corner-related resource names are preserved, but environment layering and physics are not reconstructed. **Atlas contact previews are not assembled arena screenshots.**
4. **Universe Archive**: `story`, `introandemblems`, `postcredits`, `storyendinggifs`, `houseshow_gifs`, `attractmode`, `menus`, `poundsofgold` and `wrestlerpals` indexed for later use. Deferred processing, no cinematic claims.

## Source integrity and conversion basis

- All 98 externally stored `.yytex` pages recovered and CRC-checked against the user-supplied ZIPs, matched to the original game's `TGIN` -> `TXTR` texture IDs. Nine other `TXTR` entries do not have standalone `.yytex` files (internal/fallback groups). The external YYTEX pages represent 122,058,726 bytes of input.
- Every one of 141,192 sprite-frame crop references that points to an external YYTEX atlas passes bounds checks against its actual atlas dimensions; 4,265 frame references point to internal/non-external texture records. No frames or art fabricated.
- Native C11 `swf482_sprite_conversion` reconstructs exact original canvases with alpha offsets and offers experimental **nearest-neighbour** source resampling. Neither it nor the historical CP475 profile data constitutes approval of RetroMania's artistic treatment.
- Original character idle contact shows all 25 artists' original sprite designs, untouched. All 25 idle frames have independently traced source atlas names and frame IDs; source idle body measurements exported. CP475 target calibration only for Savage, Hawk, Animal and labelled **measurement_only_treatment_unapproved**.
- Real-source native Ax source-frame reconstruction: C byte output matched pixel-for-pixel with the independently composed Pillow PNG at 140x140: SHA256 `8428dda55dee53468a6a3f1fa9d0732707af1f2c78fca38475a8c5c0aab8c569`.
- Strict Clang optimized and ASan+UBSan native tests passed; LLVM IR emitted. The optional `swf482_real_probe` reads authentic `data.win` + YYTEX source paths without bundling or publishing commercial files. Ghidra CI inspects compiled **native SWF conversion functions**, not RetroMania's retail executable.

## Contents and development constraints

`source/` contains the generator scripts, native converter and source-probe tool; `evidence/` contains exact data banks, resource directory indices, full source-frame crosswalk copies, provenance reports, measurement and CI build logs; `previews/` contains unaltered pixel-art idle PNGs and source texture-atlas contact sheets; `dependencies/` contains CP477/479/481 native library code; `tests/` contains the synthetic pixel-exact test. The **private Drive ZIP** includes the original 98 user-provided YYTEX texture sources, the original resource `data.win`, manifest and move-property JSON so the asset bank is self-contained. The public GitHub source tree includes none of these commercial raw bytes. Original part locations and hashes remain recorded. Existing CP481 full frame mappings are also included for one-file handover.

**Protected:** CP125 Golden Master, CP380 Arcade Master, Royal Rumble, CP475 approved geometry and earlier CP481 source. PR #37 remains unmerged, development branch `cp381-create-a-pro`. This is an asset-production checkpoint, **not** acceptance of new playable characters, native hit/timing logic, or full native arenas. Project completion remains at the previously reported 76%, no arbitrary increase.

## Durable private Google Drive source-master recovery

The full, self-contained 186,702,963-byte source-master ZIP is split into four binary segments in the existing `SWF_RetroMania_Processing` folder. These are **parts of one ZIP**, not four checkpoints. Reassemble using the included `source/restore_cp482.py`, and the manifest at:

- Parts manifest: https://drive.google.com/file/d/12UyrujCx1IhocTXkoUTWtQeaPjMH_ScF/view
- Part 01: https://drive.google.com/file/d/1Lw1LGBBYi-QnpW-dC5SuKhg_QUG1ul8z/view
- Part 02: https://drive.google.com/file/d/1wQo07cSIaclmudorQvA12ZAtQPVCleRG/view
- Part 03: https://drive.google.com/file/d/1dqMsq_oQKRsvtXiNLnHmsxZp1YypV3mn/view
- Part 04: https://drive.google.com/file/d/1qAPXouL_YjEleTEVxUMQG66vqFQQGpNA/view
- Engineering-only consolidated zip (without commercial game assets): https://drive.google.com/file/d/17hfbMK4MCIR9dXUmb3K7Y_eVj7hJRBzH/view

Master ZIP SHA256: `b0c39b917931c23f44e253934d08bd1033d028d1012645680fcf00398d162f04`. All four Drive segment sizes and SHA256 hashes were checked against the manifest. The restore utility rejects altered or missing segments and verifies the reconstructed ZIP CRC. No donor bytecode or artwork is committed to GitHub.
