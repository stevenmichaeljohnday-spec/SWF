# CP414 — Native WrestleFest 2012 combat routing (WIP)

This checkpoint moves the 38-character independent *source* move-data lookup into the **actual 1991 native move selector** at `eng_ws_move8`, retaining original controls, ROM fallback and mod-specific `movemap` priority.

## Native integration

In a scratch copy of the CP409/CP413 native engine (never the protected Golden Master or CP380):

1. Copy `wf_move_library.[ch]`, `actor_moves.[ch]` and `wf2012_native_bridge.[ch]` into `native/src/`.
2. Generate the private 38-actor registry with `generate_actor_registry.py` from the CP413 38-slot staging manifest, then put the generated `registry.c` into `native/src/`.
3. Put the private source-derived `all38_moves.c` (generated using CP412 tooling) into `native/src/`. **Never commit these private donor constants.**
4. Apply `native_package_move_gate.patch` from the scratch workspace root using `patch -p1`.
5. Rebuild the entire native engine using Clang. `src/*.c` picks up the bridge automatically.
6. With `WF2012_PROBE=1`, scripted matches report unmapped native move selections as `WF2012_UNMAPPED` and explicitly mapped selections as `WF2012_ROUTE`.

The bridge accepts only **explicitly validated** `wf2012_crosswalk` entries, matching source status, candidate ordinal, expected source move ID and a native move code. It rejects duplicate offsets, invalid slots, invalid source IDs, and the native `0xFF` run sentinel. The complete route list is validated transactionally before activation. **The default route list is empty**: the game behaves identically until a meaningful, verified crosswalk is developed.

Never assume a 2012 `StatusID` is equivalent to a 1991 category or that identically numbered moves share semantics. The original 2012 source currently lacks a validated source-to-native move correspondence.

## Verified in the private CP414 scratch engine

- Clang full native build with the 38 actual source groups and 95 real source move definitions: PASS.
- Real-source actor candidate validation: 38/38 actors, 569/569 candidate resolutions: PASS.
- ASan/UBSan for the independent bridge: PASS.
- Clang LLVM IR: generated.
- Native 1,200-frame digest: `74c7ed06cbd31352` unchanged.
- Native scripted 240-frame P1 (slot 44 Randy Savage) vs P2 (slot 71 Mr Perfect) in profile `cp4132012`: PASS, both native artwork packages loaded.
- Engine diagnostic: `WF2012_UNMAPPED slot=44 native_offset=0 stock_move=0`, proving live actor-specific hook execution.
- Genuine native framebuffer screenshot inspected: 320×240, 131 distinct RGB colours.
- `rumble.c` source SHA-256 unchanged: `eded5b1952d52420d41430f0aa60af96310268a81242e5c3e5a71b1d66930e64`.
- Ghidra 12.2 headless workflow verified successful on GitHub Actions run `49140562432`, with both `SWF_GHIDRA_SMOKE_PASS` and `SWF_2012_BRIDGE_GHIDRA_PASS`. This verifies the Ghidra infrastructure and earlier 2012 bridge, **not reverse engineering of the original commercial 2012 executable**.
- No actual 2012 combat moves are installed in gameplay yet. No complete independent wrestler gameplay certification.

## Next

Establish original move semantics and a verified donor/native animation-state crosswalk; apply routes in small controlled batches; visually confirm hitboxes, impact, reversals, animation timing and match continuity. Preserve the Royal Rumble implementation unchanged.
