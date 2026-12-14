# CP428 — ambiguity-safe 1989 source packet tracking (not native gameplay)
Base: CP427 GitHub commit 29a4efa; retains 70% planning baseline.

## Delivered
- Replace single nearest-match tracking with conservative unique bipartite candidate matching. Identical tiles within plausible motion range cannot silently swap provisional IDs when two source packets overlap or compete for one prior packet. Ambiguity is exposed explicitly and provisional identifiers reset.
- Preserve track age across unambiguous frames, allow packet RAM reordering, keep entire update and output atomic on failures (including insufficient output capacity and identifier exhaustion).
- Observe real CP426 Technōs sprite-RAM packet layout, but the unit tests necessarily generate controlled synthetic RAM packet inputs. All source observations have owner_verified=0.
- Regression includes packet continuity, teleport discontinuity, identical overlapping packets, reordered packet slots, zero-packet frames, all 102 supported packet slots, failure atomicity, and identifier exhaustion.
- GitHub Actions CI: strict optimised Clang and ASan/UBSan; LLVM IR emitted. Separate SHA256-pinned headless Ghidra 12.2 job imports compiled C binary and decompiles three relevant functions (subject to workflow outcome).

## Scope and blockers
This is a source diagnostic and Wrestler Factory engineering component. It neither performs actor ownership classification nor supplies eight authentic portraits, composed animation cycles, or live mixed-source native matches. Conservative matching deliberately breaks continuity for uncertain configurations, rather than certifying a potentially wrong actor.
Actual original-game consecutive RAM captures must be collected and matched with reviewed palettes/recorded context. Native combat and HUD gates remain pending.
No Royal Rumble, protected CP380/Golden Master, or main branch files are modified.
