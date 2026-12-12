# CP380 — Final Arcade acceptance audit (incomplete, truthful)

## Delivered native-engine fixes
1. New Super WrestleFest Arcade Royal Rumble menu now requests the finite 2-starter Rumble in production, without developer-only SWF_RR_NATIVE flag. Original ROM Game Select remains independently accessible.
2. In finite Royal Rumble, an organically eliminated human player cannot prematurely trigger the tag-campaign termination path. Surviving CPU field continues and scheduled entrances remain active.
3. Test-only eng_sound stub resolves CP379 audio-symbol link errors in isolated CP368/CP377 ASan/UBSan suites; real game audio continues via production soundboard.

## Verified on the full CP378 + CP379 source and binary
- Native Clang 17 rebuild PASS.
- Six original approved menu routes and strict framebuffer RGB pixels PASS.
- LLVM sanitizer isolated presentation tests CP368, CP372, CP373, CP374, CP376, CP377 PASS.
- Real 46,000-frame CPU / Tunney test: 3 organic draws, 3 exact approved rulings and 2 actual results committed; PASS.
- Approved-video native IC/WMIV cinematic decoder, 8-frame fade, real bracket/panorama PASS (WMIV stays Universe-only in main Arcade navigation).
- Finite new Royal Rumble reached 13 independent eligible wrestlers (2 starters + 11 scheduled), no repeated characters; real P1 eliminated organically and event subsequently continued, verified at 30,000 frames.
- Native Tag menu to actual live match passed; **no tag gauntlet final or title win was witnessed**.
- Simulated CPU eligibility for a Rumble win passed isolated fixture **not an organically completed Rumble**.
- Golden Master 1,200-frame digest unchanged: `74c7ed06cbd31352`.
- CP379 audio already signed off by project owner. Media unaffected.

## Acceptance not 100% — outstanding
1. No witnessed full IC title win + completed bracket + championship art from organic game. At 100,000 frames match 2 repeats draws; additional organic 160,000-frame seeds 1, 7, 31 also did not finish. **This is permitted by the user-approved unlimited-rematch rule; do not alter AI or rig outcomes.** Final-art unit tests pass but are not replacement for full rendering of an organic title.
2. Main Event tag routes to stock championship experience; custom SNME final/gauntlet and organic final presentation remain unverified.
3. Finite Royal Rumble path does not yet demonstrate an organic last survivor/ceremony; current playable build has 13 unique available wrestlers, not an artificial 30. More independent roster identities are required to reach 30.
4. Native Rumble visual captures still show the red `GAME OVER` message after the human exits while CPUs keep wrestling. This needs a presentation decision rather than a false visual acceptance.
5. The full monolithic engine ASan/UBSan build timed out on vendor Nuklear compilation; isolated sanitizer suites passed. Do not report complete binary sanitizer acceptance.

## Authoritative artifacts
`SWF_CP380_Final_Arcade_Incremental_Update.zip` contains 4 modified production C/headers, corrected Makefile, binary, native test scripts, evidence and exact unified patch. Apply inside the CP379 engine directory after CP378 full + CP379 incremental. The full engine/assets remain checkpoint ZIP deliverables, not stored in this GitHub engineering-record repository.

Use `development/CP380_Final_Arcade/ACCEPTANCE.md` and `CP380_Arcade_Actual_Native_Evidence.jpg` from the ZIP to reproduce/review. Golden Master protected and unchanged.