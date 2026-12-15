# Ocean WWF European Rampage — 11 original-colour wrestlers recovered (15 December 2026)

**Status: recognisable visual inspection candidate; NOT owner-approved or imported into the game.**

## Exact Drive artifact and checksums

- **Google Drive:** https://drive.google.com/file/d/1r1DjEt2LtgElRIESPR6Pn_LjFzNFR6LG/view
- File: `SWF_European_Rampage_11_Original_Colour_Sprite_Sheets_WIP.zip`
- Size **918,320 bytes**; SHA-256 **`5f8e3299032037cfd7eeefc27668464e99b466d5d5086009e0b31d2b7e0baf3e`**.
- Original verified ZIP local hash and Google Drive metadata readback matched.
- ZIP entries **29**, integrity passed.
- `EUROPEAN_RAMPAGE_11_ORIGINAL_STANDING_SPRITES.png`: named original-colour 11-wrestler gallery on dark background, source 32x44 per pose, displayed 4x nearest-neighbour.
- `EUROPEAN_RAMPAGE_11_FULL_SOURCE_ATLASES.png`: 11 original full-animation source atlases in a labelled overview (magenta background keyed for viewing).
- `original_full_atlases/`: **11 original unmodified 320×528 source PNGs**, with SHA-256 recorded in `PROVENANCE.json`.
- `standing_32x44_RGBA/`: 11 individual original-pixel candidate front-facing poses (crop x=32,y=0,width=32,height=44 of the corresponding source image; only RGB 255/0/255 becomes transparent).
- `reproduction/`: self-contained Python 3 + Pillow scripts.

## Critical provenance and technical honesty

Source of original-colour art: **Codetapper's Amiga Site** https://codetapper.com/amiga/rips/wwf-european-rampage-tour/ ; pre-existing, independently published genuine Amiga game sprite rips. This workstream recovered and visually composed 11 **third-party archival artwork sheets**. Do **not** describe the RGB sprites as newly decoded from our raw disks.

The original Ocean `WWFEuropeanRampageTour_v1.1_1298.lha` is separately on Google Drive. Earlier local research recovered 44/44 RNC blocks with checked packed and decompressed CRC16, including twelve 84,480-byte graphic banks, but the earlier 4-bitplane grayscale visualization was corrupted in appearance and rejected as a visual deliverable. Do not imply those fragment previews were accepted.

## GitHub execution evidence

- Independent branch: https://github.com/stevenmichaeljohnday-spec/SWF/tree/donor-amiga-ocean-20261215
- **Successful original-colour image retrieval CI**: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49554314380
- Artifact: `ocean-amiga-codetapper-unaltered-pixel-reference`, GitHub Actions artifact ID **16887025266**, containing 11 source PNGs, source URLs, exact SHA256, and dimensions. GitHub Actions verified the original archive HTML links were present; relative `/amiga/rips/.../assets/` paths returned 404, but public `https://codetapper.com/assets/wwf_european_rampage_tour/wrestlers/` root succeeded. The images were downloaded from the linked same-host source with no generative modification.
- **Earlier Clang/LLVM/Ghidra CI verified**: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49552227800 . Its Ghidra 12.2 proof covers native RNC metadata scanner structure **not** original Amiga executable disassembly.
- Source-only exact crop verifier: `tools/donors/ocean_amiga/stand_candidate_from_coloured_rips.py`.

## Eleven roster references, source 32×44 candidate standing sprites

Hulk Hogan; Randy Savage; Ultimate Warrior; Bret Hart; Ted DiBiase; IRS; Typhoon; Brian Knobbs; Jerry Sags; Road Warrior Hawk; Road Warrior Animal.

Each complete original 320×528 PNG is retained. Its source image comprises a 10×12 cell arrangement of 32×44 pixels, but paired-wrestler moves and art crossing cells mean **120 discrete complete original game animation frames per character must not be claimed**. The pose chosen is the second source cell of the first row. Original palettes are preserved from the original archival rips.

## Scope/next

- Hold for visual acceptance of source colours, actual standing pose, proportions and art quality before any WrestleFest geometry experiments.
- Establish original disk-bank-to-Codetapper-source association, gameplay animation metadata, true independent frame boundaries, frame timing and mask data.
- **WWF WrestleMania (1991 Amiga) is not yet recovered** as an equivalent authentic wrestler atlas library. Its art uses different loader/graphics organisation. Keep the first game's extraction independent and substantive. Do not use European Rampage sprites to pass off WrestleMania completion.
- Preserve Golden Master, CP380 Arcade Master, Royal Rumble and main PR #37. This is an independent source-donor WIP with no conflicting main-timeline CP number and no executable integration.
