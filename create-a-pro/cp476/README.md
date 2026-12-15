# CP476: source-neutral animation geometry foundation

This module transforms geometry of variable-size animation frames using the **approved wrestler-specific X and Y ratios**. It does NOT create or alter pixel artwork, assume a source format, or claim complete animation or gameplay integration.

Input ratios use the authoritative CP475 `approved_geometry/geometry.csv` (38 WrestleFest 2012 wrestlers). Preserve CP475 approved standing PNGs, including corrected Edge, Del Rio and Cody, as immutable references. For actual animation frames derive original frame dimensions and original artist-authored landmarks from the verified high-resolution source; apply `swf476_transform` to each frame. Do not force every frame to the idle width or height. A successful geometry calculation does not grant visual/gameplay certification.

Local verification on 14 Dec 2026: Clang -std=c11 -Wall -Wextra -Werror -O2 PASS; Clang ASan+UBSan PASS; 38 CP475 profiles PASS; LLVM IR emitted. These tests use synthetic frame landmarks and **do not** demonstrate native in-ring rendering, true RetroMania sprite extraction, 2012 paired animation ownership or gameplay.

RetroMania discovery: user-supplied folder URL was truncated; full Google Drive folder ID `1sA2FdKfPMBMPnHAnFYQoy8gdMqWFwuHN` is accessible. Listing includes per-wrestler King's Cup announcement OGG assets. Image/animation package formats have NOT been determined. Ghidra executable is not currently installed in the local environment; no Ghidra analysis claimed. Keep RetroMania external to GitHub until source/licensing and conversion gates are independently reviewed.

Test: `clang -std=c11 -Wall -Wextra -Werror -O2 swf476_geometry.c test_swf476.c -o test_geometry && ./test_geometry ../../approved_geometry/geometry.csv` (adjust CSV path).

CP125, CP380, Royal Rumble, approved presentation/audio/geometry: untouched. PR #37 draft / no merge.
