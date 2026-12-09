# CP348 — Savage identity & two Rumble engineering environments

## Native local baseline
- Complete private engine and assets remain in the local CP348 checkpoint. Public GitHub contains reusable C event rules/tests and documentation, not proprietary game artwork.
- **Savage (wrestler 12):** `data/native_profiles/12.txt` is a mandatory loaded nine-table combat-profile column. Missing file fails closed. In the machoking profile, sampled independent values differed from Perfect in 4/5 checks; 9/63 move-map entries differed; native Savage and Perfect sprite packages rendered in the same match. This **does not yet remove** legacy `clone_of:7` animation/ROM-template fallback or complete Savage's remaining missing animation records.
- Existing CP347 direct mapping inventory still reports 2,802 / 2,912 records, 110 direct gaps. No artwork generated or silently approved.

## Explicit non-production Rumble fixtures
A. **13-entrant regular test:** native SWF event with two starters and 11 queued unique IDs, organic CPU combat. Pacing now uses 57 engine frames/second × 120s = 6,840 frames per scheduled entrant, independent of eliminations. Native log confirms third entrant at **frame 6839** (frame index starts at zero). Organic outside landing observed before the third entry; **no complete winner verified**.

B. **30-entrant duplicate-asset stress:** 2 starters + 28 scheduled entries. Only the separately named test fixture allows repeated sprite IDs; production `swf_rr_event_begin` still rejects duplicates. Headless-only `SWF_RR_TEST_30=1` gate enables duplicate artwork. The native controlled stress used `SWF_RR_TEST_FAST=1 SWF_RR_TEST_RECYCLE=1` to accelerate entrance intervals and explicitly recycle CPU slots when occupied. Native trace records entrant **30/30 at frame 2594**. These fixture removals are NOT organic eliminations; stress is proof of scheduling/slot recycling only. The real 120-second timing path is separately verified.

- Test-only duplicate IDs may coexist in multiple live object slots. They remain distinct physical objects but reuse visual wrestler assets and are not distinct production characters.
- No changes to protected Golden Master, approved camera, arena/apron/ticker, or legacy credit/clock rules.
- **Still open:** true 13-person full natural lifecycle to winner; genuine 30-person live event; no duplicate in production; Savage fully independent architecture; native visual fidelity of all new behavior.

## Independent C tests
Run `cc -Isrc tests/test_swf_rr_event.c src/swf_rr_event.c -o /tmp/rr && /tmp/rr`.
The 28-entry fixture verifies every entrance at exactly 6,840 event ticks; capacity hold and uniqueness validation remain intact.
