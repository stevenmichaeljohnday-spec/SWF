# CP387 — Super WrestleFest franchise catalogue

**Scope:** prototype library on the draft Create-A-Pro branch; not connected to the native match renderer. This is an engine capacity and data model test, not a playable wrestler certification.

## One wrestler, many appearances, multiple games

- A **64-bit permanent performer ID** identifies the same person throughout Super WrestleFest, Super WrestleFest 2 and Ultimate WrestleFest, independently of roster slots.
- Each independent **32-bit configuration ID** is an era/gimmick representation of that person, with its own CAP0 physical attributes, moveset, CPU style and appearance references.
- Configurations have historical active years and independent WWF/WCW/ECW/NJPW/AJPW federation flags.
- Games are represented as additive membership flags. The same configuration can appear in one, two or all three products without an additional duplicate.
- `asset_pack_id` is a shared external resource reference to support asset deduplication later. This prototype **does not implement texture streaming or an asset repository**.
- `parent_config_id` records duplicate lineage, but the copied CAP0 profile carries no mutable alias to its parent. New configurations invalidate visual/collision certification where copied from another character.
- Hash-indexed identity and configuration lookup replaces a linear roster scan in this new catalogue. The existing CAP0 runtime registry is unchanged and is not required to search the franchise catalogue.

## Measured 10,000-profile stress case

- **500 permanent identities, 20 CAP0 profiles each = 10,000 profiles.**
- 3 game membership flags; 5 federation membership flags; historical years; 100 reused asset-pack IDs.
- `6,618,336` bytes of allocated catalogue storage on the Linux x86_64 Clang 17 test target (approximately 6.31 MiB). Does not count sprites, textures, audio, rendering buffers or application runtime overhead.
- Verifies creation and hash-index lookup, ownership, federation/game counts, duplicate rejection, profile isolation, capacity enforcement, certification invalidation and safe teardown.
- C11 strict Clang optimized, Clang ASan + UBSan, and LLVM IR generation tested locally. GitHub Actions re-runs these tests.
- Configurable capacity is an **initial allocation** chosen by the caller, *not* an engine hard ceiling or 10,000 wrestlers simultaneously in a match.

## Protected work

Golden Master and accepted CP380 Arcade are unchanged. No Royal Rumble modifications. No source roster original sprites or original animation/collision behaviours altered.

## Remaining engineering work

1. Persistent stable-ID registry and versioned cross-game save/import format.
2. Runtime adapter to native engine wrestlers and true match-active asset streaming.
3. Real federation unlock integration and historical roster rules.
4. Source asset hash verification, cross-game asset bundle deduplication and compatibility policy.
5. Genuine visual/native gameplay and performance tests for appropriate roster slices, not just profile data structures.
6. A roster design review determining the actual cast. The example 500 people / 10,000 profiles are **synthetic test data**, not roster commitments.
