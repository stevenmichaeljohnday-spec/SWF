# CP398 — WWE WrestleFest Premium 1.07 binary recovery audit

## Verified from the five 13 December 2026 Drive extraction parts

- All **5 outer ZIP archives** passed CRC verification.
- **1,045** distinct outer archive file paths; no duplicated paths.
- **38** non-empty nested `Sprites/Character/*/wrestler.zip` archives passed ZIP CRC validation.
- Group `00`: 8 original entries. DLC groups `01`–`06`: 5 wrestlers each, **30 DLC entries**.
- **23,339** internal proprietary `.sst` animation frame files; all readable; no unexpected four-byte signature.
- Every wrestler directory includes `avatar.png`, `taunt.png`, and `wrestler.zip`.
- Observed `.sst` signature: `00 74 73 73`; most first-eight-byte prefixes `00 74 73 73 01 00 6d 4b`, three `00 74 73 73 01 00 68 00`.
- All six DLC arena configuration tables and graphics directories are present.

| DLC group | Arena name from original SML | Directory |
|---|---|---|
| 01 | Old Survivor Series Arena | ARENA08 |
| 02 | WrestleMania-27 | ARENA09 |
| 03 | WCW Nitro 1998 | ARENA10 |
| 04 | Old Raw Is War | ARENA11 |
| 05 | Old SmackDown 1998 | ARENA12 |
| 06 | Old SummerSlam 88 | ARENA13 |

### Clang/LLVM verification

`tools/dlc/sst_probe.c` compiles using Clang 17 `-std=c11 -O2 -Wall -Wextra -Werror`.
LLVM IR emitted with `clang -S -emit-llvm`.
**114 samples (three per wrestler)** passed optimized and AddressSanitizer/UndefinedBehaviorSanitizer checks. CI includes synthetic positive and negative header tests.

### Explicit boundaries

- Binary recovery **does not** imply completed rendering, image decoding, combat integration, or user approval of artwork.
- v1.05 has not been compared byte-for-byte; the old archive remains behind the connected Drive download-size limit.
- The original November 1991 art style is the project optic benchmark; all new artwork remains subject to explicit user approval.
- No copyrighted binaries, frames, graphics, or commercial game assets are committed to this public repository.
