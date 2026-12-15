# CP459 — native independent action routing and CI recovery
14 December 2026. Overall project completion held at 70%. PR #37 remains draft/unmerged.

## Delivered
- `cp459_verified_move_router.[ch]` implements performer/config/package-specific action dispatch using the CP448 move event library. No implicit stock-action fallback.
- A verified event must be explicitly mapped, with attacker/victim art, source provenance and geometry reviewer assertions. These booleans are **not** automatic source certification.
- Copy-owned playback advances one native frame per tick and produces contact exactly once.
- Eight synthetic independent wrestler test identities pass optimized Clang, ASan/UBSan and LLVM IR generation locally.
- `tools/runtime/run_cp459_local.sh` provides a repeatable compiler check.
- Ghidra 12.2 with JDK 25 remote verification workflow added; it downloads the official release and checks SHA-256 before running headless on a compiled ELF. **Execution unverified until CI reports success.**
- CP451 duplicate-versus-capacity return semantics repaired and test updated, CP452 runner installs libpng-dev, CP455 Lua test path fixed. These three corrections are **not yet CI-certified**.

## Observed CI problem resolution
At commit `fad7b77e7cf9dec8245036e02e44b3a6505bb661`, 64 Actions runs completed (0 queued), three had failures (CP451, CP452, CP455). Latest PR commits trigger another broad set of workflows due to pull_request path filters matching cumulative PR changes; latest statuses must be read before claiming all tests green.

## ROM / MAME / Ghidra
Local MAME 0.242 restored and can return version through preserved `SWF_MAME_Runtime_Master.zip`. Basic Fun IMAGEWTY contains 14 Superstars ROM record headers, 11 independently CRC authenticated. Other 3 fail size/CRC/DEFLATE checks. No exact valid 14-chip ZIP in this session. No genuine new gameplay sprite/palette RAM captures, Hogan nine-color resolution or verified animation pose/timing. Java 21 present locally; Java 25 and Ghidra 12.2 not installed locally. Remote workflow is an attempted route, not a successful analysis yet.

## Protection and acceptance
Golden Master, CP380 Arcade Master and Royal Rumble untouched. New router tests use synthetic action/character fixtures; no new native gameplay visual certification or release approval is claimed. Keep Treatment D, historic geometry and WrestleFest 2012 Savage-based 41% starting scale; RetroMania treatment remains pending. No progress percentage change.
