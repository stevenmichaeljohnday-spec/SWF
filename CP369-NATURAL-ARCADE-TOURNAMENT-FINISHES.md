# CP369 — Naturally completed native Arcade tournaments

**10 December 2026** · Parent: CP368 · Cumulative project ZIP: `SWF_CP369_Arcade_Natural_Tournament_Finishes.zip` (delivered in ChatGPT, **not** stored in GitHub).

## Focus: one workstream, Arcade tournament match completion

CP368 already had real native 1v1 launch and result callbacks, but its first 6,000-frame CPU trial stopped before a match ended. Rerunning unchanged CP368 with both competitors CPU-controlled produced a natural pinfall at frame **6,561** and a genuine bracket commit.

CP369 adds a headless **`--drive arcade-cpu`** mode that presses B1 **only on tournament selection/next-bout scenes**. With `WF_SEATED=0`, all matches are governed by the unmodified native CPU fighters, collision, referee, clock and final-result words; **the gate does not inject winners, outcomes, HP, damage, pinfall, referee state or time**. A new terminal-state trace permits verification of tournament championship.

## Genuine native full-bracket acceptance

| Bracket | Real 1v1 bouts | Naturally generated champion | Terminal frame |

| --- | ---: | --- | ---: |

| IC Title 1990 | **5** | **Brutus Beefcake** | **22,705** |

| WrestleMania IV 1988 | **10** | **Bam Bam Bigelow** | **50,870** |

These are **simulation results**, not historical prescribed winners. Native time-limit draws leave vacancies and reduce bouts according to already-approved bracket rules. For every bout, the acceptance runner validates launch -> genuine engine final result -> **exactly 90 native frames** of result pose -> one-time ticket commit. Both tournaments reach championship completion; no synthetic result fixtures are used in this end-to-end gate.

## Native visual acceptance

Inspected real 320x240 native gameplay images and championship views for **both** brackets. Fixed a genuine stale-view defect: after completion, the screen showed an irrelevant old `-- VS --` panel and stock wrestler donor IDs. The end state now displays only the correct winner name and an exit instruction. This is a functional development presentation, **not** final approved tournament artwork.

## Verification and preservation

- Clang 17 native `-O0` build passes; included executable is this debug build. Optimized `-O2` rebuild did not complete in this pass; retained parent CP368 archive still exists.

- LLVM AddressSanitizer/UndefinedBehaviourSanitizer passes for CP365 model, CP366 donor/replay, CP368 verdict/scene, CP367 hub/exhibition/approved PNG, CP362 and CP363 targeted WarGames.

- Golden Master 1,200-frame selftest: **`74c7ed06cbd31352`**, unchanged.

- Source archive CRC verified: **2,920 entries**; **2,899 inherited CP368 entries unchanged**, five intentionally altered inherited files, sixteen newly added paths. SHA-256: `fc10835abb5d9db5881ea8ea345b4b9d322619a7b08bc39b9c742c6b7a5104bf`.

- No CLAM installed.

## Not yet accepted

Human-controlled end-to-end playthrough and formal controller selection, historically correct in-ring sprites and HUD, approved bracket art/cinematics/audio, and persistent on-disk saves remain open. WarGames clipping/stall and menu soundtrack/boot transition unchanged. The GitHub repository holds this **engineering record**; the actual cumulative C engine is provided by the CP369 ZIP in ChatGPT.

Reproduce after extraction: `cd CP366_Engine && python3 development/CP369_Arcade_Natural_Finishes/tests/native_cpu_tournament_gate.py`.