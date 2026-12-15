# CP438 — WrestleFest 2012, dual emulator and ARM reverse-engineering track

14 December 2026. Source-only research; commercial binaries excluded from GitHub.

## Proven blocker and suggested fix

The original WrestleFest Premium 1.05 executable is a fat ARMv6/ARMv7 Mach-O targeting iOS 5.0. On touchHLE v0.3.0 the application begins ARM guest execution but stops at `__Unwind_SjLj_Register`. LLVM verified the app directly imports libstdc++, libstdc++ depends on libgcc, and the provided libgcc exports the exact ARM SjLj functions. touchHLE upstream environment.rs loaded the application's *direct* dylibs but not transitive guest Mach-O dependencies. The bounded dependency-closure patch queues those library dependencies and skips a self-dependency cycle in the library initialisation graph. The patch does NOT replace exception functions with no-op stubs; the guest's genuine ARM library would handle them.

The candidate must first compile in GitHub Actions, and then be privately tested against the original 2012 executable. Do not claim a runnable 2012 match yet. The emulator also lacks MapKit and broad iOS 5 framework coverage and logs incomplete `__cxa_atexit` handling.

## Independent static reconstruction

`audit_macho.py` runs locally with LLVM `llvm-objdump` on user-owned Mach-O and supplied bundled libraries, produces SHA-256, imported symbols, exported functions, and dependency graph. `VerifyCP438WrestleFest2012.java` is a Ghidra script for local headless static analysis and decompilation of up to 12 original guest ARM functions, with output file and explicit success marker. **Until Ghidra is run against the original binary, only LLVM symbol recovery is verified; the Ghidra script is not proof of an actual Ghidra result.**

Actual local LLVM report: original binary SHA-256 `1b3b46ef49d60342771a501b593985096ef7e7b9de719ed981ce0d3d1e5ed876`, libstdc++ SHA-256 `22bb45b80a1e590ca6f2e0bd07581084ac56b347b0c6005b05ca5551ef27142a`, libgcc SHA-256 `d758fbf1ac952532955d62866bd02df55315c0599f64bdd978ff941fccbdcf83`.

No modifications to Golden Master, CP380 Arcade Master, or Royal Rumble. No gameplay certification, no completion percentage increased.
