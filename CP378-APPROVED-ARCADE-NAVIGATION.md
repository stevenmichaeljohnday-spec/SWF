# CP378 — Approved Arcade navigation, native implementation

## Delivered
- User-approved original-style Game Select and corrected Tournament Select integrated byte-for-byte as PNG assets into the CP377-derived engine.
- Home Arcade > Royal Rumble or Main Event > Tag Team Championship or Intercontinental Championship. Original protected ROM Game Select remains separately available.
- New native scene IDs for SWF Arcade Game Select and Tournament Select; renderer supports the two approved images with two-pixel focus border.
- Tag and Royal Rumble enter stock character-select directly, no duplicate Game Select. IC enters existing native championship bracket; WMIV cannot be selected through normal Arcade routing.
- Native IC selection passed into an authentic match launch. No invented match results.

## Tests performed
- Clang 17 complete engine rebuild: PASS.
- Four true native scripted route tests + back navigation: PASS.
- Real framebuffer RGB exact to approved PNG sampled at source every-third-pixel, except dynamic focus border: PASS.
- Clang ASan/UBSan CP377 bracket and Tunney tests: PASS.
- CP373 champion art, CP374 finale, CP376 video/cinema/panorama, CP368 result gate: PASS.
- Protected 1,200-frame original selftest digest unchanged: `74c7ed06cbd31352`.

## Important limitations
The ZIP checkpoint, not this GitHub tracker, is the authoritative native C/SDL2 source and approved binary-art delivery. Earlier CP377 PR #34 is not merged. No claim that all Arcade visual/audio/presentation acceptance is complete: natural tournament conclusion and menu audio continuity remain unverified, and WMIV belongs to Universe not Arcade. Repeated organic CPU draws are permitted by the approved rematch policy; do not force wins.

## Handover
Full: six CP378 Arcade Refresh ZIP archives. Incremental: `SWF_CP378_Arcade_Incremental_Update.zip` over CP377 six-part baseline. Read `development/CP378_Arcade_Navigation/ACCEPTANCE.md` and run `python3 development/CP378_Arcade_Navigation/tests/test_routes.py`.
