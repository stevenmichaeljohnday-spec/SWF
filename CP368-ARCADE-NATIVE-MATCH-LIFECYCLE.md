# CP368 — Native Arcade tournament match lifecycle

Date: 10 December 2026. Parent: CP367. Golden Master protected.

Cumulative ZIP: SWF_CP368_Native_Arcade_Match_Lifecycle.zip (delivered via project conversation, not hosted on GitHub).

## Implemented

- The existing IC 1990 and WrestleMania IV bracket offers now launch into real native 1v1 gameplay with recycled stock appearance donors, preserving independent historical entrant IDs.

- Scoped native team sizes 1 versus 1, and exclude stale prior character-select pad assignments. The default original Arcade Game Select is retained; tournament route remains opt-in.

- A real-result reader requires matching final native result flags, never HP, time, scripted winner or incomplete result. Native weapon-DQ source event supplies actual offender side. A completed verdict stays on the native screen for 90 frames and then advances via a unique ticket; duplicate callbacks are rejected.

- Existing shared source interfaces used only for that match lifecycle. No expansion into other modes in this checkpoint.

## Verified

- Full Clang build and LLVM ASan/UBSan CP368 verdict, donor/replay and scene-return fixture tests pass.

- Separately rerun CP365, CP366, Exhibition, hub, approved UI and targeted CP362/363 WarGames regressions pass.

- Visually inspected authentic 320x240 native frames of both IC and WrestleMania IV 1v1 matches and WM IV next-bout card.

- 6,000-frame genuine CPU-versus-CPU match remained stable but did not end. The result-to-bracket callback was verified with isolated synthetic final-word fixtures ONLY; this is NOT an end-to-end natural tournament acceptance.

- Golden Master 1200-frame digest: 74c7ed06cbd31352 unchanged.

- ZIP CRC pass; 2,904 entries; eight intentionally modified inherited files and 18 new paths; all other inherited file contents unchanged by size/CRC.

## Outstanding

- Naturally concluded native match and end-to-end winner/next-round/title validation with human-controlled visual acceptance.

- Historical wrestler sprites/HUD, final player selection, approved bracket graphics, event media and audio.

- Separate WarGames clipping/stall and global-menu boot/audio issues unchanged.

The cumulative ZIP is the source-of-truth native engine delivery. GitHub currently tracks checkpoint documentation rather than storing the whole engine.