# Super WrestleFest — CP510 RetroMania donor reference library closure

## Purpose and acceptance

**Workstream completion: donor-library reference package, not RetroMania game recreation.**

This consolidated *user-owned, private* archive provides the recovered original artwork and approved geometry for the 846 source-named clip candidates, approved standing sprites for **all 25 wrestlers**, exact CP509 original sprite authored-rate metadata for **1,692** source clips, original source frame bank, source animation indexes and source-backed scene/arena reference packets.

The **original 15,944 wrestler sequence/128,439 indexed wrestler-frame corpus** and original game master remain in the earlier CP482 source master. This package includes the **15,944 wrestler source-sequence records** and the wider **145,457-row CP481 original source frame crosswalk across 18,893 sprites / 65 source groups** but **does not duplicate every original texture atlas from CP482**. Their complete original pixels remain retrievable from the CP482 master as an immutable dependency. The original source renderer and full source assets are not recreated here.

## Folder layout

`WrestlerFactory/ReferenceLibraries/RetroMania/`

- `Original/SpriteSheets/` — **846 unaltered CP506 original sprite sheets**.
- `Original/NativeBank/` — CP505 native original-pixel bank, which accepts source sprite/candidate/ordinal identifiers.
- `Approved/Standing/` — **25 user-visually-approved standing sprites**, copied unchanged.
- `Approved/AnimationSheets/` — **846 individually approved-geometry source-order sheets**; no per-frame autosizing.
- `Environments/ScenePackets/` — **eight source-pixel room composition data packets**; scene content is static source-derived reference, not authenticated live game draw order.
- `Environments/StaticPreviews/` — source scene compositing samples, labelled provisional.
- `Environments/LayerRegistry/` — recovered room, layer, placement and background source metadata.
- `Metadata/` — 25-wrestler geometry CSV/registry, exact CP509 source-rate library, 846-pair/1,692-lane unified import index, 18,893 sprite authored speeds, full 15,944-sequence source catalogue and 128,439-frame crosswalk, source-rate trace and provenance report.
- `Provenance/` — independent donor source, conversion and archive hashes, status and non-claims.

Importable library resolver `src/resolve_reference.py` retrieves a given `(actor_group, source_stem, lane)` with its unchanged original sheet, approved geometry sheet, authentic source-rate metadata, and an explicit denial of runtime pairing/timing approval. `tests/test_reference_resolver.py` exercises all 1,692 lookups against the actual asset tree. CP509 Clang/LLVM/Ghidra tests remain the verified native source-rate component; CP510 is integration/packaging, not an excuse to rebuild the geometry or original sprite banks.

## Explicit unresolved fields — NOT donor-library blockers

- Same-actor source-name candidates **are not confirmed attacker/victim role pairings**.
- Source-authored default frame speed is known, **but GameMaker runtime image_speed/state overrides and true in-match delays, hold, loop, move termination and cross-wrestler positions are not**.
- 121 name-pair candidate lanes have different authored default rates, which cannot be corrected by guessing.
- Eight scene packets are original source-derived static scene references, not validated live arena layering.
- Certain original catalogue overlays/animations remain ambiguous/unmatched. They have not been deleted or invented.

These unknowns must be passed to *future* engine/animation authors as distinct fields. Do not add unverified gameplay or animations to Super WrestleFest merely to make completion appear larger. Original physical proportions and palette are **user-approved and locked**. Do not reopen visual approval.

## Source provenance and protection

- Main branch PR #37: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37
- CP482 original master source folder: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q
- CP505 original native animation bank: original pixel sample/source lookup.
- CP506 original named sprite sheets.
- CP508 approved per-wrestler geometry propagation: user-approved.
- CP509 original sprite source default rates: independently native validated.
- CP498/CP499 original source room/layer environment references.
- **No playable wrestlers or slots, no original game emulation, no Golden Master/CP380/Royal Rumble changes, no runtime assets altered.**

This is the RetroMania donor-reference *workstream closure*. It is not certification of complete Super WrestleFest game integration, nor of effective original runtime animation timing. It is intentionally archived as private artwork with GitHub hosting only clean-room import code and noncommercial metadata summaries.
