# AJPW 1993 original sprite recovery: eight named source-authentic wrestlers (15 December 2026)

## Scope and current acceptance
**Reference-only sprite extraction.** Do not register wrestlers, modify runtime graphics, author moves or animations, or alter gameplay. Protect the Golden Master, CP380, Royal Rumble and accepted NJPW CP13.

**Authentic named roster recovered: 8 / 16.** Ten original native-resolution 32-bit transparent RGBA sprite samples from five distinct in-game matches. Source names were read from the original game's HUD, not inferred from attire.

| Original match HUD | Native source artwork recovered |
| --- | --- |
| BABA vs KOBASHI | Giant Baba, Kenta Kobashi |
| KIKUCHI vs OGAWA | Tsuyoshi Kikuchi, Yoshinari Ogawa |
| TSURUTA vs KIMURA | Jumbo Tsuruta, Rusher Kimura |
| SPIVEY vs KIMURA | Dan Spivey, second Rusher Kimura sample |
| PATRIOT vs KIKUCHI | The Patriot, second Tsuyoshi Kikuchi sample |

## Verified original-source data
The verified SNES ROM in existing connected Google Drive is [Zen-Nihon Pro Wres (Japan).zip](https://drive.google.com/file/d/1hdjPfHSbJXxZB6xq_SfXaavB0EhilCaD/view), containing `Zen-Nihon Pro Wres (Japan).sfc`. ROM size: 2,097,152 bytes; CRC32 `E00FDC09`; SHA256 `f467125f8d3fa84396f606ea6dd66bdfebf2752e0abe3ef47342a0c3d4eb1756`.

Emulator Mesen 2.1.1 Linux, original game running with port 1 `SnesController` (the default `None` prevented earlier game progression). Five live matches observed with named HUDs. Frame 1300 for each was archived with unmodified Mesen game screenshot, full 544-byte OAM, 65536-byte VRAM and 512-byte CGRAM.

SNES sprite parameters (original game): PPU `oamMode=1` (8/32 pixel), `ppu.oamBaseAddress=24576=0x6000` **VRAM WORD address** => `0xC000` **VRAM BYTE offset** for decoder. Alternate name table displacement confirmed by visual/RGB matching at **8192 bytes**. Mesen's value **must not** be mistaken for a raw byte address. SNES 5-bit BGR channels must be expanded using **`(v << 3) | (v >> 2)`**; using `v*255//31` yielded colour mismatches.

## Native independent source-artwork proof
Clang 17 compiled `tools/donor_extractors/ajpw_source_pixel_verify.c` with optimized strict C11 and libpng, and with AddressSanitizer/UndefinedBehaviorSanitizer. It independently compared the opaque pixels of each of the ten original transparent PNGs to the 256x224 screenshot at the recorded native x/y bounds.

**10 / 10 pixel checks PASS, 9,033 / 9,033 opaque source pixels exact RGB, zero mismatches, zero partial-alpha pixels.** An intentionally corrupted PNG failed as expected. LLVM IR was successfully emitted. This proves fidelity to the original captured frame; it does **not** prove the pose is the perfect standing/idle frame or grant final visual approval.

Use:
```sh
clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic \
  tools/donor_extractors/ajpw_source_pixel_verify.c -lpng -o /tmp/ajpw_pixel_verify
/tmp/ajpw_pixel_verify path/to/game_frame_1300.png path/to/named_sprite.png X Y
clang -std=c11 -O2 -S -emit-llvm tools/donor_extractors/ajpw_source_pixel_verify.c \
  -o /tmp/ajpw_pixel_verify.ll
```

## Preserved archives and branch
Existing original CP4 comparison material is preserved unmodified from [SWF_Japan_Donor_16_Bodies_CP4.zip](https://drive.google.com/file/d/1NW5cFH4FS_VAfw5UMHyvvj3JMNzbaD2n/view), including five unidentified original AJPW wrestler views and one referee. Original preliminary sprite archive [AJPW first recovery](https://drive.google.com/file/d/12jjWdhS4t3YTRXmgtMkEN_5IuQdpSLjy/view). No unsupported name certification is assigned to old anonymous captures.

The resulting generated archive `SWF_AJPW_8_Named_Source_Authentic_Sprites_2026-12-15.zip` is a validated **conversation download**, containing 10 original PNGs, 5 original HUD screenshots and source-memory triplets, CP4 original views, full per-image manifest and SHA256 provenance, a review-only contact sheet, capture/decoder scripts and Clang/LLVM independent audit evidence. It has **not been independently confirmed uploaded to Google Drive**. Avoid claiming it has been mirrored until upload verification succeeds.

GitHub branch: `cp381-create-a-pro`, [PR #37](https://github.com/stevenmichaeljohnday-spec/SWF/pull/37). Existing GitHub Ghidra 12.2 CI can assist if ROM disassembly becomes necessary; no AJPW ROM Ghidra analysis is certified in this stage.

## Remaining work
Continue **the remaining eight source names** through verified game HUD match selection, recover full original-resolution standing/idle sprites where available, validate new artwork with the same Clang/LLVM pixel checker, then create original-versus-WrestleFest Treatment B geometry/palette comparisons **for visual approval only**. Do not embed in game. Fold this into the next legitimate consolidated main archive, not a fictitious checkpoint.
