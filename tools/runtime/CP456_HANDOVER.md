# Super WrestleFest CP456 — runtime restoration engineering delta
Date: 14 December 2026
Baseline: CP455, overall 70% provisional.

## Proven facts from this pass
- Current local system is Debian 13, running Clang 17. The supplied MAME 0.242 executable was extracted read-only from the user's `.deb` into `/tmp/swf-mame`.
- Actual `ldd` reveals seven unresolved libraries: `libpugixml.so.1`, `libjpeg.so.8`, `liblua5.3.so.0`, `libFLAC.so.8`, `libutf8proc.so.2`, `libportmidi.so.0`, `libSDL2_ttf-2.0.so.0`. MAME gameplay has NOT started.
- Recovered CP453 Basic Fun Superstars ROM SHA-256 exactly matches `93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6`. This is a Basic Fun variant and is not canonical MAME US revision 7 (11/14 chip CRC differences previously documented).
- Ghidra 12.2 requires JDK 25, contrary to the earlier CP456 workflow which incorrectly installed JDK 21. Upstream documentation: https://github.com/NationalSecurityAgency/ghidra/blob/master/GhidraDocs/GettingStarted.md .
- Local environment has Java 21 but no installed Ghidra executable. Package-host DNS resolution fails; a real local Ghidra or MAME repair could NOT be completed.

## Changes published to GitHub PR #37 (draft, unmerged)
- `.github/workflows/cp456-runtime-bundle.yml` corrected to JDK 25, pinned Ghidra 12.2 official ZIP SHA-256 `2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67`, independently installs Debian Bookworm MAME and bundles its runtime libraries and data. Includes headless Ghidra smoke test and MAME `wwfsstaru7` driver test.
- `tools/runtime/cp456_preflight.py` reproduces the local MAME dependency report, exact ROM digest, Java major, compiler existence, and ROM capture readiness in machine-readable JSON. It neither patches dependencies nor claims real gameplay.
- `tools/runtime/test_cp456_preflight.py` provides four regression scenarios for source integrity, fail-closed missing tools, library detection and Java 21 gate, all passed locally.
- `.github/workflows/cp456-preflight.yml` adds Python regression and Clang LLVM IR smoke validation without private ROMs.
- `tools/runtime/CP456_RUNTIME_DIAGNOSIS.json` stores precise evidence from the actual user's supplied MAME and recovered ROM.

## Verification / boundaries
- Python unittest 4/4 PASS locally. Correct ROM SHA verified; seven actual missing MAME dependencies identified. Clang 17 available, `clang -emit-llvm` supported from previous checkpoints. GitHub Actions runs for CP456 were QUEUED when last checked; do not infer successful remote runtime provision.
- This is **not** an authentic Superstars gameplay capture; 0 authenticated frames. The independent CAP0 1989 wrestler slots and Treatment D proofs are intact.
- Golden Master CP125, CP380 Arcade Master and Royal Rumble unmodified. Ghidra absent. No native gameplay certification. Project completion still 70%.

## Next gate before CP456 signoff
1. Successful GitHub MAME provisioning and artifact verification; test `-listxml` and actual user Basic Fun source ROM startup (do not assume clone compatibility because 11 chip CRCs differ).
2. Successful Ghidra 12.2 Java 25 headless test; preserve official ZIP and checksum.
3. Capture real `wwfsstaru7` gameplay sprite RAM (1024 bytes) and palette backing memory (768 bytes) per actual frame using CP455 Lua; validate against rendered footage and runtime ROM identity.
4. Recover verified source animation identities/timestamps; then Treatment D and Wrestler Factory native registration.
