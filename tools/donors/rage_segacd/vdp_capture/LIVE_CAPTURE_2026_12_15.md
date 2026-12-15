# WWF Rage in the Cage — LIVE Sega CD capture (15 December 2026)

## What is genuinely verified
- User-supplied Sega CD USA v1.00 firmware (128 KiB, MD5 `96ea588d647f2ab1f291279fc691663c`) boots the user's original USA game disc inside the Clang-built, instrumented Genesis Plus GX libretro core.
- Captured actual framebuffer images, 64 KiB VRAM, 128-byte packed CRAM, SAT, VDP registers and capture metadata.
- Game ran beyond Sega licensing, through original Acclaim/Arena/Sculptured screens and into its `ONE FALL / BRAWL / CAGE MATCH / TOURNAMENT` menu.
- Corrected the headless libretro frontend to answer `GET_INPUT_BITMASKS` and deliver the complete 16-bit joypad mask. Real button pulses were detected by the core and altered the game's video sequence.
- The original intro's visible imagery lives in VDP scroll planes rather than the SAT sprite list: the captured SAT has one empty offscreen entry at (-128,-128). The code now renders planes A/B, using the game's own 4bpp pattern data, tile name attributes, CRAM, scroll registers and authentic palette.
- Live case: frame 5401 VDP reconstruction versus frame 5400 emulator RGB565 screenshot, 320x224: **all 71,680 RGB pixels identical (100%, max channel difference 0)**. Source capture is one frame later due to dump interval offset, but visual contents are identical. **No generated artwork.**
- `rage_vdp_planes.py` implements original-plane reconstruction, keeps layers as separate transparent PNGs, and offers the exact Genesis Plus GX RGB565 palette mapping (from upstream `core/vdp_render.c` `MAKE_PIXEL`).
- Local test suite: **19 passing Python tests** (15 existing and 4 plane-specific); prior emulator instrumentation was compiled with Clang and the original C tile decoder passed ASAN+UBSAN checks.

## Caveats
- **Zero of 20 standing wrestler sprites have been visually verified.** The validated image is an opening sequence, not a fight.
- A foreground wrestler in this game could be assembled in scroll planes rather than hardware SAT sprites. Need real wrestler-selection or match capture and correct crop/isolation. Do not falsely label arbitrary CHR/TAB assemblages.
- Our plane renderer assumes zero VSRAM vertical-scroll offset, a default layer priority and no window-plane intrusion. Those assumptions are **validated for one specific captured frame**, not for every screen/match.
- User-provided firmware and game disc are **not committed**. The Golden Master, CP380 Arcade Master and Royal Rumble are untouched. Research branch is `research/rage-segacd-tile-decoder-2026-12-15`.
- Use GitHub PR #37 only for concurrent development comparison; these donor tools are deliberately isolated.

## Reproduce
Place a compatible user-owned `bios_CD_U.bin` in `OUTPUT/system/`, and the game's cue/bin tracks at their original paths.
```sh
python3 probe_libretro_headless.py genesis_plus_gx_libretro.so OUTPUT game.cue --frames 6000 --capture-every 60 --screen-every 60
python3 gx_memory_convert.py --vram-native OUTPUT/frame_00005401.vram-native --cram-native OUTPUT/frame_00005401.cram-native --out-prefix OUTPUT/frame_00005401
python3 rage_vdp_planes.py --vram OUTPUT/frame_00005401.vram --cram OUTPUT/frame_00005401.cram --reg OUTPUT/frame_00005401.reg --out OUTPUT/planes
python3 -m unittest discover -s . -p 'test*.py'
```
This is a native source-pixel extraction system, **not a rebuild of Rage in the Cage**.
