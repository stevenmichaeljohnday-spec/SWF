# Verified Sega CD Rage in the Cage standing roster — 15 December 2026

## Scope
Independent Super WrestleFest donor research; original 1993 Sega CD USA game graphics only. No generated pixels, no edit to protected Golden Master, CP380 Arcade Master or Royal Rumble; SWF engine integration is out of scope.

## Results
**20 of 20 original wrestler standing poses recovered and verified.** Original individual RGBA files retain authentic 4bpp source pixels, dimensions, per-frame colours, and transparent palette-index-zero. The optional 4x preview only uses nearest-neighbour magnification; original native assets are unscaled. An additional referee NPC PNG is available.

| ID | Character |
|---|---|
| 00 | Shawn Michaels |
| 01 | Yokozuna |
| 02 | Bam Bam Bigelow |
| 03 | Ted DiBiase |
| 04 | Razor Ramon |
| 05 | Lex Luger |
| 06 | IRS |
| 07 | Headshrinker Fatu |
| 08 | Headshrinker Samu |
| 09 | Randy Savage |
| 10 | Mr Perfect |
| 11 | Crush |
| 12 | Kamala |
| 13 | Undertaker |
| 14 | Bret Hart |
| 15 | Tatanka |
| 16 | Big Boss Man |
| 17 | Nasty Boy Knobbs |
| 18 | Nasty Boy Sags |
| 19 | Rick Martel |

## Validation
- Actual user-provided Rage in the Cage disc booted on a Clang-built, instrumented Genesis Plus GX libretro core using user-provided US Sega CD BIOS (MD5 `96ea588d647f2ab1f291279fc691663c`).
- Character select controlled through libretro; per-character original match screens, VDP VRAM/CRAM, hardware sprite attribute tables and metadata captured.
- Each wrestler's recovered opaque sprite pixels compared against its original game's corresponding framebuffer. **20/20 individual matches: 100% identical opaque pixels**.
- Native transparent PNGs typically measure 32–33 pixels wide by 84–87 high; original game's framebuffer is 256x224.
- Independently, a VDP scroll-plane diagnostic reconstructed original opening video with 71,680 / 71,680 RGB pixels matching a same-content actual-game frame.
- The verification archive contains same-frame original framebuffer and VDP proofs, extractor sources, complete roster JSON, full contact sheets and per-wrestler RGBA.

## Archive / integrity
Filename: `Rage_In_The_Cage_All_20_Standing_Sprites_VERIFIED.zip`.
SHA256: `fc790916eb51bdb4780b06430c9805a349c5e31eda5eeb38303047ee9a9eeb92`.
ZIP integrity validated: 135 entries, `testzip() == None`.

Commercial game disc, BIOS and serialized emulator save state are *excluded* from both this archive and the GitHub branch.

## Limitations / next work
- This completes **standing sprite extraction only**. The full move/animation library is not extracted and is **not** 20/20.
- Some original screenshot-matched sprite colours are visibly dark (notably Ted DiBiase, IRS and Nasty Boy Sags). Do not silently recolour original assets; isolate source palette/lighting variation during additional matching frames.
- Match sprite layering and appearance against the existing WrestleFest and WWF Superstars native assets before conversion for SWF.
- Work stays on `research/rage-segacd-tile-decoder-2026-12-15`; do not merge into or alter the protected releases.
