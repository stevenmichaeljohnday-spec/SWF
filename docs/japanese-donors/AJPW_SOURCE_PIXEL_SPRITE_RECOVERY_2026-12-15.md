# All Japan 1993 — source-pixel sprite recovery engineering — 15 December 2026

**Scope fixed: sprites only.** This workstream does not extract moves, animation sequences, AI, gameplay data or match logic. No native engine/player-slot integration.

## Actual code added
- `tools/donor_extractors/ajpw_sprite_reconstruct.py`: reconstructs original 4bpp SNES pixels from 544-byte OAM, 65,536-byte VRAM and 512-byte CGRAM memory captures; performs per-OBJ 8–64-pixel size mapping, OBJ name-table selection, palette decoding, horizontal/vertical flip, screen clipping, OAM-priority compositing, and transparent original-resolution PNG export.
- Produces `full_plane_RGBA.png`, anonymous `unknown_attr_XX_original.png` candidates, `candidate_contact_sheet.png` and per-file SHA256 `manifest.json`.
- Rejects incorrect dump sizes and invalid OBJ base/name-table settings. Requires explicit OBJSEL parameters. **The original NJPW 0xC000 OBJ base and 0x60 OAM attribute are never presumed valid for All Japan.**
- `test_ajpw_sprite_reconstruct.py` covers source-native tile colours, palettes, flips, name table, transparent PNGs, corrupt dumps and evidence flags with **synthetic** test data.
- Added `.github/workflows/ajpw-sprite-extraction.yml` for independent GitHub Clang, LLVM, ASan/UBSan and Python/Pillow sprite tests.

## Local verification and limits
The local sprite renderer and regression suite PASSED using generated synthetic OAM/VRAM/CGRAM data. Existing C11 memory-auditing tool was rebuilt with strict Clang, ASan/UBSan and LLVM IR; its synthetic regression suite PASSED.

**No original All Japan ROM or verified AJPW OAM/VRAM/CGRAM source dump was accessible in the current mounted files or filename searches of connected Google Drive.** Previously recovered original ROM was named `Zen-Nihon Pro Wres (Japan).sfc`, 2,097,152 bytes, CRC32 `E00FDC09`, but its Drive file ID was not recorded in the retrieved handover. Therefore **zero new authentic AJPW wrestler sprites** are certified or exported in this step; **0/16 named AJPW sprites** remain authenticated.

The new renderer groups OAM entries by full attribute only as review candidates. A matching attribute is **not** a wrestler identity; incomplete silhouettes, repeated characters and non-wrestlers must be filtered using named in-game evidence. A real source dump and correct OBJSEL register capture remain mandatory before certifying artwork.

## Usage
```sh
python3 tools/donor_extractors/ajpw_sprite_reconstruct.py /path/to/original/mesen_dump /tmp/ajpw_candidates \
  --frame 3600 --obj-base 0xC000 --obj-size-mode 4 --name-select 4096
```
**The values in this command are examples, not confirmed settings for AJPW.** Obtain actual OBJSEL register and frame data from the original game and substitute correct values.

```sh
python3 tools/donor_extractors/test_ajpw_sprite_reconstruct.py
clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic tools/donor_extractors/ajpw_memory_audit.c -o /tmp/ajpw_memory_audit
python3 tools/donor_extractors/test_ajpw_memory_audit.py /tmp/ajpw_memory_audit
```

## Ghidra and original game evidence
The existing repository has remote Ghidra support in GitHub Actions. Ghidra may be used to inspect the **original AJPW HiROM** for graphics DMA, tile OBJSEL configuration and selected-character structures when source bytes become accessible. No Ghidra analysis of this game's original ROM was performed in this step; no native binary reverse-engineering success is claimed.

## Next action
Retrieve the original AJPW ROM or original named-match memory captures from connected archived materials; capture frame, OAM, VRAM, CGRAM and OBJSEL metadata; export original-colour standing sprite for each wrestler and independently verify identity by game evidence. Then produce 16-body original sprite sheet for approval before any WrestleFest art treatment.

**Protected:** Golden Master, CP380 Arcade Master, Royal Rumble, main native gameplay, NJPW CP13 approval. No checkpoint-number inflation; fold these source changes into the next actual consolidated main checkpoint.
