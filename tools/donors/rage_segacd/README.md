# Sega CD Rage in the Cage donor research

**Scope:** read-only inspection of original Rage in the Cage `.CHR` and `.TAB` assets. Does not modify Super WrestleFest engine, Golden Master, CP380, or Royal Rumble.

## Verified character decoder

`rage_chr_decode.c` is a standalone Clang-compatible decoder. Build:

```sh
clang -std=c11 -O2 -Wall -Wextra -Werror -o rage_chr_decode rage_chr_decode.c
./rage_chr_decode BRET.CHR BRET.4bpp
```

Output is 32 bytes per 8×8 tile, two native 4-bit palette indices per byte. The game-specific colour lookup table is **not yet reconstructed**; do not assume diagnostic colours match the Sega CD.

`.CHR` offset 0x00 holds 28 cumulative big-endian 32-bit tile counts, and 0x80 holds 28 corresponding big-endian file offsets. Groups 0–26 store a 32-bit occupancy mask, a default byte and one override byte for each set bit in the mask. The final group at `offset[27]` consists of raw 32-byte tiles.

Validated on 20 wrestler assets plus the referee. 194,045 native 8×8 tiles total, including the raw group.

## TAB structure

`rage_tab_inspect.py` reads four sections delimited by five initial 16-bit big-endian offsets. Section 1 records poses and signed position bytes. Section 2 records graphics command streams terminated by 0x8000. Section 3 supplies logical-to-physical stream offsets (**non-monotonic**, shared references). Section 4 holds component records. Treat stream opcodes and part transform bytes as **unresolved** until confirmed against the original Motorola 68000 rendering routine.

An exploratory pose-zero renderer exists locally but yields misplaced pieces and synthetic diagnostic colour values; it is not evidence of a correctly assembled standing wrestler. **Do not present its output as approved sprite artwork.**

## Research next steps

- Disassemble the original game executable's tile stream interpreter to establish high-bit graphic commands, tile stepping, transforms and sprite origin.
- Recover original palette mapping.
- Verify a standing frame visually against the actual running game, then batch-export 21 independent standing PNGs and a labelled roster contact sheet.
- Keep original donor assets separate from engine production assets until visually approved.


## Research update — 2026-12-15: stream packing evidence

- Independently recompiled `rage_chr_decode.c` with `clang -std=c11 -O2 -Wall -Wextra -Werror`, and compared **every byte** of its output against the separate Python decoder for 20 wrestler files and the referee. **21/21 exact byte matches**, 194,045 total 8×8 graphics tiles.
- Added `rage_pose_probe.py`, which renders a **clearly labelled exploratory** pose-zero contact sheet from all 21 game asset pairs and `rage_stream_alignment.py`, which compares consecutive graphics-tile edge continuity.
- The new edge test finds **vertical opaque-edge continuity is higher than horizontal for all 21 characters**. Examples: Bret 39.94% vertical vs 29.14% horizontal; Savage 31.84% vs 21.48%; Yokozuna 37.20% vs 20.67%. Deterministic shuffled vertical baselines are lower.
- This is useful evidence of column-major packing within uninterrupted tile-word runs, **not** proof of full-body sprite assembly. New pose-zero visual probes still show mispositioned horizontal bands. In particular, the current row/column control-word meaning and palettes remain unverified. Do not promote these diagnostics into the SWF playable roster.
- GAME.BIN contains a 68000 `cmpi.w #$8000,D0` instruction at file offset `0x4E00`; it is an executable search lead, **not yet a proven reference to the TAB stream renderer**.

### Reproduce the alignment test

```sh
python3 rage_stream_alignment.py --tab-dir original --decoded-dir decoded --output scores.json
python3 rage_pose_probe.py --tab-dir original --decoded-dir decoded --out diagnostics
```

Dependencies for Python image diagnostics: `Pillow`. The original palette is not used; colours are an explicit synthetic debugging palette.


### Source provenance and sanitizer validation

- Added `rage_iso9660_verify.py`: enumerates the original Sega CD raw Mode-1/2352 ISO9660 file records and checks each extracted character file against the corresponding original disc extent. **42/42 original .CHR/.TAB files byte-identical; 0 missing, 0 mismatches.**
- Rebuilt the C tile decoder with **Clang AddressSanitizer and UndefinedBehaviorSanitizer** and processed all 21 character assets without sanitizer errors.
- The local research bundle includes the 21-character UNVERIFIED pose-zero diagnostic sheet, individual geometry probes, edge-continuity scores, and the original-ISO comparison manifest. **There is still no visually approved standing-wrestler sprite.**

## New finding: 14-bit CHR tile references (2026-12-15)

**Supersedes 13-bit pose-rendering hypothesis only.** The native CHR decompressor remains correct.

A controlled, same-sequence/same-valid-pair comparison establishes that retaining `0x2000` as part of the CHR tile address produces dramatically more matching opaque edge pixels in every one of the **20 wrestlers** tested. For example, Bret Hart rises from 10.95% to 31.51%; Randy Savage 8.59% to 26.11%; Yokozuna 10.10% to 37.59%. See `rage_tile_address_test.py` for the reproducible across-roster test. The reference mask candidate is `word & 0x3fff` instead of `word & 0x1fff`.

The referee has a substantially smaller decoded dictionary (919 tiles) and many words reference beyond it; the test excludes out-of-bounds comparisons and makes no claim about referee graphics.

**Important additional observation:** Pose zero is identical across all 20 wrestlers, referencing graphics streams 16, 17 and 8, positioned at signed coordinate pairs (-32,-98), (-28,-66), and (-29,-21). This strongly suggests a reusable standing-pose geometry specification. Stream 8 contains foot/shadow graphics; first-frame structure is now reproducible for the entire roster. It does **not** establish proper column breaks, flip flags or original game colour mapping.

A 14-bit vertical-column geometry experiment produces more coherent body fragments, but some are still visibly out of place, and the output is marked DIAGNOSTIC, not a verified standing sprite.

The `0x4E00` 68000 executable match remains a candidate and has **not been verified** as the relevant renderer.
