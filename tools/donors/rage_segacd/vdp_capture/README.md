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
