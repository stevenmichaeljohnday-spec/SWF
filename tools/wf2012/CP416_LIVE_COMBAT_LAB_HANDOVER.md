# CP416 — Native independent combat-route laboratory (verified WIP)

**Scope:** Real independent 2012 wrestler-to-1991 native move routing now exists in an isolated lab profile. It is opt-in, OFF by default, and is **not authentic independent 2012 combat certification**.

## Engine integration

- Add `wf2012_lab_routes.[ch]` to CP415 native `src/`.
- `wf2012_native_bridge.c` now invokes `wf2012_lab_init()` before an actor-specific move lookup. Existing normal fallback remains unchanged unless two explicit env controls are set:
  - `WF2012_LAB_ENABLE=1`
  - `WF2012_ROUTE_FILE=/absolute/path/to/routes.csv`
- Route CSV columns (decimal): `native_slot,native_offset,donor_status,donor_ordinal,expected_donor_move_id,native_move_id`.
- All rows validated transactionally against wrestler-specific source move-selection data; no partial acceptance. Unknown, duplicate, malformed or out-of-range rows reject the entire batch. `0xFF` run sentinel cannot be mapped.
- Source move names/IDs do NOT establish original animation, hitbox, damage, input or timing equivalence.

## Genuine native experimental match

With CP415 sprite/presentation profile `cp4152012`, Jake Roberts (slot 45) vs Mr Perfect (slot 71), a scripted held opponent and button selection exercised native offset 33. The unmodified native selector returned `36`, and an experimental backbreaker crosswalk (2012 source move 13, status1 candidate0) returned `44`.

Log: `WF2012_LAB_ACTIVE validated_routes=1; EXPERIMENTAL NOT CERTIFIED` and `WF2012_ROUTE slot=45 native_offset=33 donor_status=1 donor_ordinal=0 donor_move=13 native_move=44`.

180-frame native screenshots differ in 54,078 RGB pixels. **This proves live gameplay routing, not authentic 2012 backbreaker animation.** The same scripted CP416 match, with experimental routing disabled, was **pixel-identical** to the unchanged CP415 executable's captured framebuffer (SHA-256 `f4755028d6f96d91fd555fb95e7f1f0a7b602cae964d1179f4ea864ceae50527`). Unmodified 1,200-frame digest `74c7ed06cbd31352`. Clang normal full-native build PASS; Clang strict ASan/UBSan synthetic routing tests PASS; LLVM IR emitted. Full native-engine ASan/UBSan runtime not claimed.

## Source 2012 animation completeness — important architectural discovery

- Inspected the 269 original source animation records and the 38 recovered 2012 wrestler/slot manifests.
- 81 reciprocal source animation pairs × 38 actors = 3,078 actor-pair coverage checks.
- Only **7/81** source animation pairs per actor have both full tracks staged in CP413's 88-pose first native pass: 266/3,078 checks. These are Grapple Stand, Grapple High/Low, Irish Whip/Whipped, Dogfight Standstill, Dogfight Higher/Lower, Tag In/Out and Victory P1/P2. This means *frame presence only*, not animation or gameplay certification.
- **56/81 paired source animations contain an original metadata reference to `none_sprite.sst`**. This is not a missing-file result and must not be arbitrarily filled with generated art. Determine whether the source engine intentionally hides tracks, blends composition, or uses an alternate layer.
- Suplex (source animations 19/20), Backbreaker (91/92), DDT (103/104), and Perfect-Plex (243/244) have source frames in the full CP412 donor library, but do NOT have complete independent attacker/victim native pose coverage yet.

## Preservation

CP125 Golden Master, CP380 Arcade Master and original Royal Rumble implementation unmodified. Scratch `rumble.c` SHA-256: `eded5b1952d52420d41430f0aa60af96310268a81242e5c3e5a71b1d66930e64`. CP415 HUD, SELECT PLAYER avatar and classic 1991 HUD geometry retained.

## Next: CP417

Recover and stage a full real attacker+victim animation at 41% native scale, including the source's special `none_sprite` semantics and x-offset/layer metadata. Map meaningful native poses and timing without replacing them with stock clones. Test genuine in-match impact/recovery and both human/CPU execution before enabling any production move route. Apply across the factory only after the pilot is verified.

GitHub contains only the source-neutral implementation and verification scripts. The private CP416 consolidated ZIP carries the rebuilt native executable, original user-supplied development-profile assets inherited from CP415, full per-actor coverage report, logs and genuine framebuffers. Full CP412 source texture banks remain separate, as intended. **Overall project estimate remains 67%** until actual independent source move execution is certified.
