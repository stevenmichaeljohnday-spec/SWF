# CP425 — Original 1989 Superstars bulk artwork compiler and real native package compatibility

## Source archaeology
The six CP380 archived parts were scanned directly (protected masters were NOT changed). Their pre-existing \`mods/superstars\` folder is **not** a genuine eight-wrestler original Superstars source package:
- Slot 13: "UNDERTAKER", \`clone_of:1\`, an 80x80 independent SELECT image and an authored indexed sheet/poses/palette package. That proves earlier CP380 packaging *format* capabilities, not 1989 authentic wrestler ownership.
- \`14.broken~\`: "HONKY TONK MAN", \`clone_of:8\`, a marked-broken draft; explicitly excluded.
- The mod description says: "15 HONKY TONK MAN (Slaughter clone + AI art). Slots 12-14 (Andre/Savage/Duggan) removed pending rebuild."
No original 1989 André artwork, native battle-ready move definitions or independent authentic HUD portraits were verified inside this mod. The Undertaker picture is not proof of André or 1989 Superstars sprites.

## Completed CP425: native artwork route
- The recovered 1989 six graphics ROM components, 16,384 exact 16x16 4bpp tiles and the CP423 C compositor are intact.
- \`wf89_native_pack.py\` takes **reviewed original composed 256x240 RGBA captured frames**, separately supplied authentic SELECT and HUD artwork and measured source body geometry. Rejects missing or unverifiable SHA256, duplicate pose, non-4bit colour, mismatched identity, empty source and unreviewed collision.
- Converts original pixels to one exact xBGR444 16-pen palette and 16x16 indexed native sheet, \`tiles.json\`, \`poses.json\`, \`palette.json\` and independently copied SELECT/HUD images. One-pixel source-to-output equivalence is tested.
- Tile IDs use the **actual CP380 engine** \`ENG_CLONE_TILE_BASE\` formula (12..43 -> \`0x10000+(id-12)*0x6000\`; 44..63 -> \`0xEC000+(id-44)*0x6000\`). 1:1 sprite pixels are preserved, not arbitrarily scaled. André has a required GIANT body class and separately measured natural body rectangle.
- Refuses lossy downconversion when >15 original nontransparent colours are used **across all poses**. The original hardware can switch colour banks across tiles, but the older native wrestler bank cannot do that per tile. This is a technical gap to solve before some genuine source poses can load.
- \`wf89_batch_native_pack.py\` transactionally gates all eight actor packages. Any missing/pending original actor stops the batch, leaving no misleading partial "complete" release. It does not infer sprite ownership or use stock face/body fallbacks.

## Native format verification (not game integration)
- Local strict Python tests passed for each exporter, eight independent synthetic actors and all failure gates.
- Pixel-level roundtrip reproduced original fixture pixels using produced native sheet, tile map, palette and anchors.
- CP380's actual unmodified \`wfengine --pack-reviewed-clone 44 ...\` generated a 44.pak from a **synthetic** two-pose André-shaped fixture, proving the engine accepts the produced graphic format. The synthetic test had a temporary \`clone_of:0\` solely to exercise the legacy packer; it is NOT acceptable production identity or gameplay artwork.
- Clang 17 ASan/UBSan CP423 original sprite compositor passed and emitted LLVM IR.
- No actual original Superstars portrait, individually certified 1989 animation sequence or authentic eight-person native match created. Source artwork capture/composition and manual attribution are still required. Do not equate native ART pak success with independent native move/AI/collision integration.
- The legacy CP380 engine still has shared stock pose/move fallbacks. Production independent identities require our newer universal Wrestler Factory wiring. Native HUD routing is not yet linked to these staged images.

## Acceptance for next artwork checkpoint
1. Obtain original source frame/word-packet snapshots and original palette (no extra MAME dependency inside the SWF native engine).
2. Tag each source frame to the correct actor, including giant André; review portrait crops and body anchors against Hogan.
3. Solve multi-bank source palettes with a verified native-compatible per-sprite colour path where needed (never flatten >15 colours).
4. Run the eight-actor batch compiler with real approved sources, attach animation coverage/timing, wire native SELECT/HUD, and perform actual in-ring visual inspection.
5. Advance universal collision and independent combat/AI per actor; do not substitute unrelated character artwork.

No protected Golden Master, CP380, Royal Rumble or source copyrighted ROM files were altered or committed. Planning baseline remains 70% until genuine wrestler playable integration.
