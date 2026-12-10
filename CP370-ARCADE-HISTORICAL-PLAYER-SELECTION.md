# CP370 — Native Arcade historical Player 1 selection

Date: 10 December 2026. Parent: CP369. Scope: Arcade only.

Native cumulative archive delivered as `SWF_CP370_Arcade_Historical_Player_Selection.zip` in the project conversation; the GitHub repository is an engineering record, **not** the full native source/asset archive.

## Native engine implementation

- A dedicated IC Title 1990 (8 entrants) / WrestleMania IV (14 entrants) historical wrestler-select scene now sits between tournament choice and first bout. Left/right cycles names; B1 confirms. Both lists reuse existing bracket data, no invented roster IDs.

- The chosen historical entrant identity remains fixed throughout the bracket. The actual native first-player port follows that entrant onto the left **or** right side of a real wrestling bout; all unrelated bouts remain CPU-controlled. A missing 1P seat leaves both opponents CPU. The match-side port mapping is scoped strictly to the active Arcade tournament match and does not mutate `eng_seated`, credits, or other gameplay modes.

- Cancelling before the first bout refreshes the unused ticket/blank bracket; once a real result exists, stray B2 cannot discard progress.

- Next-bout native view displays the selected historical wrestler separately from recycled stock donor slots. Both in-ring bodies still use temporary stock sprites/movesets.

## Verification

- Clang 17 `-O0` native executable build: PASS.

- CP370 native selection/controller acceptance: **8/8** scenarios, including Tito on left, Akeem on right, no-credit CPU fallback, absent entrant, WM IV wrap, cancellation/reselection, and **two complete organic IC bracket runs** confirming no 1P ownership transfer.

- CP365/366/368 Arcade, CP367 Exhibition/UI, CP362/363 targeted WarGames regression targets: PASS. Applicable isolated native tests were compiled with LLVM ASan/UBSan.

- CP369 native CPU tournament end-to-end gate rerun: both IC 1990 and WM IV finish with genuine engine results. Outcome/champion may differ from CP369 due to menu timing and stochastic gameplay; no historical winner is forced.

- Genuine 320x240 native selection, next-bout card and human-port-driven stock wrestling frame inspected. A visual selection-stage masking error was found during the review and repaired before acceptance.

- Golden Master 1,200-frame selftest unchanged: `74c7ed06cbd31352`.

- Cumulative ZIP integrity tested: **2,938 entries** (2,920 inherited; 8 intentionally changed inherited; 18 added). All other 2,912 inherited items preserved byte-equivalently by CRC and size. ZIP SHA-256 `f7902955b433b73b394c93739eb4420461d7cd742393682a62a85bb20e1c6096`.

## Open / acceptance limitations

- A full **physical** human-controller tournament playthrough including paid-credits join remains unverified; headless real native controller-port assignment and actual rendered match play have been tested.

- This Arcade path supports **one selected Player 1 entrant only**. Two-human competition is future work.

- Stock donor sprites/HUD still represent the historical entrants visually; approved wrestler portraits/graphics, cinematics, event audio and durable on-disk saves remain outstanding.

- Menu global music, boot transition and WarGames clipping/stall remain separate workstreams and were not modified.

- CLAM is not installed locally. No CLAM result is asserted.

Reproduction from the ZIP: `cd CP366_Engine && make CC=clang arc370test arc365test arc366test arcade368test ex367test ui367test wg362test wg363test && python3 development/CP369_Arcade_Natural_Finishes/tests/native_cpu_tournament_gate.py && ./wfengine --selftest --frames 1200`.

Preserved baseline Golden Master and CP364 separate approved tournament media companion.