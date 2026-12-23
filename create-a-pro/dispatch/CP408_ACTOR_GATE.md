# CP408 — CAP0 native sprite actor identity gate (WIP)

The CP407 read-only observer accepted a CP390 session that could have identified a stock live engine actor as a custom wrestler, because it did not compare the native object's actual wrestler/package ID. CP408 introduces an opt-in, **additional** native observer that checks the actual engine actor index, active flag, wrestler/package ID, explicit 64-bit performer ID, 32-bit gimmick ID, current CP390 generation and donor-asset verification assertion. Stock/pseudonymous, stale, mismatched, hidden and paired poses are refused. Source art is never committed.

## Verified local builds
- Strict Clang -O2 C11 gate test PASS (50,000 accepted explicit frame events).
- Clang AddressSanitizer + UndefinedBehaviorSanitizer PASS, LLVM intermediate representation emitted.
- Reversible CP408 patch dry-run succeeds against staged CP407 native/src/sprite.c.
- Full native stage linked with Clang and CP407+CP408 opt-in code; 1,200-frame native selftest digest **74c7ed06cbd31352** unchanged; 320×240 frame-180 native screenshot exactly matches stock CP407 image (0 differing pixels).
- The test's synthetic 44 package ID is an API verification fixture, **not** a demonstrated playable engine package. The production stage does not attach an independent Savage match session, so no stock wrestler is relabelled.

## Not certified
No in-world Savage actor creation, approved source visual identity, actual private donor asset render takeover through the native tile/sprite path, complete timing, depth/occlusion contact, victim reactions, portrait/gimmick UI or live match visual acceptance. The boolean donor-asset guard is a caller assertion; it does not prove the picture depicts Savage. Protected Golden Master, accepted CP380 Arcade, and Royal Rumble unchanged. No merge.
