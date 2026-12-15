# CP436 — Native WWF Superstars two-palette source rendering

**Source:** CP435 corrected recovered WWF Superstars 1989 files. No new artwork generated.

## Genuine local native executable results (14 December 2026)

A *separate source clone* of the user's protected CP380 native SDL2 engine was patched using the exact unified diff shipped at tools/wf1989/cp436_native_palette2.patch. The patch touches src/engine.h, src/package.c, src/sprite.c, tools/pack_wrestler.c and adds two WF1989 palette-policy C files. Original Golden Master, CP380 six-part archives, original native Rumble source, and main branch are unchanged. Native Clang full rebuild and link succeeded.

**Hulk Hogan:** corrected source-captured 1989 44×87-pixel RGBA crop has 21 opaque colours, 1,450 opaque source pixels. The new deterministic source tile stage emits **16 tiles**, two original source palette banks and a source-palette selector in each own pose record. The native game compiled a real slot 21 pak with sections "palette" and "palette2", rendered a genuine 120-frame WWF native game scene and logged successful allocation of the extra palette bank. The native RGB screenshot pixel audit found **1,428 of 1,450 original source pixels exactly identical** with mirrored 1:1 source crop at image origin 115,68. The 22 nonmatching source pixels are all located at the source's bottom row y=86, where the actual engine's ring rope draws over the sprite. No other original source pixel changed. Full P6 native image SHA256: d3f5eec9772b034aceda046db2569e432270faf5695e918a99f16f1b201a6a95.

**André:** existing 20-tile single-source-palette pack still renders unchanged in a real 120-frame match. The new engine's P6 frame is **byte-identical** to CP435, SHA256 c6cabafba7366c1c8b37f2184d41434f4fd533de691163b5f1b86692886d1e3e. Source original 49×102, 15 colours. No palette edits, scale changes or avatar changes.

**Gameplay protection:** 1200-frame selftest SHA64 74c7ed06cbd31352, unchanged. Original rumble.c SHA256 1e2ac845407f8e4fc599606718e10604d57b3181bb251ef8e9352d5c02a7f91f. Native palette borrow respects occupied wrestler banks, shared weapon/referee palettes and resets; extra bank is invalidated if a late stock wrestler reclaims it. On exhaustion, offending sprite tiles are skipped rather than painted with another wrestler's palette. This behavior needs genuine crowded-match testing before certification.

**Defect surfaced:** with both 1989 partial-art clone slots 20 and 21 in one match, the existing engine rejects missing source animation as IDENTITY BLOCK foreign holder, exit 86. This is **not a successful playable duo**. No identity-check bypass or fake frames were introduced. It is a real native acceptance gate to resolve with source-owned animation sequences.

## Source and CI boundaries

GitHub stores source-only tile staging, reviewed exact engine patch, C bank-index dispatch, tests, LLVM and Ghidra CI; all proprietary source image, compiled native engine, screenshots, logs and binary paks stay only in the private consolidated ZIP and Google Drive. The synthetic source regression tests are not a substitute for real-native screenshots. Ghidra decompiles the compiled CP436 source C palette selector and original C compositor in a Linux shared object, **not** copyrighted original 1989 firmware or private 1991 full engine.

Eight-person state: original source poses available 2 (Hogan, André), native lossless poses 2, confirmed complete independent playable wrestlers 0, missing authentic full animation sequences 8, other source poses not yet recovered 6. RetroMania follows completion of Superstars as approved. Do not polish HUD/avatars individually. Overall project progress remains 70%.
