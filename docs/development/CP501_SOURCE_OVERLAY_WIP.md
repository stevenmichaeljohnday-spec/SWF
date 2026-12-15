# Super WrestleFest â CP501 source-overlay donor animation catalogue (WIP)

Date: 2026-12-15. Source-only donor asset catalogue; **NO gameplay loops, match mechanics, AI, runtime hooks or game modes**. Do not modify Golden Master, CP380 or Royal Rumble.

## Exact recovered source facts

- 15,944 original wrestler-source sprite sequences joined by exact `source_sprite_id` and sprite name to the original 18,893-entry source sprite / speed tables. Input hashes recorded in `outputs/recovery_summary.json`.
- 4,302 **same-wrestler name-based base/foreground-overlay candidate pairs** (`Foreground`, `FG`, `Fore` suffix stripped). All 25 source actor groups represented. This is NOT 4,302 validated two-wrestler moves.
- 4,008 pairs have equal base and overlay sprite frame counts; 294 do not. Their 36,518 source ordinal-to-ordinal frame crosswalk rows preserve original atlas texture IDs, source rectangle and offset metadata, with original source IDs and source group identities.
- 4,030 pairs have identical original declared source sprite speed/type; 272 differ and need investigation before temporal pairing. All 4,302 pairs share identical **declared canvas size**, which is not pixel visual approval.
- 107 foreground/overlay-suffixed sprite names have no **exact base name in the same source actor group**. They are retained in `overlay_without_exact_base.csv`, not dropped.
- Original effective render timing, attack-versus-recipient relationships, live-game animation order/visibility and WrestleFest art conversion are **NOT certified**. No effective timing was fabricated; empty field in aligned output.

## Engineering verification

- Reproducible Python source join and catalogue: `source/recover_overlay_sequences.py inputs outputs`.
- C11 standalone validator of `outputs/pairs_native.tsv` checks consecutive indices, original sprite-index range, nonzero frame counts, aligned flag, duplicate overlays, numeric fields and truncated/overflow input handling.
- Local strict Clang -Wall/-Wextra/-Werror/-Wconversion/-Wshadow/-pedantic, ASAN and UBSAN pass. LLVM IR generated; malformed input tests (6 cases) rejected, valid file returns `SWF_CP501_NATIVE_OVERLAY_INDEX_PASS pairs=4302 same=4008 differing=294 aligned_frames=36518 speed_matches=4030`.
- Independent GitHub Actions pinned Ghidra 12.2 native-symbol audit staged in `.github/workflows/cp501-overlay-ci.yml`. Ghidra inspects ONLY native validator structure, NOT donor original binary semantics. Require actual passing CI log before claiming verified.

## Handover / future scope

Only use source-derived artifact recovery: genuine attacker/recipient role evidence, frame-timing and coordinate metadata, move animation cataloguing, source pixel export, and approved conversion into Wrestler Factory / Universal Move Library. Resolve 107 unmatched and 294 frame-mismatched overlays; no arbitrary frame stretching. Arena artwork and native rendering from CP498-500 remains reusable donor evidence. Do not undertake gameplay simulation/integration under RetroMania workstream.

## Dependencies

Original CP482 donor master: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q

Last protected CP500: https://drive.google.com/file/d/1yQC58tBEYugmA39mBmYrsMMdCJG4ao5F/view

Active development PR: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37

Resource registry: https://docs.google.com/document/d/1A8wKQL-G5NDSIgsb8gomTaKDo_aex8X9EP3QXFZ-WGk/edit
