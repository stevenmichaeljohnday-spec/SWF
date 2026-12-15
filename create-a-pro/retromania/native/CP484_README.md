# CP484 — RetroMania native two-actor diagnostic stage (15 December 2026)

**New actual native functionality:** source-indexed independent RetroMania actors can now be composed together on a 320×240 SWF-sized stage using their own genuine sprite crops, previously approved body geometry and a stable independent foot pivot. Clang C11 implements source-frame retrieval, original-canvas reconstruction, exact RGBA geometry, sprite transparency and layer depth sorting. A neutral grey backdrop is explicitly **not** a donor arena or final native ring.

Private-source local verification:
- Six separate 320×240 dual-actor rendered scenes: Randy Savage, Hawk, Animal, Smash, Matt Cardona.
- Twelve real source-frame instances, all using the original approved reference geometry profiles. No additional body sizes inferred; twenty remaining profiles untouched.
- Six independent Python/Pillow source rebuild comparisons versus the actual Clang-produced 320×240 RGBA output; **zero differing RGBA bytes**.
- Six scenes **without viewport crop**. Original PNG sources and shading untouched. Sprite transformations only use the approved geometric dimensions.
- Strict local Clang C11 optimized, ASan/UBSan, emitted LLVM IR and donor-free synthetic z-depth/pixel tests PASS.
- The branch's new GitHub workflow validates native compilation, sanitizers, source-neutral alpha-depth fixture and Ghidra 12.2 inspection of **SWF's compiled native renderer**; CI must be independently checked before calling the remote jobs passed.
- Archive evidence in the local CP484 checkpoint includes screenshots, source origin, each source sprite frame ID, independent pixel proof, source geometry ledger and explicit unverified items.

**Scope limitations:** Independent sprite poses placed side by side are not authentic paired attacker/victim animations. No original per-move durations, source gameplay event tick mapping, contact offsets, collision/hitbox, finished RetroMania art treatment or actual SWF match dispatcher integration is certified. The final visual review and authentic game timing remain distinct approvals. This diagnostic never substitutes stock animations into production, never enters Royal Rumble, and never changes CP125/CP380.

Source archive, original sprite sheets and user-owned donor binaries are excluded from public GitHub. The approved source geometry ledger and 25-character index are preserved in the private CP484 checkpoint.
