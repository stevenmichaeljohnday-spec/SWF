# CP460 — Authentic WWF Superstars gameplay-source capture and recovery

Date: 14 December 2026. Baseline: CP459. Overall project completion remains 70%.
Branch: `cp381-create-a-pro`, draft PR #37. **Never modify** Golden Master, CP380 Arcade Master, Royal Rumble.

## Verified source recovery
- Recovered the exact **14-chip** original Basic Fun WWF Superstars ROM ZIP from user-supplied firmware SquashFS `/wwe17/games/wwfsstaru7.zip`, **1,513,321 bytes**, SHA-256 `93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6`. Archive CRC for all 14 files passes. The CP453 exact hash is restored, not a newly fabricated ROM.
- Basic Fun differs from canonical MAME US revision 7 in **11 of 14** chip CRCs; MAME emits checksum warnings. This means the correct **Basic Fun** ZIP is authenticated, not the public canonical MAME ROM.
- Also recovered original proprietary `/wwe17/wwe17` ARM32 EABI game executable, **46,987,840 bytes**, SHA-256 `94a1ae7db7918b44bb76f87a9c33d6307f43ce49eab39568f3805043548644b2` for future Ghidra research. These private binary bytes are **not committed** to GitHub.

## Original MAME 0.242 captures
- Persistent 84MB user-provided MAME dependency archive restored the emulator. The Basic Fun Superstars ROM executes; authenticated visual attract-mode footage depicts Hulk Hogan wrestling.
- **New CP460 critical fix:** MAME 0.242 allocates the palette memory share at 4096 bytes; existing CP455 Lua wrongly asserted 768 bytes. Fix accepts full 4096-byte backing and reads the first 384 x 16-bit palette words to preserve the exact 768-byte logical capture. CP455 Lua mock updated. GitHub commits `f60db6f331c13ff01eccde7b82d09d8682024184` and `f029108acb190f55c57ed72ab2d814b86785a27b`.
- Executed original MAME with the read-only CP455 capture script, capturing 600 consecutive in-ring **attract-mode** frames after 900 startup frames; emulator **exit code 0**, 600 sprite RAM buffers (1024 bytes each), 600 palette RAM buffers (768 bytes each), exact source ZIP SHA locked, timestamps 15,684,608–26,112,000 µs, 225 changing-sprite transitions, all 600 with enabled sprite RAM records. CP457 integrity verifier **PASS**.
- Independent native C sprite assembler, genuine six-chip 0x200000-byte graphics region and captured palette generated real composited original source sprites for six selected frames. Screenshots and contact sheets were visually inspected against real AVI frames. **Not** an approved SWF native in-match render or wrestler-specific pose map.

## Independent native engine and CI
- CP459 independent C11 move router and eight synthetic wrestler pathways: Clang O2, ASan+UBSan, LLVM IR **PASS** locally. Provenance/visual assertions do not themselves certify gameplay art.
- CP451, CP452, CP455 CI repairs committed; latest CI run status requires new readback. GitHub previously completed all 64 queued jobs on the former head, three failed before repairs.
- Ghidra 12.2 + Java 25 remote CI workflow created, **not locally available**; remote execution and reverse-engineering success require actual job verification.

## Preservation
- Full **private** CP460 consolidated ZIP contains original ROM, recovered ARM ELF, exact 600 paired genuine RAM snapshots, source and original visual comparison contact sheets, CP457 audit, native source/LLVM and CP459 source delta. **Keep private**, do not push proprietary game ROM/ELF to public GitHub or public CI artifacts.
- `SWF_MAME_Runtime_Master.zip` remains independently preserved from earlier restoration, 84 MB. New CP460 archive does not need to duplicate MAME.
- Approved historical geometry, Treatment D, WrestleFest 2012 Savage-based 41% initial scale remain; RetroMania art standard pending.
- Still awaiting reviewed player-specific pose ownership, full sequence timing, Hogan's nine outstanding Treatment D palette colours, native gameplay rendering, collision/contact certification, and new independent character release approval.
- No protected master modified; no Royal Rumble modification. Overall completion remains **70%**.
