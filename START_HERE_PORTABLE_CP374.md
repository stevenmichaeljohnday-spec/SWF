# SUPER WRESTLEFEST — PORTABLE DEVELOPMENT HANDOVER (CP374)

**Canonical new-chat entry point · 10 December 2026**

> **Critical distinction:** This GitHub repository currently contains the **development records**, NOT the complete game engine, native code, ROM/data and art. The cumulative engine is in the independently supplied **SWF_CP374_Arcade_Complete_Bracket_Reveal.zip**. Do not tell the user that this GitHub link alone retrieves all development files. A new chat must also receive the CP374 ZIP (or another persistent host containing the same verified bytes). This document is a navigation and continuity aid, not a replacement for the source archive.

## 1. Re-establish the actual baseline

- Latest verified cumulative native checkpoint: **CP374**.
- Filename: `SWF_CP374_Arcade_Complete_Bracket_Reveal.zip`.
- File size: **258,436,359 bytes**.
- ZIP entry count: **3,013**; includes the complete cumulative CP366_Engine tree, `START_HERE_CP366.md` through `START_HERE_CP374.md` and corresponding engineering tests/evidence.
- SHA-256: `483f73589cd24de7ff5f10445427829ec9ff1e13ed187597e0919ba71ce0d8c8`.
- CP373 inherited 3,001 files; CP374 altered only 3 inherited files and added 12; rest preserved.
- Parent design companion (not automatically included in CP374 as a standalone source ZIP): `SWF_CP364_Approved_Tournament_Design_Assets.zip` — **135,226,232 bytes**; SHA-256 `3f75b9f23b84b6a83b6d1dc70d149dd94a6923b9c73a89ad3a250331d1615418`. The 22 approved championship victory PNGs are integrated into CP374, but retain the companion for source fidelity and other media.
- Protected original fidelity checkpoint: `SWF Golden Master.zip` — **68,513,429 bytes**; SHA-256 `c7d97fe2d3478663f8b060c6b555d36a71f49f92e210f3fc5a12776f299064cc`. CP374 is **not** permission to overwrite Golden Master.

## 2. What the next chat must do

1. Open **this page** and [the CP374 engineering record](./CP374-ARCADE-FINAL-BRACKET-REVEAL.md).
2. Obtain the actual **CP374 ZIP file** from the user/chat attachment or a verified permanent host. **Do not assume a GitHub documentation link contains code.** Inspect ZIP manifest and SHA before any edits.
3. Unzip in a safe working directory; use `CP366_Engine/` as the current native mainline. Preserve `START_HERE_CP374.md` and older checkpoint metadata.
4. Run `cd CP366_Engine && make CC=clang wfengine`; acceptance targets `make CC=clang arc374test arc374native`, and `make CC=clang arc373test arc372test arcade368test arc370test arc365test arc366test ex367test ui367test wg362test wg363test arc371native`.
5. Run `./wfengine --selftest --frames 1200`; historical Golden Master digest must remain **`74c7ed06cbd31352`**.
6. Continue engineering and deliver a **new cumulative ZIP** as the next CP, with native visual acceptance, LLVM sanitizer/regression evidence and precise defect reporting. GitHub should receive engineering records, but GitHub documentation alone is **not a substitute for source transfer**.

## 3. CP374 implemented and demonstrated

- The original arcade game fidelity reference and original-credit/Royal-Rumble semantics are preserved.
- C/SDL2 native engine supports expandable independent identities; the original wrestler slot ceiling is not an architectural constraint for expansion.
- Arcade IC 1990 tournament: eight entrants, correct three-round progression with true wins/losses/draws/DQs and vacancy behaviour.
- Arcade WrestleMania IV: fourteen entrants, Hogan and André first-round byes, four-round actual result-driven tournament.
- Arcade match lifecycle, historically correct player selection, persistent player identity through bracket and side/port routing. CP371 simulated pad drives genuine inputs; this is not a physical-controller signoff.
- CP372 live 320×240 result-driven bracket showing actual results, byes, DQs, eliminated entrants and next encounter; functional black/gold presentation is not finished approved design.
- CP373 all **22 exact approved** winner-specific championship victory images integrated (8 IC, 14 WM IV), automatically selected by actual winning entrant ID. This is genuinely implemented, not hypothetical; original artwork hashes verified.
- CP374 after true final match and 90-frame native wrestler victory hold, show entire completed bracket for **180 frames**, then automatically show the correct approved individual victory PNG. Two genuine native CPU completed tournaments were visually checked: IC winner **Akeem**, WM IV winner **Hulk Hogan**. Winners were not injected or scripted.
- Clang build, LLVM ASan/UBSan targeted checks, inherited Arcade/controller tests and Golden Master digest were reported passed at CP374. Distinguish measured acceptance from estimates in any future status update.

