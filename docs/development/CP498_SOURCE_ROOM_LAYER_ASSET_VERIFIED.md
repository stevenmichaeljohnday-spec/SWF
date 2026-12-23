# CP498 — Complete static ROOM source structure recovery (2026-12-15)

CP498 static donor source extraction and local Clang/LLVM verification **PASS**. Ghidra native-background CI **PASS**, native-asset CI extension awaiting fresh results. This is NOT a Super WrestleFest in-engine arena rendering certification. Next CP499, pending active CI readback.

## Permanent source archive — Google Drive
https://drive.google.com/file/d/1rXAQwoQrK5YXhFDYyO_OQ8uWtJByn4fs/view
ZIP SHA256: `72e230f3a2070e4a0a0bf72290cfa91aa6bcbdc226f08c66f5f67f7eb99993ca`; bytes 123,630; 25 entries. Contains START_HERE.md, SHA256SUMS.txt, source recovery scripts, raw source-offset tables, independent C validators and LLVM IR. Does not include proprietary donor data.win.
Donor binary SHA256: `f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10` — retrieve from CP482 source master: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q

## Independently verified
- All 46 ROOM records, 1,912 original object instance placements and instance-layer membership links.
- 1,302 ROOM layers: background 945; instance 312; path 27 (no payload); asset 14; tile 4 (empty sentinel). Static structure is fully accounted for, not necessarily all runtime scene content.
- 932 named background sprite references (681 distinct IDs), 13 empty.
- 107 asset placements across 14 asset layers and 8 rooms, 73 distinct sprite IDs, all resolved by source SPRT table.
- Combined 1,039 source sprite placements and 753 distinct sprite IDs; 18,893 SPRT records in original source.
- The source sprite registry includes original room name, layer, layer depth, source offsets, index and actual name. Asset placements preserve x/y, scale/alpha and graphic string.
- All-local strict Clang, LLVM IR, AddressSanitizer and UndefinedBehaviourSanitizer checks pass through `bash CP498/run_tests.sh /path/to/data.win`.
- Headless Ghidra native checker proof: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49529792255 ; marked SUCCESS, verified log contains `SWF_CP498_GHIDRA_PASS`. Checks compiled native validator structure, not donor binary semantics.

## Source and CI
https://github.com/stevenmichaeljohnday-spec/SWF/tree/cp381-create-a-pro/create-a-pro/cp498
https://github.com/stevenmichaeljohnday-spec/SWF/actions/workflows/cp498-layer-ghidra.yml
Extended asset validator Ghidra CI request: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49530888951 — pending at archive publication; verify before certifying new Ghidra stage.
Branch `cp381-create-a-pro`, PR #37; do not overwrite concurrent Japanese donor work.
Handover protocol: https://github.com/stevenmichaeljohnday-spec/SWF/blob/cp381-create-a-pro/docs/HANDOVER_PROTOCOL.md
Google Drive handover registry: https://docs.google.com/document/d/1A8wKQL-G5NDSIgsb8gomTaKDo_aex8X9EP3QXFZ-WGk/edit

## CP499 / CP500 gate
CP499: pixel-perfect original sprite texture extraction and compositing of static source scenes with verified layer depth, scale, alpha, room clipping and evidence images; moveset and actor geometry extraction in parallel. Do not approve new visual treatment without user approval.
CP500: substantive reusable native renderer/scene integration with Clang/LLVM tests, Ghidra structural verification, comparison renders and restored mirrored checkpoints. Do not count progress simply because a new label is assigned.
Golden Master, CP380, Royal Rumble all protected and unmodified.
