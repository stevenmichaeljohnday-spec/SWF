# Super WrestleFest — Aseprite integration WIP (CP511)

## Scope
First external Aseprite v1.3.18.7 tooling integration. Not an engine change, not a completed Bulldog move animation, and not a finished new checkpoint. Does not modify original WrestleFest, CP125, CP380, Royal Rumble, approved Bulldog master, or donor libraries. No Aseprite source, Skia, or compiled binaries are redistributed by this bundle.

## Inputs / provenance
- Original user Google Drive Aseprite 1.3.18.7 source: `https://drive.google.com/file/d/1OgH8Jc4u9jRz7Inakwatw6ccrzQ9HMhy/view`, SHA256 51942914c0d714a840e9e4c69a88e5455b83c15c32005f811263773fda620618.
- Matching Skia-Linux-Release-x64.zip: `https://drive.google.com/file/d/11za89FidORq6m4UVOWuaq_QvhpHJrf8o/view`, SHA256 a327e89b244f24cecaa34eb37544bae00d447b96c583d26ed29d6a3ad2e8a8b8.
- Approved Bulldog V4 52x94 RGBA SHA256 7c79c368cb2ff22d7703169baa61deb94ebbe9149bdb963dc6bf39f9fad68a83.
- Skia expected `m124-08a5439a6b` from bundled `laf/misc/skia-tag.txt`.

## Building
Aseprite official package `INSTALL.md` requires Clang/CMake/Ninja plus Linux development packages. On Debian/Ubuntu use `sudo apt-get install -y g++ clang cmake ninja-build unzip libx11-dev libxcursor-dev libxi-dev libxrandr-dev libgl1-mesa-dev libfontconfig1-dev` (plus any extra linker dependencies required by your distro). This environment has runtime X11 libraries but lacks some **development headers**, so the local CMake configuration fails at `Xcursor library not found`. The source and Skia archives are valid; **no Aseprite executable has been produced locally**.

With development prerequisites: `./build_local.sh` extracts the two official ZIPs into isolated working directory and attempts a Clang/Ninja build. It must be run under the terms of the original Aseprite EULA. No executable may be redistributed with Super WrestleFest.

## Workflow after successful build
`./run_master_smoke.sh` opens the approved master, saves an editable `.aseprite` project and a roundtrip PNG, exports a one-frame PNG sheet and JSON metadata, then runs a Python pixel-wise audit of both outputs against the master. It must fail if any pixel changes. No auto-conversion of donor artwork or finished Bulldog animations is claimed.

The source-code example uses Lua and CLI parameters supported by the checked v1.3.18.7 source; it **has not yet been executed in Aseprite**, because the executable is not compiled. `check_roundtrip.py` was unit-tested against synthetic positive and deliberately altered negative images.

## Creative architecture
Aseprite is an **external art editor**. Our Wrestler Factory remains responsible for wrestler identity, poses, frame timings and origin references. Aseprite is responsible for interactive pixel editing, timeline/layers and exporting sprites/metadata. Native gameplay binding is a separate pending stage. No secondary in-game sprite editor, no colour ceiling, no modification of the original game masters.

## Evidence / limits as at 2026-12-16
- Verified both archives with ZIP `testzip()` and SHA256; Skia contains `out/Release-x64/libskia.a`.
- Tested exact source against installed Clang 17/CMake/Ninja configuration. Blocked by missing `libxcursor-dev` headers in this sandbox (not missing or corrupt Skia). Debian package repositories not accessible in this sandbox.
- Validated the pixel contract against a pixel-perfect synthetic roundtrip and deliberate one-pixel mutation. The negative case correctly fails.
- A GitHub-hosted workflow attempts the actual source build with complete system development dependencies and runs the real approved master through Aseprite CLI; the workflow's actual CI result must be checked before claiming success. This workflow does not upload or distribute Aseprite's executable.
