# CP372 — Arcade dynamic tournament bracket

**10 December 2026**. Parent: CP371. Single workstream: Arcade result-based in-between-match bracket presentation. Protected Golden Master unchanged.

Cumulative native archive: `SWF_CP372_Arcade_Dynamic_Bracket.zip`, delivered as a ChatGPT artifact; GitHub tracks the record, **not** the complete native source/assets.

## Implemented

- Added `src/swf_arcade_bracket.c/.h`, a read-only native 320x240 bracket renderer using the existing tournament state. It replaces the previous developmental VS next-match card in `src/swf_arcade_preview.c`. Actual match engine, result handling, historical entrant identity, and controller routing remain unchanged.

- Bracket layout handles IC 1990 eight entrants/three rounds and WrestleMania IV fourteen entrants/four rounds with Hogan/Andre byes. Future slots stay blank until real outcomes arrive. Real W/L/D/DQ and automatic B (bye) indicators; eliminated competitors dimmed; selected entrant highlighted; focus on the next ready match.

- The first render had overlapping native glyphs in WM IV's dense opening round. This failed visual review, so compact eight-pixel glyph drawing derived from the existing bitmap font was added and visually inspected. Functional black/gold artwork is **not final approved bracket composition**.

- The approved IC graphic includes illustrative predetermined outcomes, and the WM IV bracket style reference has erroneous topology: neither is used as a baked gameplay image. No historical winner is forced.

## Genuine evidence

- Native WM IV scene captured at frame 31 shows correct first-round bye structure and Jake Roberts/Rick Rude highlighted.

- Native IC scene at frame 2,942 after **actual native** Santana/Akeem draw at frame 2,850 and one-time result commit frame 2,940: both display D, next match Beefcake/Bravo focused, unresolved later round left blank. Actual rendered native frames visually inspected.

- Clang full native build (`-O2`) passed; dedicated `arc372test` compiled with LLVM AddressSanitizer/UndefinedBehaviourSanitizer passed buffer guards, bracket immutability, draw/DQ/bye/propagation/champion checks.

- CP370 all eight selection/controller tests PASS; CP371 three organic simulated-P1 full-tournament tests PASS. CP365/366/368, CP367 menu/PNG and targeted CP362/363 WarGames regressions PASS.

- Original Golden Master 1,200-frame digest unchanged: `74c7ed06cbd31352`.

- Cumulative ZIP verified CRCs: **2,964 entries**, **2,952 inherited**, **3 intentionally changed**, **12 new**, **2,949 unchanged inherited files**. SHA-256: `84e5e7b607dbd037b71d932e68ee9ee9a7dbff585b958fa04a3b09c839d572d8`.

## Remaining

- Approved intro/bracket video playback, seamless fade and event music, final dynamically composited approved bracket art, complete-bracket reveal and winner-specific approved championship graphics/music.

- Physical controller playthrough and persistence. Historical sprite production is a **Sprite Factory dependency**, not an Arcade blocker; recycled stock bodies are correct for present engine development.

- Separate WarGames clipping/stall and global-menu audio remain untouched. Final vacant-champion policy remains unapproved. CLAM unavailable locally.

Engineering details and reproducible tests are in `CP366_Engine/development/CP372_Arcade_Bracket/ACCEPTANCE.md` inside the cumulative ZIP.