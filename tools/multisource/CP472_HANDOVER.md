# CP472 — genuine native grapple telemetry and provenance-gated contact audit

**14 December 2026 | Parent CP471 | Overall progress 76% unchanged**

## What genuinely advanced

1. Built CP472's roster-neutral `cp472_landmark_audit.[ch]` on top of immutable CP448 original WWF profiles and the CP468 individual 41%-stage wrestler calibration. It maps two independent source-defined attacker/victim contact landmarks with the same calibrated transforms used for their poses. Returns pixel separation and independently declared evidence gates for source foot, source grip, measured native floor placement, authenticated pair identity and reviewer-set tolerance.
2. Built `cp472_native_trace.[ch]`, a **read-only**, opt-in native C observer recording actor screen hotspot (not feet), 16.16 world position, camera, grounded/landed state flag, animation selector/frame, move/reaction IDs and partner linkage. Excludes Royal Rumble from trace writes. It does not alter `eng_state`.
3. Created reversible `cp472_native_trace.patch` for the **isolated** actual CP125 native `main.c`, calling the observer after `eng_update`/existing frame trace only when `SWF472_NATIVE_TRACE_CSV` is explicitly configured. This is a development-only observation hook.
4. Executed the full isolated CP125 native engine, rebuilt with **Clang 17 GNU C11** and original user-provided SDL2 headers, plus CP471 source-art capture and CP472 observer. New independent modules compile separately with strict C11 `-O2 -Wall -Wextra -Werror -pedantic`.
5. Real native engine `--selftest --frames 1200` **PASS**, expected digest unchanged: `74c7ed06cbd31352`. Frame-180 native ring PPM **byte-identical** to CP471/Golden Master: SHA256 `d8411ab285149f3ed1563b9be0de2b021c8aba35ac721cd3a5f543473679b10e`.
6. Actual native 420-frame scripted run collected **1,680 records** (4 slots × 420). The separate 420-frame controlled throw script also captured 1,680 records and **351 consecutive mutual partner frames**, frames 70–420, where slot 0 reported partner 2 and slot 2 reported partner 0. This is native stock simulation telemetry, **not genuine imported 2012 Savage paired combat**.
7. Local strict Clang, ASan+UBSan, LLVM IR emission, native telemetry tests and geometry/timeline unit tests **PASS**. Ghidra 12.2 remote workflow verifies **compiled fixture structure only**, not a complete proprietary native executable. Its status must be read from GitHub Actions separately; never claim a remote PASS before it finishes.

## Certification distinction

The original native `sx/sy` are **projected actor hotspots, not a measured foot pixel**. Original actor `landed` is a gameplay motion flag, not proof of visual shoe-to-ring contact. CP472 therefore requires separate reviewed source foot/grip coordinates and measured native floor/contact references before its geometry auditor marks spatial evidence as sufficient. The test suite uses explicit **synthetic landmarks** to validate these gates; test results do not assert real grapple/impact alignment. The geometry auditor is incapable of enabling damage or certifying playability even if all evidence flags are supplied. Source-native timing correspondence, authentic paired WrestleFest 2012 frame mapping, impact, recovery, collision and character-specific move dispatch remain outstanding.

## Reproduction

- No protected build is modified. Extract the user's CP125 archive **into a new, independent directory** and retain CP471's staged source capture files.
- Copy `cp472_native_trace.[ch]` one directory above `native/`, apply `patch -p1 < cp472_native_trace.patch`, and link `cp472_native_trace.c` into the full Clang engine build. Full CP125 engine requires GNU C11 for legacy `typeof` and appropriate SDL2 header paths.
- Execute `SWF472_NATIVE_TRACE_CSV=/tmp/swf472.csv ./wfengine --headless --no-front --frames 420 --drive throw --shot /tmp/swf472.ppm`.
- Evaluate with independent `cp472_landmark_audit.c` and real reviewed foot/grip data, not the CP471 manual `X_SHIFT`/`FOOT_DY` diagnostic offsets.
- GitHub CI uses an explicitly named minimal `cp472_trace_fixture/engine.h` to keep proprietary/native source out of GitHub. The full native build/trace was performed **locally against the actual user-supplied original engine**, not by CI with a fixture.
- Source pixels are not pushed to GitHub. The consolidated Drive checkpoint contains CP471 parent archive and local evidence.

## Protections and next gate

Protected Golden Master CP125, Arcade Master CP380, all 12 approved WWF original wrestler geometry entries, 41%-stage source artwork and Royal Rumble **unchanged**. Main branch not merged.

**CP473:** derive first reviewed genuine source 2012 paired pose/contact landmarks and compare against observed native grapple frames, including correct depth order, foot/surface placement and animation event timing, using real native visuals. Do not certify playability before actual in-ring paired animation evidence.
