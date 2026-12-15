# WWF WrestleMania 1991 (Ocean Amiga) — verified backwards-LZ source extraction (WIP)

**Date:** 15 December 2026. **Scope:** independent Super WrestleFest donor study. **Status:** compressed art recovered; original wrestler idle sprites **not yet assembled or visually approved**.

## Source provenance

Original Drive archive: https://drive.google.com/file/d/1ELuK0SnQz334QQa0yLZ-RO7b6uwbw_g3/view

- `WWFWrestleMania_v1.0_0205.lha` SHA256 `63987772ce58c5edbf4d344b91e653711b3c8bcacdcf369e837842c109206572`.
- Extracted `Disk.1`, 814,080 bytes SHA256 `c8d2f497d35b26bf758eeacb22907ab6af1328b55536a940ad46bee2f3d5fb0b`.
- Extracted `Disk.2`, 814,080 bytes SHA256 `1e5cfdd0d7ac2b6f0b889f67eb2e607ca2a6be1b2a437a02217ffc91325ebd45`.
- These are the **1991 Amiga Ocean** games, NOT the Midway digitised wrestling arcade title.

## Recoverable consolidated package in Google Drive

https://drive.google.com/file/d/13MGD_HS-VSnHnXHlh2pqtTRvILQ498iC/view

- Exact file ID: `13MGD_HS-VSnHnXHlh2pqtTRvILQ498iC`
- Filename: `SWF_WrestleMania_1991_12_Blocks_Source_Recovery_WIP.zip`
- **427,685 bytes**, SHA256 `5a09fafe5c0ad2c1f34f8a3069edb1958c0c56828fe498291b531411ecd2c24b`, **27 ZIP entries**.
- ZIP CRC test passed locally; exact SHA256 confirmed from Google Drive server metadata after upload.
- `START_HERE.md`, Python and C11 decompressors, LLVM IR, synthetic test fixture, 12 independently verified original compressed-block outputs, source file SHA256 provenance and full source block inventory. Secondary indexed-pixel 320×250 / 320×200 stills are **diagnostic only**, not full body combat sprites, and use an explicitly non-original grayscale viewing palette.

## Actual original 68000 format recovered

Original game Disk.1 executable routine at **0x1D66–0x1E1A**, with duplicate around 0xA983A, is a **backwards-reading 68000 LZ decruncher**. Compressed data blocks use 3 big-endian 32-bit header words: packed length, unpacked length, XOR checksum. The bytes `SABB` previously reported as a compression signature are simply instruction opcodes within this decompressor, not a data format magic string.

The independent **C11 and Python decoders recover 12/12 original source blocks with verified source XOR, exact output length, all packed bytes consumed and zero residual decrunch XOR**, with identical resulting SHA256 across BOTH implementations for all 12:

| Disk | Source offset | Packed bytes | Unpacked bytes | Packed XOR |
|---|---|---:|---:|---|
| Disk.1 | 0x00ED48 | 19,388 | 40,000 | 8504cbc4 |
| Disk.1 | 0x013910 | 19,640 | 40,000 | be4fd996 |
| Disk.1 | 0x0185D4 | 14,960 | 40,000 | 6004fae0 |
| Disk.1 | 0x03C000 | 27,740 | 113,280 | a5bbbf2c |
| Disk.1 | 0x053C00 | 11,296 | 32,000 | f8bf2fe6 |
| Disk.1 | 0x057800 | 11,556 | 32,000 | 40d2a42b |
| Disk.1 | 0x05B400 | 10,704 | 32,000 | da372daf |
| Disk.1 | 0x05F000 | 5,908 | 32,000 | 6110bd55 |
| Disk.2 | 0x000000 | 71,568 | 91,032 | b2e518d7 |
| Disk.2 | 0x012C00 | 70,660 | 91,032 | 3c173714 |
| Disk.2 | 0x024400 | 70,808 | 91,032 | 742356c1 |
| Disk.2 | 0x035C00 | 63,176 | 91,032 | ad23a6c7 |

**Total 725,408 original bytes recovered**.

The three 40,000-byte Disk.1 images reconstruct as authentic indexed 320×250 **wrestler introduction screens** showing Hulk Hogan, Ultimate Warrior and British Bulldog; these are NOT equivalent to combat-idle wrestler sprites.

The four 91,032-byte Disk.2 buffers demonstrably contain identifiable original wrestler **artwork fragments** when decoded as 16×16 4-plane tiles, but tile order, complete sprite geometry, idle animation and original runtime colours remain **unverified**. DO NOT generate fake full-body sprites or claim that a source block is equivalent to a complete wrestler.

## Toolchain and test evidence

- Reproducible C11 decoder in `tools/donors/ocean_amiga/wrestlemania_1991/wm91_unpack.c`; original game binaries remain on user's private Drive, not in GitHub.
- Strict Clang 17 `-Wall -Wextra -Werror -Wconversion -Wshadow -pedantic` local pass.
- LLVM IR emission local pass.
- AddressSanitizer and UndefinedBehaviorSanitizer passed representative original compressed blocks (0xED48,0x3C000, Disk2 0 and 0x35C00).
- **12/12** original source blocks C-vs-Python SHA-256 byte-identity pass.
- Synthetic independent 1-byte compressed fixture `A` and corrupted checksum negative test in GitHub workflow.
- **Successful remote CI** https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49568479261 — separate Clang/LLVM and Ghidra 12.2 jobs, complete PASS (verify exact job steps/logs before certifying).
- Ghidra is a **native C decoder** structural test only, NOT certified Amiga 68000 original game disassembly.

## Scope discipline / recovery next stage

1. Analyse original Disk.1 runtime sprite part placement and table offsets (68000) against four Disk.2 animation banks. Frame pixels are source-derived but tiles are **not** yet assembled into authentic silhouettes.
2. Recover actual idle stance, boots, masks, 16-colour register palette and source frame timing for each real wrestler.
3. Produce a source-only, genuine full-body indexed original-pixel sprite contact sheet matching user's 1991 Rage geometry-trial presentation requirement; request visual approval *before* SWF geometry or style conversion.
4. Retain six approved **European Rampage Treatment C** sprites unchanged; Golden Master, CP380, Royal Rumble and original approved roster protected. No main CP number allocated, no game roster import and no main-branch patch.

Prior WWFEuropeanRampage approved source handover: https://github.com/stevenmichaeljohnday-spec/SWF/blob/donor-amiga-ocean-20261215/docs/development/OCEAN_EUROPEAN_RAMPAGE_12_ORIGINAL_DISK_RECOVERY.md
