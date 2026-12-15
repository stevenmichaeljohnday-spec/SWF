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