## 4. User's non-negotiable project policies

- **Work on Arcade only until Arcade is accepted**, unless user explicitly directs otherwise; do not diffuse effort into Story Mode/Universe.
- Golden Master is protected fidelity reference. Do not change original game semantics to bypass failures or validate with substituted evidence.
- **Sprite Factory later**: user explicitly rejects manually producing realistic wrestler assets during Arcade. Recycled stock wrestler bodies are accepted *only as test proxies*; historical entrant IDs/results must be distinct. Do not claim sprite/roster production.
- Separate Arena Factory, Sprite Factory, industrialisation and Universe/story content are downstream phases. Earlier project decisions remain approved but are not current engineering tasks.
- Mode/match selection comes before federation/player/gimmick selection.
- All gameplay verification **must include actual native visual inspection** of sprites, HUD, transitions, contact and continuity; logs and sanitizer passes alone are insufficient.
- Do not invent historical scenarios, unlocks or new final art. Ask for creative steer when a decision is genuinely unapproved, while continuing safe engineering.
- Be direct; no meaningless status updates or fake percentages; reveal flaws. Default deliverable is a consolidated cumulative checkpoint ZIP, not many disconnected patches. Keep GitHub issue #31 open while Arcade presentation remains incomplete.

## 5. Current explicit outstanding work

- Approved tournament event cinematic/video sequences, menu/event audio continuity, music, fades, native transitions, final approved dynamic bracket composition.
- Final human-controller playthrough, save/persistence, final title vacancy/no-champion policy and broader native acceptance.
- Separate known WarGames sprite clipping and long-run stall were inherited and not silently accepted; do not divert Arcade work to those without cause.
- Native title-card artwork is already integrated; do not falsely reopen CP373 as unfinished.
- CLAM was unavailable locally; use Clang/LLVM where possible without falsely claiming CLAM checks.

## 6. GitHub project links / history

- Repository: https://github.com/stevenmichaeljohnday-spec/SWF
- CP374: https://github.com/stevenmichaeljohnday-spec/SWF/blob/main/CP374-ARCADE-FINAL-BRACKET-REVEAL.md
- CP373: https://github.com/stevenmichaeljohnday-spec/SWF/blob/main/CP373-ARCADE-APPROVED-CHAMPION-ART.md
- CP372: https://github.com/stevenmichaeljohnday-spec/SWF/blob/main/CP372-ARCADE-DYNAMIC-BRACKET.md
- CP371: https://github.com/stevenmichaeljohnday-spec/SWF/blob/main/CP371-ARCADE-HUMAN-PORT-END-TO-END.md
- CP370: https://github.com/stevenmichaeljohnday-spec/SWF/blob/main/CP370-ARCADE-HISTORICAL-PLAYER-SELECTION.md
- CP365–369 and CP363–364 records are linked in the repository root.
- Tournament engineering issue: https://github.com/stevenmichaeljohnday-spec/SWF/issues/31

## 7. Paste into the next ChatGPT conversation

> Continue Super WrestleFest from the **latest cumulative CP374 native checkpoint**. First read https://github.com/stevenmichaeljohnday-spec/SWF/blob/main/START_HERE_PORTABLE_CP374.md and inspect my attached `SWF_CP374_Arcade_Complete_Bracket_Reveal.zip`. Verify SHA-256 `483f73589cd24de7ff5f10445427829ec9ff1e13ed187597e0919ba71ce0d8c8` and inspect the source. Work on **Arcade only** and protect the Golden Master. Recycled bodies are acceptable until Sprite Factory; approved 22 champion images and real completed-bracket reveal are already implemented. Build with Clang, run LLVM regressions plus **real native visual verification**, and deliver the next cumulative archive. Update the GitHub engineering record. Do not pretend the GitHub documentation repository alone contains the full native source.

**Portability status:** GitHub **handover page available**, full native **GitHub-hosted archive not yet available**. Source transfer requires CP374 ZIP unless an actual verified hosted copy is uploaded later.
