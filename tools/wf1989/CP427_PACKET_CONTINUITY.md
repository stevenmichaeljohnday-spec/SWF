# CP427 — Genuine 1989 source sprite-packet continuity foundation
Baseline: corrected CP426, commit 4f9a8638. Scope: separate diagnostic tooling; 70% project planning estimate unchanged.

A standalone C11 temporal tracker consumes consecutive original Technōs sprite-RAM packet frames using CP426's corrected decoder. It gives **provisional per-packet track IDs** using original tile, palette bank, chain length and bounded displacement. Disappearance or large displacement creates a new ID. Every observation sets owner_verified=false: packet matching is not proof of wrestler identity, assembled animation poses, source bounding dimensions, portraits, collision, or native gameplay.

The module is intentionally not wired into the native engine, Golden Master, CP380, or Royal Rumble. All eight Superstars wrestlers still require reviewed sprite ownership, actual select/HUD portraits and native combat proof. In particular, André's boss presentation does not furnish a selectable portrait; none is fabricated.

Engineering: local Clang 17 strict -O2 test PASS, ASan/UBSan PASS, LLVM IR emitted. Tests use synthetic RAM packets **solely for functional contracts**. No authentic two-frame RAM capture is supplied in the corrected CP426 ZIP, so source-to-source actor tracking and real mixed-source gameplay are not verified. Ghidra is not installed in the local execution environment; no new Ghidra verification is claimed.

Next: capture complete consecutive original Superstars RAM/palette snapshots, review ambiguous same-tile cases, associate sequences with wrestlers manually, then feed approved sequences through existing atomic eight-actor factory gates. Avoid using this diagnostic identity as gameplay identity.
