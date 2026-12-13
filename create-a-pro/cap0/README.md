# CP385 — CAP0: universal white-label wrestler

**Status:** functional experimental C11 prototype; no native Arcade renderer integration and no gameplay or visual acceptance.

CAP0 is a protected, identity-neutral wrestler template. It supplies normalized physical defaults (1000 permille), shared animation capabilities, baseline CPU parameters, and the existing ROM-derived 64-byte generic move map. A spawn **copies** the complete profile into its own storage. CAP0 itself is never mutated.

## Public API

- `cap0_spawn`: allocate a fresh wrestler profile with a unique ID >= 12.
- `cap0_duplicate_as`: independent, deep value clone of an existing profile (even one migrated from the stock roster). Copies data and sprite references; resets animation/collision/visual certification because a new character must be checked independently.
- `cap0_import_stock`: import preserved original 64-byte moveset, using neutral placeholders for other as-yet-unverified attributes.
- `cap0_import_stock_snapshot`: full adapter contract for genuinely captured legacy attributes, moves, appearance and AI data, avoiding speculative rewriting of existing wrestlers.
- `cap0_set_gimmick` and `cap0_set_sprite`: edit the independent profile. Reassigning sprites invalidates certification.
- `cap0_validate`: validate profile metadata and enforce release-gate flags. The present flags are **not proof of an actual visual test**; native engine acceptance needs independent evidence.

### Slot identity versus CAP0 identity

Stock slots 0–11 are reserved for original wrestlers. New CAP0 IDs use a 32-bit independent ID space; they are **not** native engine slots. The registry capacity is caller-supplied, supporting 1,024 independent instances in tests without a fixed 44-slot architecture. This is not a claim that 1,024 wrestlers can be rendered simultaneously or that live roster integration is complete.

The template is read-only; changing one duplicate never modifies its parent or another duplicate. `parent_id` is audit lineage, not a shared data pointer. Generic moves are defaults only; every wrestler may override its own entire move map.

### Tests

Local Clang 17 optimized strict C11 compilation, ASan+UBSan and LLVM IR output passed. GitHub CI runs the same tests, including 1,024 unique profile IDs, no aliasing across Macho Man/Macho King configurations, preserving existing stock move bytes, full stock-stat snapshots, protection of reserved slots, and reject-on-uncertified release.

### Not yet done

- Bind this prototype to the actual native WrestleFest runtime and its frame/collision systems.
- Capture the full 12-wrestler Golden Master legacy snapshots and confirm exact behaviour.
- Perform genuine native visual certification before release.
- Establish persistent serialized profile formats and stable save migration.
- Ensure pointers supplied to registry remain stable for the lifetime of a session; profile arrays use caller-owned storage.

Golden Master and CP380 are unchanged. No Royal Rumble changes. This is a draft branch only.
