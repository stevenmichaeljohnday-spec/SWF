# CP391 — CAP0 VACANT composite wrestler factory

**Native engineering milestone, not a certified playable character.** All changes remain on draft PR #37; protected Golden Master, CP380 Arcade and Royal Rumble are unchanged.

## Implemented
- `vacant.[ch]` constructs **VACANT** from 12 ROM-verified stock wrestler move maps (`../cap0/stock_1991_hex.h`, CRC32 `d77c3811`); chooses a donor **independently for each of 64 command slots** and copies the selected move byte by value.
- `cap0_vacant_pick` changes individual donor moves; `cap0_vacant_tune` changes stored aggression, grappling and style preferences. The latter are **configuration fields, not native AI integration yet**.
- `cap0_vacant_clone` delegates to the original CAP0 independent-wrestler factory, retains parent provenance and resets visual/collision/animation readiness.
- The donor ledger is checked against the original stock move bytes. `cap0_vacant_audit_moves` identifies distinct move IDs and missing independent sprite-coverage evidence. The release gate **always remains closed** without real sprite mappings, collision and visual certification.
- `test_vacant.c` covers 4,096 independent clones, invalid donor/index rejection, corruption detection, composite moves, independent tunings and the closed production gate.
- `cp391_native_vacant.patch` is a **reversible patch** for separately staged CP390 native source. It adds a **test-only** `--vacant-probe`, and native `eng_ws_move8` comparisons. This is not a player-facing option.

## Verification
- Strict Clang17 C11 optimized tests **PASS**; ASan + UBSan **PASS**; LLVM IR generated **PASS**.
- [GitHub Actions CP391 PASS](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49095132036).
- Staged native engine rebuilt with Clang17, SDL2 headers and libpng **PASS**.
- Native engine compared **63 live input-map positions**, **zero mismatches**. Generated VACANT currently has **36 distinct moves from 12 donors**. Preview CAP0 runtime reads **64/64 command slots** at package ID 100 with stock slot unchanged.
- Native 1,200-frame protected self-test **unchanged**: `74c7ed06cbd31352`.
- Native original **320×240** render byte-for-byte identical to CP390, **zero changed pixels**, PPM SHA256 `0eadc66d566f6075ba4a4a8338c1c7b667b149f18a8bc89bee7020597e44a2f9`.

## Unfinished
VACANT has **not** wrestled a gameplay-certified match. Actual per-move body sprites, victim poses, collision/contact windows, standalone animation/AI and select/render ID assumptions must be integrated, tested in real match conditions and **visually inspected**. No stock wrestler is presented as a completed VACANT sprite.

Run tests:

```sh
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic \
 create-a-pro/cap0/cap0.c create-a-pro/vacant/vacant.c \
 create-a-pro/vacant/test_vacant.c -o /tmp/cp391
/tmp/cp391
```
