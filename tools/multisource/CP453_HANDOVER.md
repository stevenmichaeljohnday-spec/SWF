# CP453 — WWF Superstars firmware-source ROM and graphics recovery
Date: 14 December 2026
Baseline: CP452 Superstars Consolidated; overall progress 70% provisional.

## What was actually completed
- Recovered all 1,690 filesystem entries from the user's supplied Basic Fun WWE Ultra 17 firmware SquashFS v4/XZ root filesystem. A reproducible, SHA-locked, read-only extractor was created; the protected masters were never touched.
- Recovered `/wwe17/games/wwfsstaru7.zip` (1,513,321 bytes; SHA256 `93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6`), containing 14 CRC-correct ROM chips. This is a *Basic Fun firmware variant*, not confirmed byte-identical to the canonical MAME `wwfsstaru7` set.
- Source variant evidence: comparing all 14 chip CRCs against public MAME `technos/wwfsstar.cpp` US revision 7 declarations finds **3 matches, 11 differences**, including all 6 sprite graphics chips. The distinction is preserved explicitly in the raw-art manifest. Do not claim original unmodified ROM compatibility.
- Recovered original region bytes from six actual sprite graphics chips (2,097,152 bytes; SHA256 `c516904612075c2560fc497145968dd5f5951acba51341f96471f2c63a753bec`). Clang C11 decoder implements MAME's genuine 16×16 4-bit palette-index split-plane layout. This decodes **16,384 distinct tile IDs** (16,271 non-zero). All eight indexed atlas pages are retained privately, rendered with grayscale diagnostic colours only. **This is not 16,384 composed sprite frames.**
- Recovered `/wwe17/wwe17`, a statically linked 32-bit ARM Linux EABI5 game executable (46,987,840 bytes; SHA256 `94a1ae7db7918b44bb76f87a9c33d6307f43ce49eab39568f3805043548644b2`) for future static/realtime observation of sprite assembly and animation scheduling.
- Nine unmapped colours in Hogan's original 44×87 source artwork remain *unapproved*. Added pixel-exact colour audit and inspection image. The source and approved D output were not modified; no guessed replacements were accepted.
- All eight existing CAP0 Superstars candidate identity/configuration registrations remain intact. No new wrestler gets full animation coverage or independent game certification from a raw graphics decode.

## Test results
- Local strict Clang 17 C11 optimized and ASan/UBSan tests PASS.
- LLVM IR emitted for source decoder.
- Independent Python test matched 261 C-decoded sprite tiles byte-for-byte; 261/261 PASS.
- Full firmware -> SquashFS -> ROM ZIP -> 14 source chips recovery, checksum and CRC integrity PASS. End-to-end extracted ROM ZIP byte-identical to first recovery.
- The 1,690-entry filesystem walk and direct original source CRC checks PASS.
- Synthetic ROM hash mismatch and output-overwrite prevention tests PASS.
- No runtime animation schedule, pose assembly, historical character palettes, native gameplay or in-match visual certification performed. A raw tile atlas is a laboratory view only.

## Ghidra reconnection attempt
- Ghidra 12.2 latest official release confirmed at `https://github.com/NationalSecurityAgency/ghidra/releases/tag/Ghidra_12.2_build` (asset: `ghidra_12.2_PUBLIC_20261016.zip`). Java 21 and LLVM/Clang 17 available locally.
- No Ghidra executable or connected Ghidra tool is present; attempts to access the official ZIP from the current container fail DNS resolution of github.com. Ghidra is **NOT reconnected**. No decompilation claimed.
- `ghidra_reconnect.sh` and `SWF_CP453_BasicFunAudit.java` are prepared for a compatible Ghidra installation. Headless import inspection is future work and must not be counted passed.
- MAME's public `technos/wwfsstar.cpp` graphics layout—not reverse-engineered conjecture—was the documented basis for raw tile decode.

## Preservation
- No change to protected CP125 Golden Master, CP380 Arcade Master, Royal Rumble or native game-match source.
- No copyrighted/firmware ROM bytes uploaded to public GitHub. GitHub contains only code, non-binary metadata, test harnesses and docs. Raw ROM and executable remain in the private Drive checkpoint.
- `PR #37` remains draft and unmerged.

## Next CP454 priority
1. Reconstruct sprite tile assembly records and actual animation frame references/timing from authenticated US revision 7 Basic Fun executable and/or M68000 program flow. Validate against real rendered game playback before asserting combat moves.
2. Identify recovered tile ranges and frame groups for all eight candidate identities without assigning names based on artwork guesses.
3. Extend Treatment D to full verified source animations, preserving actor-specific historical geometry and reviewed palette ranges, then stage independent assets into CAP0 with missing coverage gated.
4. Actual in-match native visual validation after source animation, collision and impact data become authenticated. Royal Rumble remains frozen.
