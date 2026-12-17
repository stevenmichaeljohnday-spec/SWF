# CP518 — Approved WCW standing art: native renderer proof
17 December 2026

Parent checkpoint: 60c89464d7cb591780d724c0b86602389ecff1cc.
Source head: 0e761fd5319689a495f312d1e2a894efc5318a51.

Private approved donor: https://drive.google.com/file/d/1OoeXqmC715LMV2Zx5gypBYc7gto7D1st/view . 251889 bytes; SHA256 b00c16593f56e2d8001f2ee589c9acba8b6767462f0b0feea3a095a47743c901. All 12 polished PNGs match the embedded SHA256 manifest. No originals or approved dimensions edited.

Native fixture: tools/cp513/compile_standing.py and standing_test.c. Converts binary-alpha RGBA to native RGB444, up to 15 visible pens plus transparency. Rick Rude and Sting each require one RGB444 colour merged into the nearest retained colour; palette choice is deterministic by frequency and RGB tie-break. All visible silhouettes and approved dimensions preserved. No private pixels or generated standing_private.h committed.

Actual local Clang ASan/UBSan execution (leaks disabled) linked against CP517 native testobj, using its strict eng_ws_base trap. Existing video.c warnings only. Six pairs, each in both facing directions, full 320x240 pixel comparison against converted artwork: 12 frames, 921600 pixels, exit 0. Test log SHA256 bea90e532c859e70811c0c2fd27176f070e53ac8e28e3685452173e2677388fd. Compiler report SHA256 0cf2930f7edb20eefbe67c9859c6cb418a5e6f22463b4e65667eb3b1d6b5c506. Source blob hashes: compile_standing.py f6fbf4bc9a5776b33d0cf5a0fcc6ace413a31313; standing_test.c 44ce2e32fc88c4361143eccb71078f5d97652b1b. GitHub readback matches both.

Reproduction: in scratch copy of CP517 native workspace with its sanitized testobj available, set CPATH to existing SDL2 include and SDL2 parent alias. Run python tools/cp513/compile_standing.py PRIVATE_DONOR/polished PRIVATE_OUTPUT/standing_private.h (Pillow required). Compile standing_test.c and registry.c with clang -O0 -g -fsanitize=address,undefined -Isrc -I<private output> -I<cp513 source> and link all testobj/*.o except src_video.c.o, with -lm -l:libpng16.so.16 -l:libSDL2-2.0.so.0. Execute ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1. Local scratch path /mnt/data/cp516_resume/cp518-art; reverify on restoration.

Scope: standing artwork only; static native sprite emission/rasterization fixture, not full gameplay rendering or selectable roster. Test registry uses provisional dummy combat profiles and sequential fixture IDs, not production identity/geometry bindings. No animation poses substituted; unresolved poses rejected. Next: bind stable identities and source geometry, add source-authenticated animation poses and timing; then validate live contact and paired moves. Golden Master, CP380, Royal Rumble and Tag Gauntlet untouched. No full clean rebuild in this checkpoint.
