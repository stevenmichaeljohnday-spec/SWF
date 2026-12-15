# British Bulldog V0.3 – reference-led motion study

## Actual deliverable
- Unmodified approved SummerSlam 1992 Bulldog master (52x94 RGBA).
- Real distinct pose sequences drawn from original RetroMania animation sheets, separated into actor/recipient PNG frames and recoloured as preliminary Bulldog palette adaptation.
- Four move families, all individual transparent 192x192 PNGs; source sheets retained separately and identified.
- A sheet for visual inspection and GIFs for pose progression.

## Not yet approved or claimed
The donor physiques, hair, gear silhouette, face and pose anatomy remain recognisably source-derived. Costume repainting is approximate, **not** Bulldog's finished Union Jack tights, white boots with lettering, nor the approved likeness transferred anatomically. Paired frames are **NOT** proven synchronised: GIF lanes are intentionally separate. Vertical Suplex has no validated delayed-hold extension. Piledriver is a Tombstone donor, not yet matched to the original WrestleFest piledriver. No gameplay integration. This is a reference-led motion study to replace rigid rotating-stance mockups, **not** release-ready animation.

## Next production steps
Re-illustrate true Bulldog identity per unique pose using master anatomy; authoritative move reference matching; manually inspect contact pivots and paired anchors; use live actor events, then visually inspect native gameplay. No protected masters or Royal Rumble changes.

## Frame-rate evidence
Original donor authored-rate metadata is preserved in `source_authored_rates.json`. The Animal VerticalSuplex performer lane is encoded in `frames_per_second` while its recipient is `frames_per_game_frame`; runtime playback and move roles must not be assumed equal.

## Geometric correspondence
`geometry_and_timing_staging.json` contains factual alpha bounding boxes, centroids and baseline pixel anchors; suggested broad phases are **provisional** and not anatomical joint/contact correspondence.

## Engineering
`scripts/run_validation.sh` runs PNG geometry checks, dynamic checks via Clang ASan/UBSan, and LLVM IR generation. These tests prove asset integrity only; they do not prove motion quality. No native gameplay was modified.
