# Super WrestleFest — CP502 source-name animation role counterpart catalogue (WIP)

Date: 2026-12-15.

## Agreed scope

**Donor-only:** Wrestler sprite and animation extraction; base/foreground artwork; original frame geometry, animation timing only where recovered; arena donor assets; approved pixel conversion; source-backed catalogue input for Wrestler Factory and Universal Move Library. **No gameplay loops, game mode/AI recreation, engine hooks, live match systems or Royal Rumble changes.** Protect CP125 Golden Master and CP380 Arcade Master.

## New recoveries (these are NOT authenticated performer/recipient interactions)

- Recovered **846** name-correlated same-wrestler counterpart candidate sequences from the 15,944 original RetroMania wrestler-source sequences across **all 25 original source actor groups**. One name is an `In<Move>` form, the other is an exact `<Move>` (702 records) or `Perform<Move>` (144 records) counterpart *within the same original actor group*. Every row preserves true original sprite IDs, frame counts, name-match rule, and wrestler source group.
- 144 distinct shared `Move` naming stems; 229 pair records have matching frame counts and 617 do not. This is *not* evidence for uniform frame timing or synchronisation. `role_confirmed_from_animation=false`, `frame_timing_synchronised=false`, `cross_wrestler_pair_confirmed=false` on **all 846**.
- Further classified the 107 CP501 source-named foreground overlays lacking an exact same-group base. Five have case-insensitive same-group base-name candidates, with original IDs preserved: Animal `InBamBams` (4876); Nikita `InAlabamaSlam` (16044); Matt Cardona `ClotheslinedOverRopes` (10728); Blue Meanie `InCornerBielThrowUp` (6420); Smash `ArmLockFinisher` (13953). Remaining **102** have no exact or casefold matching base in same or other group. These remain unresolved; no sprites deleted and no synthetic frames.
- Source hash: `5ddd8bb227e70023a325ca067e8a57bdaf0481804bce0aa65d4d0ace97878ee6` for `retro_move_factory_source_sequences.csv`; input archived in ZIP.
- Source frame geometry extension: **11,541 original texture rectangle and offset records across 1,692 distinct original sprite IDs** are cross-referenced to those 846 name-matched candidate pairs, with contiguous ordinals and original group/source names checked. **116 records have 1×1 source rectangles** (potential placeholders; not classified as empty artwork without examining original pixels). Complete 12MB source frame crosswalk and 11,541 derived geometry rows are included in the ZIP and a deterministic compressed geometry snapshot is committed to GitHub; independent deterministic reconstruction/verification passes. No synchronous two-wrestler frame timing is inferred.
- Move stem catalogue is a **naming schema** for further source animation validation, not 144 certified combat moves; actor group match is not proof of a correctly synchronised two-wrestler animation.

## Independent engineering tests

- Source extraction determinism: re-running `source/recover_role_counterparts.py source outputs` reproduces five catalogue files byte-for-byte.
- Strict Clang C11 (`-Wall -Wextra -Werror -Wconversion -Wshadow -pedantic`), LLVM IR emitted (`evidence/verify_cp502.ll`), independent C record validator of all 846 rows, ASAN/UBSAN, and 9 malformed input tests passed locally.
- Separate independent CI catalogue validator checks original IDs/counts and consistent exported TSV, and rejects 6 malformed input types.
- GitHub Actions `.github/workflows/cp502-role-candidates-ci.yml` pins Ghidra 12.2 with SHA-256; Ghidra audit only recovers native validator symbols. **Do not claim Ghidra pass until actual workflow log is checked.** GitHub CI does not independently download the original 1.9MB donor sequence input; re-extraction checks are local and the complete input is archived in this ZIP.

## Reproduce

`python3 source/recover_role_counterparts.py source /tmp/cp502-output`

`clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic source/verify_role_counterparts.c -o /tmp/cp502verify`

`/tmp/cp502verify outputs/role_counterparts_native.tsv`

`python3 source/test_cp502.py /tmp/cp502verify`

`python3 source/attach_frame_geometry.py source/CP481_source_frame_crosswalk.csv outputs/role_counterpart_candidates.csv /tmp/cp502-geometry`

`python3 source/test_geometry_cp502.py`

Standalone archival source inputs are included. Original private RetroMania `data.win` is not redistributed here.

## Resource registry

- Base development PR #37: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37
- Protected CP500 milestone: https://drive.google.com/file/d/1yQC58tBEYugmA39mBmYrsMMdCJG4ao5F/view
- CP501 overlay catalogue: https://drive.google.com/file/d/1yd9kUNuxsn0NNsoqm5LoU8TgafY0_Qvo/view
- **CP502 current consolidated verified-source archive:** https://drive.google.com/file/d/1pDu58kTVyM6QebDvwjSV-EVhO_dcqWYC/view
- Source CP482 original library: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q
- Persistent handover registry: https://docs.google.com/document/d/1A8wKQL-G5NDSIgsb8gomTaKDo_aex8X9EP3QXFZ-WGk/edit

Next engineering: establish source-backed role and frame correspondence evidence for these candidates; verify frame geometry, per-action temporal metadata and asset pixel conversion. Preserve all unresolved source records; never stretch or fabricate frame timing. This CP502 name-evidence work remains WIP pending visual and metadata verification.
