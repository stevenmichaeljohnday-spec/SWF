# Super WrestleFest — Codex Engineering Instructions

Baseline: CP512 FINAL accepted; CP513 is WIP. Never report CP513 complete without native visual acceptance and regression.

## Canonical technical sources
- Read `docs/cp513/CONSOLIDATED_WIP_HANDOVER.md` first.
- Read `docs/codex-migration/MIGRATION_README.md` before source edits.
- GitHub source/commits and Google Drive archive manifests are separate sources of truth; reconcile them, do not assume either is exhaustive.
- Original CP125 Golden Master, CP380 Arcade Master, Royal Rumble, accepted environments and closed donor workstreams are protected. Do not edit their original archives.

## Engineering contract
- Implement actual C/SDL2 engine work; build with Clang/LLVM; execute tests; retain logs, diffs and reproducible commands.
- Independent wrestler definitions must never silently fall back to Hogan, Perfect or another stock identity. Reject incomplete identity/art/move/AI definitions clearly. Shared generic algorithms are fine; inherited wrestler identity is not.
- Preserve stock 1,200-frame regression digest `74c7ed06cbd31352` and verify independent native gameplay visually before reporting a playable wrestler.
- Check branches/PRs before every merge; draft PR #37 is open and unmerged. No forced branch overwrite and no merges into protected branches without user approval.
- The CP513 late-stage WIP ZIPs must be restored and tested in chronological order; do not assume these are already committed to GitHub.
- Never repeat status-only updates in response to engineering instructions. Distinguish inspected / modified / compiled / executed / rendered / visually accepted states.

## Asset privacy and rights
Repository is PUBLIC. Do not commit historical conversation exports, donor ROMs, unlicensed artwork, third-party binaries, passwords, private access links or personal data. Maintain restricted binaries and conversation history separately in private Google Drive or other access-controlled storage.

First open engineering issue after migration: reproduce strict independent identity headless combat, then replace palette/sprite stock identity dependencies (`sprite.c:702` was the latest reported failure); integrate authentic Savage artwork and validate a full visually rendered match.

## Continuity before engineering
Read docs/codex-migration/CONTINUITY.md and docs/HANDOVER_PROTOCOL.md alongside
the historical handovers above. Check later development commits, private
decision records and relevant earlier branches before proposing new work.
Treat an absent specification as a retrieval gap. Preserve previous approvals
and verify the scope of a test before repeating it or claiming acceptance.
