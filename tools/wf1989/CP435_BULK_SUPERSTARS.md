# CP435 — WWF Superstars 1989 bulk roster art intake

## Priority / architecture

The user has explicitly approved **eight-person source import first**, then era-relevant RetroMania, followed by consolidation of duplicate gimmicks and mass HUD/SELECT refinement. This checkpoint replaces character-specific one-off intake with a reusable, deterministic source-verified bulk stage. Original 1989 source pixels are never retinted, regenerated or silently quantized. The existing 2012 41% scale rule does not apply to 1989 Technos artwork, which remains at original 100% source scale.

## Actual original-source audit and native engine evidence

Read the corrected CP426 user-provided source captures, **not the uncorrected Honky-as-Hogan early test**. The genuinely recovered original RGBA actors at this time:

- André the Giant: authentic 49x102 pixels, 15 opaque RGB colours, original pixel SHA256 `3d3cde1ff5d7d2dbc3db822378bdd9ab70cb8b7b5222e4673699a2edf770072d`.
- Hulk Hogan: authentic 44x87 pixels, **21 distinct opaque RGB colours**, original pixel SHA256 `5b19db3e9aa75ae0e101a60b11333c70346e1e69ae6df977adc558e5666d3b40`.
- Other six: current reviewed historical roster identities known, but **no original independent poses authenticated in this local checkpoint**. They remain strictly `SOURCE_POSE_NOT_RECOVERED` until real captures arrive.

**Source colour limitation:** the 1991 native sprite body palette holds 16 pens: transparency + at most 15 opaque colours. Hogan's crop legitimately has 21 opaque colours, therefore the generic single-palette ingester **must not** shrink them to 15. The CP435 deterministic audit finds two palette groups for the 16 visible nonempty 16x16 source tiles (15 and 14 colours respectively), without changing a single source pixel. This is a **palette architecture plan**, NOT an integrated 2-bank native figure; actual engine bank conflict handling and per-tile mapping remain pending.

**André native verification:** The same 20-tile lossless single-pose output as bespoke CP434 was reproduced through `wf89_bulk_source_stage.py`. Exact `sheet.png`, `poses.json`, `palette.json`, `tiles.json` **byte-identical** to the prior verified native CP434 single pose. An actual rebuilt native CP380 engine then successfully packed `cp435-superstars-bulk-lab` and ran 120 game frames (`WF_PICKS=20,2,1,3 WF_SEATED=1 WF_ROMARENAS=1`, headless) using the bulk stage. The full native 320x240 P6 match screenshot is **byte-identical** to the CP434 original native André scene at frame 120; screenshot SHA256 `c6cabafba7366c1c8b37f2184d41434f4fd533de691163b5f1b86692886d1e3e`. Native runtime confirms package: `wrestler 20 = clone of 08 ("ANDRE THE GIANT")`, `sheet loaded from pak (20 tiles, wide ids)`, `poses loaded from pak (wide ids)`.

## This checkpoint does NOT claim

- That all eight Superstars are now native playable. **Native fully independent wrestlers: zero** in this batch.
- André's real movement, independent mechanics, AI, complete attack/victim sequences, or source poses beyond the original standing image. He still has temporary Earthquake gameplay inheritance.
- Hogan's 21-colour source integrated into the 1991 engine. His source is recovered and **lossless multi-palette engineering planned**, not playable.
- That the other six have original sprite poses or real gameplay art imported.
- That real 1989 sprite sequences were timed or that the 1989 full ROM was decompiled. Ghidra examines our compiled C original-reference renderer/decoder, and strict Clang/LLVM/ASan/UBSan verifies it separately.

## Isolation and protected originals

Only separate scratch native development copy and GitHub `cp381-create-a-pro` draft branch are touched. Original Golden Master, original CP380 archives and Royal Rumble untouched. Generated binary source pixels stay in the consolidated private checkpoint and Google Drive only; not committed to GitHub. No existing wrestler identities or gimmick files are deleted. Overall 70% remains unchanged.

## Next engineering targets

1. Implement safe native per-tile palette mapping and dynamic second-body-bank borrowing, test with stock/clone pair overlap, no Rumble change.
2. Capture independently owned authentic original 1989 animation sequences for all eight from consecutive source frames; assign actual observed timing, collision profiles and victim cells.
3. Expand native source packages for all eight, then consolidate identities/gimmicks and bulk process SELECT/HUD from authentic source portraits as appropriate.
4. Only after Superstars phase passes native gameplay verification, bring in era-relevant RetroMania assets.