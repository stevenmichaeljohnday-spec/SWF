# CP423 — Original Superstars video reconstruction boundary
Date: 2026-12-13. Continues CP422 on PR #37.

## Actual implementation
- Verified recovered Superstars ROM bank from CP422 remains an unchanged, private source: six complete graphic ROM components, 16,384 16x16 4-bit indexed tiles. The ROM tiles remain outside GitHub.
- Reimplemented the video *rendering rules* documented in MAME's BSD-3-Clause Technos `src/mame/technos/wwfsstar.cpp`: five 16-bit words per sprite, 0x400 sprite RAM, 0x300 byte palette RAM, sprite enable, two-tile vertical chaining, x/y 9-bit positions, flips and palette banks.
- `wf89_video.[ch]` reads source sprite packets and draws decoded indexes onto a transparent RGBA buffer. Pen 0 is transparent. `xBGR444` sprite palette uses 128 + bank*16 + pen (the MAME `GFXDECODE_ENTRY` sprite base).
- `wf89_capture_render.py` accepts private **verified decoded tile NPZ**, actual 0x400-byte sprite RAM and 0x300-byte palette RAM snapshots (big-endian 68000 words by default), then calls the compiled C compositor through ctypes to emit a 256x240 sprite-only RGBA PNG and audited packet-level JSON with input SHA-256.
- No wrestler identity, contact point, frame cadence, original 1991 move event or scale is invented from the tile indexes. Actor ownership must be mapped from actual emulated frame evidence.
- Clang C11 strict warnings, ASan/UBSan render regression, LLVM IR and synthetic Python RAM-to-PNG tests are independently testable. Ghidra CI imports the Clang compiled binary and checks three compositor functions.

## Complete original Superstars archive recovered — important CP423 advance
- The original Basic Fun firmware contains a valid SquashFS v4 XZ filesystem beginning at IMG offset 10,406,912 bytes. The exact file `/wwe17/games/wwfsstaru7.zip` was reconstructed by parsing the SquashFS directory/inode references and all six regular-file data blocks.
- **14 of 14 original ZIP/ROM members CRC verified**, including the three previously inaccessible through naive embedded deflate scanning. The original owned ROM ZIP is 1,513,321 bytes, SHA-256 `93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6`. The earlier 11/14 report remains historical only, not the current recovery status.
- `firmware_sqfs_recover.py` reproduces the extraction from the supplied original IMG, validates the sixteen-bit SquashFS metadata blocks and XZ/uncompressed data extents, enforces all fourteen member CRCs and exact six sprite ROM lengths. Synthetic SquashFS + ZIP regression exercises the reader without commercial ROMs in CI.
- Full ROM archival recovery does **not** mean emulator execution or source-frame palettes/timings are yet proven: local MAME 0.242 cannot start without several missing shared libraries in this environment, so actual per-wrestler sprites/HUD/captures remain unverified. No commercial ROM data committed to GitHub.
- Captured-source video compositor tests are synthetic and labelled as such. No eight wrestlers were made native-playable in this checkpoint.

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
1. Run recovered full US revision 7 source in a compatible emulator and capture the actual 0x400 sprite RAM plus 0x300 palette RAM across gameplay / SELECT / HUD scenes. No fictional character ownership.
2. Build actor-level pose segmentation and timing analysis from sequential source frames, then identify all eight wrestler-specific animation sets.
3. Bulk construct actual SELECT PLAYER and HUD art with independent identity and costume mapping. Record André's measured body dimensions against 1991 WrestleFest, without altering native physics rules.
4. Validate full native match rendering and gameplay, then promote CP422 registry evidence flags.

### Reproduce full ROM archive recovery locally
```sh
python3 tools/wf1989/firmware_sqfs_recover.py \
  --firmware /private/basicfun_original_firmware.zip \
  --report /private/source_recovery_report.json \
  --private-rom-output /private/wwfsstaru7_recovered.zip
```
This private archive must not be committed to the public GitHub tooling or rebranded as newly generated art.
