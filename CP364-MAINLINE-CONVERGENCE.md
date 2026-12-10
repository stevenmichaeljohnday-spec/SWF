# CP364 — Mainline convergence (10 December 2026)

## Source authority
- CP125: protected Golden Master, not overwritten.
- CP354 refresh parts: historical native-development source and authoritative earlier engineering reference.
- CP363: direct active-engine predecessor.
- CP364: single cumulative active native engine; source and assets distributed privately in the consolidated checkpoint ZIP.

## Completed
1. Updated the WarGames-only sprite reprojection after boundary corrections, entrants, cross-ring movement and spatial corrections. No change to classic WrestleFest or Royal Rumble paths.
2. Repaired cumulative linker dependencies in four older native WarGames test targets, now linking the newer CP363 activity module.
3. Recovered eight CP354-era source/header files for RR targeting, throw-source, capacity and native animation. **Review-only; not linked into the active engine.**
4. Included exact integrity-tested design ZIPs for Intercontinental Title tournament and WrestleMania IV. **Reference art, not yet live Arcade functionality.**
5. Recorded WarGames source archive checksum/entry count; supplied archive duplicates CP362 lineage.

## Verification
- LLVM Clang build: PASS (inherited compiler warnings remain).
- Golden Master 1,200-frame digest: `74c7ed06cbd31352` unchanged.
- CP362 native replay scenarios: 6/6 PASS.
- Inherited targeted CP349–363, CP360/CP361 tests: PASS.
- LLVM static analyzer on modified live module: no findings.
- WarGames stress seed 6: FAIL — no natural winner at 10,000 frames; HP idle 3,099 frames at frame 9,600.
- Visual gate: FAIL — default camera still clips wrestlers, optional smart camera can show empty ring. Screen projection rework is not yet a verified visible solution.
- CLAM unavailable in runtime.

## Next tasks
Real WarGames ring-aware CPU engagement and native camera/sprite spatial verification; preserve actual victory mechanics. Continue IC Title and WrestleMania IV native tournament integration through shared Arcade lifecycle, not parallel engines.

## Validation discipline
Designs, inherited source and accepted gameplay are separate statuses. CP364 checkpoint is a meaningful engineering and convergence increment, not an Arcade-complete release.
