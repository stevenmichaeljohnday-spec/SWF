# CP366 — Recycled stock wrestler adapter and native Arcade tournament preview
**Date:** 2026-12-10  
**Parent:** CP365 native engine (protected Golden Master and CP354 engineering heritage retained).

## Actual native code changes
- `src/swf_arcade_run.h` and `src/swf_arcade_run.c`: shared Arcade session adapter wrapping the existing `swf_tournament` model. Historical entrant identities remain distinct from recycled stock wrestler bodies (temporary donor slots 0–9).
- Per-bout donor collision resolution allows two entrants with the same temporary stock body assignment to appear using distinct stock wrestler IDs without changing identity.
- Each pending match is issued a ticket; reporting duplicate, invalid, stale or mismatched bout results is rejected. Results **must originate from the future native match-result callback**; no artificial wins or HP guesses.
- Reconstruct tournament progress and donors from validated replay export, not raw runtime pointers or stock slot identities. No durable save-game UI yet.
- `src/swf_arcade_preview.c/.h`: new opt-in **native rendered** Arcade tournament selector and next-match preview. Reuses the existing engine scene dispatcher and pixel compositor, not a new engine.
- `scene.h`, `scene.c`, `swf_hub.c`, `render.c`, `main.c`: additive registration/rendering/routing. Default original 1991 WrestleFest Game Select remains unchanged. `SWF_ARCADE_PREVIEW=1` at the hub or `WF_FRONT=tournament` enable the explicit development preview.
- `development/CP366_Arcade_Identity/tests/test_arcade_run.c`: sanitised identity, donor recycling, stale ticket, DQ/draw history, save/restore tests.

## Tested
- LLVM/Clang native compilation: PASS.
- ASan/UBSan `arc365test` and `arc366test`: PASS.
- CP360/361/362/363 targeted tests: PASS.
- Original 1,200-frame selftest digest `74c7ed06cbd31352`: unchanged.
- Inherited WarGames native replay gate: 6/6 PASS.
- LLVM `clang --analyze` on the three tournament/preview source modules: no findings.
- **Actual native 320x240 screenshot evidence visually inspected:** IC Title shows Tito Santana versus Akeem; WM IV shows Jake Roberts versus Rick Rude, after Hogan/Andre byes. Fixed a bracket glyph rendering defect identified during visual verification.
- CLAM unavailable in this environment.

## Scope limits and honest acceptance
**NOT YET DONE:** actual Arcade tournament match launch, player/gimmick select handoff, native result callback, full match loop, UI bracket progress/ceremonies, approved cinematic/audio integration, durable save system or fully playable tournament verification.
**KNOWN BLOCKERS:** WarGames ten-wrestler no-progress stall and arena-edge visual clipping remain open.

## Delivery
`SWF_CP366_Native_Engine.zip`: 189,885,809 bytes, 2,829 entries, ZIP CRC validated, SHA-256 `63d85a94672fef7bf0aa5773c9f7f1e825b6240538661ad5a27c4833e3ea61af`.

Approved heavyweight design/videos remain in `SWF_CP364_Approved_Tournament_Design_Assets.zip`, which must be retained alongside the cumulative native checkpoint. Only those three duplicated design ZIPs were omitted from the native-engine download.

## Next
CP367: integrate actual match launch and real match-result callbacks with recycled donors and stable historical identities, then native-render entire bout→bracket→next-bout navigation; resolve WarGames stall separately without shortcuts.
