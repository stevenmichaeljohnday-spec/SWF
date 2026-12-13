# CP423 — Original Superstars video reconstruction boundary
Date: 2026-12-13. Continues CP422 on PR #37.

## Actual implementation
- Verified recovered Superstars ROM bank from CP422 remains an unchanged, private source: six complete graphic ROM components, 16,384 16x16 4-bit indexed tiles. The ROM tiles remain outside GitHub.
- Reimplemented the video *rendering rules* documented in MAME's BSD-3-Clause Technos `src/mame/technos/wwfsstar.cpp`: five 16-bit words per sprite, 0x400 sprite RAM, 0x300 byte palette RAM, sprite enable, two-tile vertical chaining, x/y 9-bit positions, flips and palette banks.
- `wf89_video.[ch]` reads source sprite packets and draws decoded indexes onto a transparent RGBA buffer. Pen 0 is transparent. `xBGR444` sprite palette uses 128 + bank*16 + pen (the MAME `GFXDECODE_ENTRY` sprite base).
- `wf89_capture_render.py` accepts private **verified decoded tile NPZ**, actual 0x400-byte sprite RAM and 0x300-byte palette RAM snapshots (big-endian 68000 words by default), then calls the compiled C compositor through ctypes to emit a 256x240 sprite-only RGBA PNG and audited packet-level JSON with input SHA-256.
- No wrestler identity, contact point, frame cadence, original 1991 move event or scale is invented from the tile indexes. Actor ownership must be mapped from actual emulated frame evidence.
- Clang C11 strict warnings, ASan/UBSan render regression, LLVM IR and synthetic Python RAM-to-PNG tests are independently testable. Ghidra CI imports the Clang compiled binary and checks three compositor functions.

## ROM blockers (unchanged)
The firmware yielded 11 of 14 expected original ROM members fully CRC verified; three embedded ROM entries were truncated or otherwise invalid in standalone deflate extraction. All six graphics ROMs are intact. A **full playable original emulator** and original RAM snapshots have NOT yet been recovered. The decoder's synthetic PNG and memory fixtures are not real original-game frames. Do not claim current eight wrestler art, portraits, HUD or genuine pose timings have been reconstructed.

## Scope protection
- CP422 eight-wrestler batch manifest and staging remains evidence gated, ready for authentic palettes/poses/avatar/HUD input.
- André will retain his authored giant height and body width, not inherit standard human scaling. Actual pixels/body contact require visual measurements after genuine frame capture.
- Existing 1991 physics/combat are the sole authority. No changes to Golden Master, CP380, Royal Rumble or native game source. Planning baseline 70% unchanged.

## Reproduce against legally held, locally staged source
```sh
clang -std=c11 -O2 -fPIC -shared tools/wf1989/wf89_video.c -o /tmp/libwf89_video.so
python3 tools/wf1989/wf89_capture_render.py \
 --tiles /private/source_tiles.npz \
 --ram /private/captured_100000_1003ff.bin \
 --palette /private/captured_140000_1402ff.bin \
 --lib /tmp/libwf89_video.so --out /private/frame_review
```
This creates only the SPR (sprite) layer, not FG0/BG0 or the full original game's video framebuffer.

## Next
1. Recover complete original emulator memory captures or other directly verified composed sprites and actual palette data. No fictional character ownership.
2. Build actor-level pose segmentation and timing analysis from sequential source frames, then identify all eight wrestler-specific animation sets.
3. Bulk construct actual SELECT PLAYER and HUD art with independent identity and costume mapping. Record André's measured body dimensions against 1991 WrestleFest, without altering native physics rules.
4. Validate full native match rendering and gameplay, then promote CP422 registry evidence flags.
