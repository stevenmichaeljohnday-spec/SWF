# CP437 original-game reference runtime results

2026-12-14. Protected Golden Master, Arcade Master and Royal Rumble remain untouched.

WWF Superstars 1989: MAME 0.289 AppImage executes an independently recovered, privately stored 14-member WWF Superstars wwfsstaru7 ROM archive from the user-supplied Basic Fun firmware. ZIP SHA256 93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6; all 14 ZIP CRCs valid. MAME detects 11 mismatched CRCs against the canonical arcade set, so this is not byte-certified original ROM. A 42-second genuine match recording shows wrestler selection, in-ring grapples and attacks; keyboard input delivered through XTest.

RetroMania: Wine 11.23 and Xvfb run the user's x64 GameMaker executable and data, navigate menus, select characters, and render an active match with ring, referee and wrestlers. Source completeness limitation: 11 split archive parts contain only 123 of 958 manifest entries. The original Translations/English.txt was missing and an empty non-original temporary file was used only in scratch to bypass the startup exception. Some sounds are missing. Do not certify this incomplete diagnostic configuration as full original source fidelity.

WrestleFest Premium 2012: touchHLE v0.3.0 under Wine reads original 1.05 iOS ARMv6/ARMv7 app requiring iOS 5.0, begins ARM guest CPU execution, then stops on unimplemented __Unwind_SjLj_Register in libstdc++.6.dylib. No 2012 gameplay certification.

C11 XTest event sender built using strict Clang and LLVM IR; Xvfb smoke-test verified. Run run_superstars_reference.sh under an isolated X display with MAME_APPIMAGE, SWF_ROM_DIR, SWF_REF_OUTPUT and SWF_X11_KEY environment variables. No commercial game assets, ROM, IPA, game executables, screenshots or footage committed to GitHub. Detailed private evidence and short genuine footage are in the consolidated CP437 Drive checkpoint. Ghidra reserved for 2012 guest-code investigation when a compatible runtime path is selected.
