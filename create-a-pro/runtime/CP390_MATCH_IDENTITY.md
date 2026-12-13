# CP390 — Invisible CAP0 match-identity decoupling

**Status:** engine-level match-initialization hook verified in an isolated native build, not a finished newly playable wrestler. Protected Golden Master, accepted CP380 and frozen Royal Rumble were not modified.

## Identity architecture

- Permanent wrestler identity is a **64-bit ID** and never an engine array index.
- Historical CAP0 configuration is a distinct **32-bit configuration ID**.
- Physical native package ID is a distinct **nonnegative, signed-int-compatible** runtime lookup ID, including IDs over legacy 44.
- The existing **12 active match-object indexes** are unrelated to roster size. They are actor positions, not the number of available wrestlers.
- A caller-owned match session explicitly assigns actors. When detached or a particular actor is not bound, resolution returns its *exact original wrestler ID*.
- A generation-stamped ticket prevents an old unbind handle replacing a new actor assignment.
- Collision checks prohibit different configurations from pointing to the same mutable package, and also prevent the same configuration from ambiguously mapping to different performers/packages.
- The session has no knowledge of wrestler visuals, gimmick choice, UI or cameras. No player-facing UI was added.

## Actual native integration

`cp390_native_identity.patch` is a reversible patch against the **CP389 staged native source**, not the untouched Golden Master. It modifies:
1. `native/src/core.c`: a single opt-in ID resolution call immediately before assigning each `eng_obj.wrestler` in `eng_init_picks`.
2. `native/src/main.c`: a test-only `--cap0-identity-probe` command.
3. `native/Makefile`: link the new match-identity C source.
4. `native/src/cap0_identity_probe.c`: native integration proof using `eng_init` and actual `.pak` lookup.

The probe uses a **synthetic copy of stock wrestler 03's package as `100.pak`**. Stable performer ID `0x100000007`, config `8502` and package ID `100` are independent. The engine's real `eng_init` assigns package ID 100 to actor slot 0. After detaching, the stock actors are `0,2,1,3`, exactly as before.

**Important:** The synthetic package has no registered clone base. Native code prints a warning and uses ROM base 0 for its missing lookup tables. This is a known **temporary legacy compatibility fallback**. It is not a valid wrestler's animation/AI/physics certification. Never present the high-ID probe as new wrestler gameplay.

## Verification evidence (Clang 17)

- Strict C11 optimized standalone actor tests: **PASS**
- ASan + UBSan: **PASS**
- LLVM IR generated: **PASS**
- 10,000 repeated actor changes: **PASS**
- Alias/mismatch/stale handle rejection: **PASS**
- Native `--cap0-identity-probe` through real `eng_init`: **PASS**
- Native `--cap0-probe` from CP388: **PASS**
- Native `--pkg-dynamic-probe` from CP389: **PASS**
- Native selftest: `selftest: 1200 frames digest 74c7ed06cbd31352`, exact protected Golden Master **PASS**
- Native 320×240 intro PPM SHA256: `0eadc66d566f6075ba4a4a8338c1c7b667b149f18a8bc89bee7020597e44a2f9`, pixel-identical to CP389 **PASS**
- GitHub Actions: C11/LLVM/sanitizers **PASS**. The full native engine rebuild runs locally because the protected engine source is not committed to GitHub.

## What's deliberately not claimed

- **Not** yet unlimited native match rendering. The engine still contains legacy ID assumptions in character select, sprite banks, composition, animations and related paths.
- No CAP0 wrestler has passed rendered game combat, hitbox/contact, genuine gimmick-select or independent animated-moveset certification.
- Native active actor count remains **12** for the stock battle royale (separate from roster capacity).
- No player-facing character selection, camera or arena changes have been introduced.
- The `--cap0-identity-probe` harness bypasses normal roster availability and must not be exposed to users.

## Next: CP391

Audit all remaining `ENG_WS_EXT_MAX` checks, introduce a typed active-wrestler resolver at relevant runtime call sites, migrate animation/render/selection paths incrementally, and verify authentic visual gameplay for original roster before enabling new configurations in player-facing modes.

**Reapplication:** put the CP390 `create-a-pro` sources beside the CP389 staged `native` tree, then apply `patch -p1 < create-a-pro/runtime/cp390_native_identity.patch` from the common root. Use `patch -p1 --dry-run` first. Recompile with Clang and native SDL2/libpng dependencies.
