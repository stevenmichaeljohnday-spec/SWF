# CP365 — Native Arcade tournament model
**Date:** 10 December 2026  
**Base:** CP364 native mainline / CP354 source heritage / protected Golden Master.

## Implemented in the checkpoint archive
- `src/swf_tournament.c`, `src/swf_tournament.h`: shared deterministic tournament progression model compiled into the existing native engine; no separate runtime.
- IC 1990: 8 entrants, three rounds, seven matches (Santana/Akeem, Beefcake/Bravo, Snuka/Perfect, Piper/Martel).
- WrestleMania IV: 14 entrants, four rounds, Hogan and Andre first-round byes; Jake/Rude, Muraco/Bravo, Steamboat/Valentine, Savage/Reed, Bigelow/Gang, Duggan/DiBiase.
- Results come from actual match callback when hooked up, never pre-scripted. Single DQ advances the opponent, double DQ and draw eliminate both, vacant subtrees propagate properly. Final no-winner is flagged for pending approval.
- Export/replay of match outcomes implemented as a deterministic base for persistence. Durable save-game integration is pending.
- ASan/UBSan unit tests for all 8 IC and 14 WM IV possible tournament champions, byes, topology, draws, DQs, vacant final and corrupted histories.

## Verified
- Clang native build: PASS (79 inherited warnings).
- Original 1,200-frame digest: `74c7ed06cbd31352` unchanged.
- `arc365test`: PASS, ASan and UBSan.
- Inherited CP360/361/362/363 targeted tests: PASS.
- CP362 native acceptance: 6/6 PASS.
- Clang analyzer on new model: no reported findings.
- Replayed WarGames screenshots inspected: boundary clipping remains unresolved. Known ten-wrestler no-progress stress defect remains unresolved.
- CLAM unavailable in runtime.

## Delivery and scope
- CP365 engine ZIP: 2,817 entries, 192,403,004 bytes, SHA-256 `da2ba171c76ca1be4dc9f0b4e8dee895cb40ca81296a13673f776e34def57846`.
- Approved large creative assets remain unmodified in the separately delivered `SWF_CP364_Approved_Tournament_Design_Assets.zip`; omitted only from the native ZIP to avoid duplicated video payload.
- **Not yet integrated:** Tournament selection UI, actual game-result callbacks, playable tournament loops, bracket rendering, cinematic playback, audio and completed match-return handling.
- Next: CP366 native Arcade scene lifecycle integration; WarGames spatial/camera reliability remains parallel priority.
