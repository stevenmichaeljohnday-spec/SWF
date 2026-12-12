# CP376 — Native Arcade presentation integration (12 December 2026)

**Development priority: Arcade presentation ONLY.** This branch tracks the CP376 complete Clang-built engine ZIP and acceptance evidence. The GitHub repository currently carries engineering documentation and selective source mirrors, not the full engine and approved video binary assets. The downloadable checkpoint contains the actual engine, audio/video files and tests.

## New native functionality
- Approved 1990 Intercontinental Tournament opening V3 decoded into native 320×240 pixels; source soundtrack routed to real SDL mixer.
- Approved IC bracket movie follows opening via an eight-native-frame crossfade before displaying the live dynamic tournament bracket.
- Approved WrestleMania IV opening V2, soundtrack and eight-frame transition; first real bout enters original approved Trump Plaza panorama and native zoom, then genuine playable match.
- Fixed-identity, CRC-checked versioned `SWFVIDEO` framepacks, generated reproducibly from CP364 approved source videos, with SHA256 manifest.
- WMIV championship WAV plays only after actual champion, not vacancy, and original champion-specific PNG is available.
- Simulated human-pad driver now periodically presses legal attack input without injecting hits/outcomes; full human port regression verified.

## Clang / LLVM acceptance
- Rebuilt native binary with Clang; ASan+UBSan tests of cinema, panorama, original bracket, champion artwork and 180-frame finale passed.
- Native screen RGB pixels exactly equal corresponding approved framepacks for IC opening, IC bracket and WMIV intro.
- Fade RGB frames matched expected original source pixel arithmetic; WMIV source panorama hash and 36 native zoom pixels matched original approved design.
- Genuine menu-to-match routes passed for both tournaments. Full natural unforced tournament finals passed: IC entrant 7; WMIV entrant 1, with exactly 180 displayed bracket frames before approved artwork.
- Actual SDL audio recording cross-correlated with approved clips: IC ~0.996618, WMIV ~0.962494.
- Three genuine full simulated human pad tournament runs passed, including one no-champion WMIV result.
- Unmodified 1200-frame Golden Master parity digest `74c7ed06cbd31352`.

## Outstanding before **100% overall Arcade presentation**
- Interactive bracket art is functionally correct but provisional; approved IC static render contains predefined entrants and must **not** be swapped in because it would fabricate match results. Create a native live-results renderer with approved visual styling.
- Remaining match-to-match titles, championship ending polish and real presentation continuity.
- No-champion closing-card design awaits creative acceptance.
- Missing independent audio for IC bracket; no audio substituted without authorization.
- Physical controller and actual sound-device playback still untested.

**Result: 100% of the narrowly scoped native cinematic integration test gate; NOT 100% of Arcade presentation.** Source-engine patch remains separate from GitHub documentation, see CP376 ZIP.
