# AJPW donor extraction — memory-audit development (15 December 2026)

**Scope:** reference-only donor research for the original 1993 Super Famicom All Japan Pro Wrestling title. AJPW remains **0/16 named bodies certified**. Previous anonymous source captures are retained; no identities are inferred.

## What this adds
- `tools/donor_extractors/ajpw_memory_audit.c` validates exact SNES Mesen dump sizes: OAM 544, VRAM 65536, CGRAM 512 bytes. Rejects truncated and appended files.
- Reports onscreen OAM occupancy and raw attribute/palette histograms to guide source-authentic per-wrestler extraction; does not assert that matching OAM attributes identify a wrestler.
- `tools/donor_extractors/test_ajpw_memory_audit.py` uses **synthetic** fixtures to confirm two sample entries, 6 malformed-size rejects, and invalid invocation; never stores ROM content.

## Local verification
Clang 17 strict C11 -O2: PASS; Clang 17 ASan/UBSan: PASS; LLVM IR generated. This is not a Ghidra analysis nor a source-game end-to-end sprite extraction, and cannot certify any new playable character. Ghidra remains optional for HiROM disassembly and verification of graphics/OAM code where needed.

## Repeatable test
```sh
clang -std=c11 -Wall -Wextra -Werror -pedantic -O2 tools/donor_extractors/ajpw_memory_audit.c -o /tmp/ajpw_memory_audit
python3 tools/donor_extractors/test_ajpw_memory_audit.py /tmp/ajpw_memory_audit
clang -std=c11 -O2 -S -emit-llvm tools/donor_extractors/ajpw_memory_audit.c -o /tmp/ajpw_memory_audit.ll
```
For real Mesen dumps: `/tmp/ajpw_memory_audit path/oam.bin path/vram.bin path/cgram.bin`.

## Source provenance and next gate
The CP12 NJPW handover documents the successful 10/10 original OAM/VRAM/CGRAM technique; `tools/donor_extractors/snes_oam_original_pixel_renderer.py` is the existing reference implementation, but the NJPW OBJ offset 0xC000 and attribute 0x60 **must not be presumed valid for AJPW**. Inspect per-character source frames, identify actual OBJ bases, and corroborate wrestler identity using game-selection/HUD evidence. Only then reconstruct source-colour transparent PNG bodies, archive hashes and compare with original captures.

**No gameplay engine modifications. Golden Master, CP380, Royal Rumble and accepted NJPW Treatment B stay untouched.** NJPW CP13 remains closed and awaits incorporation into the next main consolidated archive, not an artificial new mainline checkpoint.
