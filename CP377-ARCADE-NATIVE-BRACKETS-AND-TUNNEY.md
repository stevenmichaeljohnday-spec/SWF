# CP377 — Real native Arcade bracket art + Jack Tunney rematches

**12 December 2026. Scope: Arcade presentation only.** Based on CP376. This GitHub repository stores the engineering acceptance log and source mirrors; the **complete compiled native patch**, approved PNGs and regression fixtures ship in the separate CP377 incremental ZIP.

## Engine changes

- Replaced the provisional black-and-gold bracket renderer with **read-only dynamic name/result/bracket graphics** styled from the existing approved 1990 IC and WrestleMania IV original source stills.
- Non-generative crop/resize/darken from approved media. Source provenance backed by SHA256; the reference's baked-in winner names and outcomes are NEVER copied into live match data.
- Approved WrestleMania IV title, blue background and connectors; approved IC original title, crowd backdrop, gold connectors. The match names are short labels only; no portraits.
- Preserved the already-approved Jack Tunney cutscene with the original Golden Master font rendered in white, and genuine automatic no-winner restart. 180 native frames, same real competitors, new ticket, no result injection.
- Original cinematic video, sound, panorama, original championship artwork and Golden Master execution left unchanged.

## Verified

| Gate | Result |
|---|---|
| Clang native engine build | PASS |
| CP372 bracket + CP377 Tunney ASan/UBSan | PASS |
| CP368 lifecycle, CP373 champion, CP374 finale unit tests | PASS |
| CP376 cinema/panorama native visual tests | PASS |
| Native real-CPU IC draw -> Tunney -> unchanged rematch | PASS: 46,000 frames; 3 real draws, 3 rulings, 2 actual commits |
| Real native Tunney screenshot versus approved 320×240 asset | RGB exact |
| Golden Master 1,200-frame parity | `74c7ed06cbd31352` unchanged |

## Open blockers: **not 100% overall Arcade**

1. The real CPU tournament completion gate in `CP374 test_native_finale.py` **FAILED** within 100,000 frames because Snuka vs Mr. Perfect repeatedly timed out. The approved Tunney rule prevents fake winners, but natural CPU competition can loop on draws. This must be solved without inventing a win.
2. Production-style dynamic bracket renderer has not received visual acceptance in the new native form, though source art came from the approved material.
3. Full true-winner tournament finale acceptance must pass again under the new no-winner rule. Physical pad and actual speaker checks are not acceptance blockers by user agreement.

**The previous CP376 native cinematic gate remains passed. CP377 is a real engineering advance, not a 100% claim.**
