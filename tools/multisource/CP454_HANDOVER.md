# CP454 — Authentic WWF Superstars sprite assembly grammar and trace-ready Wrestler Factory

**Date:** 14 December 2026. **Starting checkpoint:** CP453 (70% provisional).
**Branch:** `cp381-create-a-pro`, draft PR #37. Never modify/merge CP125 Golden Master, CP380 Arcade Master or Royal Rumble.

## What is implemented

### Exact sprite-RAM record decoder (`wf1989_sprite_assembly.[ch]`)

Recovered **record format** from public MAME source `src/mame/technos/wwfsstar.cpp`:

- Actual `0x100000–0x1003ff` 68000 RAM range, 1,024 bytes total, 102 complete 10-byte records and 4 leftover bytes.
- 5 big-endian words per sprite; enable, x/y 9-bit coordinates, tile ID, palette bank, flipx, flipy, vertical 1/2-tile chaining, full flip-screen behavior.
- Tile numbers index the **16,384 authentic CP453 16×16 source tiles**; transparent colour index 0 is never drawn.
- Compositor maintains original 128–383 sprite palette indices (source colour-bank 0–15); no invented RGB palette or character identity.
- Optional 384-entry big-endian `xBGR444` palette RAM conversion to RGBA when real palette snapshots are available. No palette ROM is fabricated.
- Bounds checked, rejects invalid lengths, IDs, flags and bad arguments before output writes.

This is native pixel-accurate **hardware record assembly**, not verified wrestler pose/animation identification. The test image uses synthetic RAM records and original Basic Fun ROM graphics. The image itself labels this distinction.

### Trace importer and CPU static-audit evidence

- `wf1989_sprite_trace.py` ingests explicit, sequential, SHA256-verified **raw 0x400-byte** per-frame sprite RAM snapshots, preserves caller-provided timestamps and screen-flip flags, and emits decoded source records. Missing/reordered/modified snapshots fail closed; no timing or actor identity is asserted by the importer.
- `wf1989_program_refs.py` validated the source M68000 program SHA and found **8 word-aligned, exact-opcode immediate-address anchors** to `0x100000` sprite RAM, plus **2** to `0x140000` palette RAM. These are static address anchors, not recovered animation functions/control-flow certification.
- `wf1989_actor_pose_bridge.[ch]` connects *manually reviewed* sprite record selections to independent CP451 Superstars performer/config IDs. No guessing by tile visual appearance; no release/gameplay certification.

### Verification

- Local Clang 17 `-std=c11 -Wall -Wextra -Werror -pedantic -O2` PASS.
- Clang AddressSanitizer / UndefinedBehaviorSanitizer PASS; LLVM IR emitted.
- Native full 102-record + 204 tile-part capacity, flip-screen, chain, palette index/colour memory and invalid-input tests PASS.
- Separate synthetic trace input tests PASS (time order, missing records, source hash, overwrite guard).
- Real user Basic Fun ROM graphics: 24 synthetic RAM records referencing 48 original tiles composited into 320×240 source-indexed canvas; independent Python comparison matched **76,800/76,800 indices**, including **5,424** nontransparent pixels.
- No real in-game 0x400-byte sprite RAM trace was recovered in CP454. No valid complete authentic character animation timings, hitboxes or attack/reaction moves were recovered.
- Ghidra still absent. No claim of decompilation. Follow CP453 headless setup when available.

## Next CP455: actually capture active original game frames

1. Run the verified Basic Fun game variant in a compatible emulator or inspect runtime through Ghidra. Capture `0x100000..0x1003ff` *and* `0x140000..0x1402ff` alongside frame number, timestamp and game-screen state.
2. Replay genuine memory captures through CP454 compositor, compare rendered pixels against real screenshots and inspect per-record motion for actor groups.
3. Human-review grouped records for the eight independent characters. Lock frame sequences and durations once source provenance and frame order are certified.
4. Use CP451 Treatment D palettes on physically composed pose sequences (actor-specific palette audit; no automatic character assignment) and approved historical geometry. Continue independently mapping native movement/impact/recovery.
5. Actual in-match visual certification and Golden Master regression required before release.

**Checkpoint boundaries:** Source-only tools are committed to GitHub; proprietary ROM, binary game executable, screenshot pixels and recovered graphics stay exclusively in private conversation/Drive ZIPs. PR remains draft/unmerged. Overall 70% provisional.
