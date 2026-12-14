# CP455 — Original Superstars frame-capture infrastructure
Date: 14 December 2026. Baseline CP454; project completion held at 70% provisional.

## Implemented (real engineering)
- `cp455_mame_capture.lua`: read-only MAME Lua 0.242-style per-frame snapshot collector for 68000 `0x100000` 1024-byte sprite RAM and **backing** `:palette` share 768 bytes (write-only `0x140000` bus address cannot be trusted for reads). Direct source-derived emulation timestamp and captured original order. Optional skip of initial screens. No writes to emulated memory or input automation. Rejects wrong driver, missing memory share, existing manifest, and pre-existing output frames.
- `cp455_run_mame_capture.sh`: local private launcher pins original recovered Basic Fun archive SHA256 `93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6`, uses existing installed MAME, prevents overwrite, supports optional manual screen navigation before capture. Does not download or distribute ROMs.
- `cp455_validate_capture.py`: strict full source-frame format, count, timestamp order, original 1024+768-byte lengths, SHA256 fingerprints, and fail-closed output. Does not certify claims by merely reading manifest.
- `cp455_frame_delta.[ch]`: fully tested Clang/LLVM C11 exact-frame change engine for 102 original 10-byte records, 384 original two-byte palette entries, sprite enable changes, and 4 trailing RAM bytes; no invented moves, sprite identities, or state-machine inference.
- `cp455_summarise_capture.py`: bridge into Clang source-delta diagnostics, preserves true capture timestamps and changed record identities, does not assign wrestler IDs.
- `cp455_render_capture.py`: optional native C compositor from the same recovered graphics ROM and frame-specific, *actual* palette memory, using the existing CP454 sprite assembly layout. Requires explicit selection of unknown screen-flip orientation. Pixel output is not by itself wrestler-pose or gameplay certification.
- Synthetic testing uses the actual native Lua 5.4 VM, Clang C11 and the user's real recovered graphics ROM with **synthetic RAM**; this is unambiguously labelled as fixture-only.

## Test results
- Local Clang 17 -O2 -Wall -Wextra -Werror -pedantic **PASS**.
- Clang ASan+UBSan **PASS**.
- LLVM IR generated **PASS**.
- Lua 5.4 VM fixture capture -> validator **PASS** (3 synthetic test frames, 1024+768 bytes per frame).
- Capture validator six corruption scenarios **REJECTED**.
- Native C frame comparisons 102 records, 384 palette entries, enable transitions and padding **PASS**.
- Native source ROM + synthetic frame RAM + captured-format palette RGB compositor **PASS** (4-frame proof, real ROM pixels, NOT real gameplay).
- GitHub Actions workflow committed; remote run must be separately checked.

## Material limitation and next step
The supplied Ubuntu MAME 0.242 binary has **seven unresolved runtime shared libraries** in this container (see `logs/mame_missing_dependencies.txt`). No authentic live WWF Superstars gameplay frames were captured here. This checkpoint is functional **instrumentation**, not original game frame recovery. Missing ROM CPU compatibility, real gameplay input, original palette-share access, and actual MAME callback behavior must be verified using a runnable MAME instance.

Ghidra itself is not installed or connected. The CP453 headless Ghidra analysis setup remains available; no Ghidra execution or full 68000 state-machine reconstruction is claimed.

## Next CP456
Execute the capture with a working emulator and user-verified Basic Fun ROM; capture actual active WWF Superstars matches with per-frame emulated sprite and palette data; compare resulting artwork to gameplay images to establish character-specific sprite record groupings and frame timing. Apply Treatment D only when source actor identities and pose sequences are visually authenticated. Preserve independent Wrestler Factory IDs and historical geometry.

## Protected
Golden Master CP125, CP380 Arcade Master and Royal Rumble unchanged. No original native game source edited. PR #37 stays draft/unmerged. Overall 70% provisional.
