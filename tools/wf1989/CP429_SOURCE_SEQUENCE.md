# CP429 — Consecutive original-source capture and audit contract

Baseline: CP428 at a0595b04cfe07321458dfd100a87b543c8fdc62d. Project planning baseline 70% unchanged.

## Implementation
- wf89_source_capture.lua captures consecutive original-game sprite RAM (1024 bytes) and palette RAM (768 bytes) at SWF_CAPTURE_PERIOD=1 by default, frames 335 through 610 by default. It runs ONLY in offline MAME reference and is never a native engine dependency. Source character overrides apply to emulated RAM, not ROM.
- wf89_capture_sequence.py audits exact source RAM file size, paired files, contiguous frame counters and SHA256. A digest proves local file integrity, NOT authentic provenance.
- wf89_packet_sequence.c reads raw big-endian sprite RAM and applies the CP428 ambiguity-safe packet tracker. CSV contains provisional packet tracks, ages, positions, ambiguity and owner_verified=0.
- New Python end-to-end tests use fabricated test RAM (engineering fixtures ONLY). GitHub Actions compiles strict Clang C11, runs ASan/UBSan and Python integration tests, emits LLVM IR and uses independently verified Ghidra 12.2 for decompilation.

## Commands
Run offline original source capture in MAME with this Lua script and a fresh SWF_CAPTURE_DIR, setting SWF_CAPTURE_START, SWF_CAPTURE_END, SWF_CAPTURE_PERIOD, SWF_SCREENSHOT_PERIOD (and optional SWF_FIRST, SWF_SECOND). Screenshot names are managed by emulator and must not be treated as synchronized sprite ownership evidence.

Audit original captured session:

    python3 tools/wf1989/wf89_capture_sequence.py captures/session01 --first 335 --last 610 --period 1 --out captures/session01_audit.json

Read tracked packets with Clang-built diagnostic:

    clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic tools/wf1989/wf89_video.c tools/wf1989/wf89_packet_track.c tools/wf1989/wf89_packet_sequence.c -o /tmp/wf89_packet_sequence
    /tmp/wf89_packet_sequence captures/session01 335 610 1 > captures/session01_packet_continuity.csv

## Boundaries
No original consecutive RAM capture sequence was included in corrected CP426 through CP428. Do not claim that test RAM demonstrates authentic wrestling animation. No ownership attribution, completed portrait, independent combat, collision or real native match has been certified. All 8 Superstars wrestlers require genuine art review, sprite ownership and cross-library native gameplay. Protected original 1991 Golden Master, CP380 master and Royal Rumble remain untouched.
