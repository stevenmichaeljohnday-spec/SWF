# CP519 — standing sprite local pixel repair (open)
17 December 2026. Parent CP519 contact alignment 74dc04eb4626221fbe6ebb6e34328b8b9b5641c3. User reported missing pixels under Bulldog's fist in both native captures; repair before moves. No changes to source engine, geometry settings, protected masters or game modes.

## Diagnosis and repair
Original approved V4 PNG 52x94 RGBA, SHA256 7c79c368cb2ff22d7703169baa61deb94ebbe9149bdb963dc6bf39f9fad68a83, unchanged. Defect present in source alpha: interrupted red/white outer tights edge below rear fist plus isolated two-pixel fragment. Local manual coordinate edits using Pillow (Aseprite executable not on PATH), not generated art. Restored 17 transparent pixels using existing palette samples and removed two detached opaque pixels; natural arm/torso gap preserved. Total 19 changed pixels within x37–46/y47–52; original 2503 opaque pixels, repaired 2518; four-connected opaque components 2 -> 1. No new visible colours or rescaling. Repaired candidate SHA256 39cfecc814fa4837eaf80cf1f24cf153f9d82c9e0e05d8c025934647f2e71d85. Separate derived working asset pending user visual acceptance, not an overwrite of locked master.

## Native verification
Reused existing CP519 contact/native scratch and tested gap_probe and measure_contact binaries (ASan/UBSan, leak detection disabled, WF_NOINTRO=1). Ran gap_probe REPAIRED_PNG OUTPUT 63 36 in both directions; each exit 0, 1200 updates, 999 strike-state frames, 18 HP inflicted on idle stock Hogan, 444 real standing renders per direction, 756 missing nonstanding pose requests not rendered. measure_contact exit 0: zero overlap and zero baseline discrepancy at measured corrected initial standing positions in both orientations. Compared actual 320x240 captures against prior corresponding contact captures: precisely 19 changed RGB pixels in each, no other frame differences. No new compilation or full stock rerun needed for this art-only change; no full match or new motion authored. Existing incomplete HUD and contact during moves remain outstanding.

## Private durable assets (Drive readback SHA256 verified)
- Repaired PNG https://drive.google.com/file/d/1e6eJsIdRee2cZKA0EUEAJ9A56pA13zmy/view
- Forward actual native capture https://drive.google.com/file/d/1odppjI2-dt2jQ3NZTZg-tOKeBTb39Mj5/view SHA256 da800ed3c16dd7d73a703f6230fa06e1afd11796eae2f5fc526303fc6d2b6405
- Reverse actual native capture https://drive.google.com/file/d/1ukeS_VGdwtA7aLQrGfSFdhe0nu7R5n1k/view SHA256 7a3f516c9f9214def02a49d648df8515cf7167523e81a0c7686cbfd25873fd3f
- Logs https://drive.google.com/file/d/1dqpQgfkxjSYqidmH6a0wNSYELHlGQSwd/view SHA256 1a487fcc5353125abec62ebe361aa60585bb94d2dfba9b19a2a061de6b855d43
- Exact private pixel diff https://drive.google.com/file/d/13gnB4kGnl-5hyRlPhSyoRCfaFVv8K1UC/view SHA256 fe2db56262c6f58742509d556f9667b4d0ceb160a294c7cd4d2d6e17d57ee1a8

## Next
Use corrected candidate as animation basis once visually accepted; original master retained for provenance. Static integrity review applies to both facings, silhouette continuity, unintended transparent gaps, detached clusters and native pixel loss, without flattening legitimate negative space. Then resume actual Bulldog pose IDs 0001,0092,0093,0094 from native timing references, no stock substitution. CP519 remains open; 75% planning estimate unchanged.