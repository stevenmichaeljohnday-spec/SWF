# CP402 WIP — Savage playback staging

Introduces a C11 actor-bound animation-state adapter on top of the original 2012 SST source frame catalogue. Current implementation supports explicit track selection, external single-frame advancement events, looping/holding, configurable performer ID, gimmick config ID and generation-safe invalidation. The preview draw command carries the **original donor filename and exact 41/100-scale dimensions**; no donor pixels are added to GitHub.

**Verified locally:** strict Clang 17 C11 optimized and AddressSanitizer/UBSan PASS; LLVM IR emitted; 100,003-frame stress; all 54 mapped original donor frames decoded with native C and manually inspected in two 27-pose sheets at exactly 41%. These are standalone source-art previews, not native gameplay images.

**Remaining blockers:** 554/608 donor frames not explicitly mapped; original animation duration values have not been authenticated; game-specific sprite origins, anchors, collision, paired victim reactions, sprite rendering, HUD and gimmick transitions are NOT verified. The adapter uses preview-only centre/foot projection, never asserts measured gameplay coordinates. No game renderer or match identity ticket is attached yet. Do not trigger advance once per engine tick without verified durations. Production release requires actual native in-ring visual and mechanical validation.

**Protected:** Golden Master, CP380 Arcade Master and Royal Rumble. No changes to their code or assets. Draft PR only; no merge.
