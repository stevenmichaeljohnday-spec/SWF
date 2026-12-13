# CP407 — Native sprite-emission integration (WIP)

This checkpoint connects the recovered CP406 pose table to a genuine native sprite-emission observation boundary. It does NOT certify the artwork as Randy Savage or claim playable match integration.

## Evidence

- CP380 recovered 189 engine pose IDs; 104 different donor sprite-offset IDs map to 102 distinct files in the private 2012 donor. A complete private source-manifest CSV contains individual SHA256 hashes; all 104 original SST files were opened, header-validated, byte-length-checked and hash-verified in the local checkpoint archive. No donor pixels are on public GitHub.
- The C11 dispatcher preserves the two fractional CP406 source anchors to the micropixel, exact nearest 41/100 draw dimensions, original filename, engine pose, actual sprite list 4/2/1/0, and independent CP390 actor ticket. Hidden, missing, stale config and paired grapples fail closed. No world-space camera alignment or hitbox is inferred.
- The opt-in patch places read-only observer calls at actual native sprite emission in list 4, 2, 1 (ring-out), and 0. No post-render fake-overlay substitute is used. Production has NO independent Savage actor-match session attached, so native observations correctly show NOT Savage-bound.
- Isolated Golden Master native engine built with Clang, opt-in observer. Actual engine selftest of 1,200 frames matched baseline digest 74c7ed06cbd31352; actual 320x240 stage screenshot had zero differing pixels versus unmodified stock screen at frame 180. This is protection/safety validation, NOT visual proof of Savage.
- Local tests: strict Clang -O2, Clang ASan/UBSan, LLVM IR PASS; audit of private donor hashes PASS. Native full build used Clang -O0 for practical compilation and passed original 1,200-frame selftest. Patch dry-run against unmodified native/src/sprite.c PASS.

## CI

Compile tests under the workflow CP407 historical Savage native sprite dispatch, using original CP390 and CP406 sources. No private commercial assets needed for metadata tests. For reproducible full native verification use an isolated copy of the privately supplied Golden Master native source, copied CP407 source into native/src (adapt flat include paths), then apply the reversible native_sprite_observer.patch with patch -p1 and compile with -DSWF_CP407_NATIVE_OBSERVER.

## Remaining blockers

Original donor sprite appearance disputed, still awaiting actual identity signoff. Actual native independent identity attachment, native tile/sprite asset ingestion, pose timing, world projection, rope occlusion, paired victim reactions, HUD/gimmick visual transitions and gameplay approval are outstanding. No modification of original Golden Master, accepted CP380 Arcade, Royal Rumble, or main branch. PR #37 remains draft and unmerged.
