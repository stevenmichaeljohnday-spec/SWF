# Sega CD Rage: original-hardware VDP capture

**Why:** The earlier speculative CHR/TAB pose renderer does not produce recognisable wrestlers. This is a separate route: extract **already assembled graphical state** from an actual running Sega CD emulator.

## Inputs

- VRAM: exactly 65,536 bytes from Sega/Mega Drive VDP at one paused game frame.
- CRAM: exactly 128 bytes from **the same frame**.
- SAT address: actual Sprite Attribute Table base selected by VDP register #5 at capture time (0x200-aligned).
- Screenshot or recorded game frame for verifying wrestler identity, crop boundaries and appearance.

## Process

Run the supplied Sega CD cue image and its two audio/data tracks in an emulator that supports Sega CD, such as Genesis Plus GX or BlastEm. The emulator requires a compatible Sega CD BIOS, not included here. At a stationary frame, capture the VDP RAM blocks and SAT base. Then run:

```sh
python3 rage_vdp_capture.py --vram paused.vram --cram paused.cram --sat 0xF800 --out exported
python3 rage_vdp_capture.py --vram paused.vram --cram paused.cram --sat 0xF800 --crop BRET,30,30,115,170 --out exported
```

**All example values** (0xF800 SAT base and crop coordinates) are hypothetical. They must be replaced with actual emulator state values. Do not claim a wrestler was extracted based on the sample command.

The code reconstructs actual hardware sprite-linked-list order, column-major tile placement, flips, transparency and CRAM palette indices. The output is `VDP_original_sprite_layers.png`, optional per-region transparent PNGs and `capture_manifest.json`. The colour channels are scaled from original CRAM's 3-bit values (not CRT-calibrated).

```sh
python3 -m unittest -v test_vdp_capture
```

Four deterministic artificial-fixture tests cover CRAM, transparency, sprite link order, column-major patterns and H flip. The local reference version passed all four tests.

## Limitations

The tool cannot read a game CD image directly as if it were live VDP memory. It cannot run a Sega CD game without a Sega CD emulator and compatible BIOS. A dump must come from the running game.

**Important:** character graphics could be drawn into background planes as well as hardware sprites. If a game sprite layer omits the wrestler, capture full-frame rendered VDP output or add background-plane decoding. Hardware shadow/highlight, line limits and analogue colours are not modeled.

**Validation state:** Capture pipeline implemented; **zero full-body idle wrestlers recovered and independently verified as of this commit**. Do not import experimental assets into SWF.

Game sources, BIOS and protected SWF builds are deliberately not committed or modified. Research branch only.

References: [SGDK sprite format](https://github.com/Stephane-D/SGDK/blob/master/inc/vdp_spr.h), [Genesis Plus GX CD support](https://docs.libretro.com/library/genesis_plus_gx/), [BlastEm VDP debugging](https://github.com/johngrimmreaper/blastem).

## Emulation and automatic capture (Clang built, CI-verified)

An instrumented version of **Genesis Plus GX** now builds successfully from the upstream source on GitHub Actions using Clang; the CI artifact includes the matching *complete modified source* to comply with the emulator's source-distribution licence.

- No copyrighted Sega CD BIOS or WWF game files are bundled in the build.
- `patch_gx_capture.py --file upstream-emulator/libretro/libretro.c` injects an observation-only, post-frame VDP snapshot hook in a temporary emulator source clone.
- When an emulator frontend runs the patched core with `RAGE_VDP_CAPTURE_DIR=/existing/folder`, it writes four blocks from the same game frame: `frame_XXXXXXXX.vram-native`, `.cram-native`, `.sat-native`, `.reg` plus `.meta.json`. Defaults: first frame 0, one snapshot every 60 frames. `RAGE_VDP_INTERVAL=1` records every frame; select frame threshold with `RAGE_VDP_FIRST_FRAME=NNN`.
- `gx_memory_convert.py` converts Genesis Plus GX's little-endian host 16-bit VRAM and packed 9-bit B/G/R CRAM into the canonical bus bytes required by `rage_vdp_capture.py`.

Example: once the **real** files from a running Sega CD Rage game exist:

```sh
python3 gx_memory_convert.py --vram-native frame_00001800.vram-native --cram-native frame_00001800.cram-native --out-prefix frame_00001800
python3 rage_vdp_capture.py --vram frame_00001800.vram --cram frame_00001800.cram --sat REAL_SATB_FROM_META --out exported
python3 rage_vdp_groups.py --vram frame_00001800.vram --cram frame_00001800.cram --sat REAL_SATB_FROM_META --out candidates
```

The example frame and `REAL_SATB_FROM_META` are placeholders. Read the real numeric `satb` value from the same frame's `.meta.json` file. Never invent captures.

### Verification

- Clang builds a real upstream Genesis Plus GX shared library in CI; `retro_api_version()` returned 1 when loaded locally from the baseline build.
- Tests cover VDP sprite decoding, native-packed palette conversion, sprite proximity clustering and source instrumentation. An end-to-end test compiles the exact native C memory-dump helper with Clang, produces native memory snapshots, converts VRAM/CRAM and verifies the exact colour and alpha in an exported PNG. **Test pixels are synthetic, not WWF Rage game pixels.**
- **As of this handover: zero authentic full-body standing wrestlers verified.** A compatible USA Sega CD BIOS is not present in the supplied files or in the connected Drive searches, and actual game VRAM/CRAM has not been captured.

No changes to the SWF Golden Master, CP380, gameplay or Royal Rumble.
