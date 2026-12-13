# CP413 Native 38-Wrestler Art Import

38 independent 2012 wrestler art packages are now prepared for the native 1991 engine in an isolated profile, with 88 41%-scale historical native pose maps per actor: 3,344 first-pass poses.

- Slots 44–75 hold 32 characters; six unused lower expansion slots 33–38 hold the last six. Reserved class-template slots 39–43 remain untouched.
- Native --art-ingest succeeds on all 38; native --pack-profile builds all 38 package modules.
- 19 actual headless 320x240 native match frames, one for each pair of imported characters, passed module loading and visual machine gates; 19 screenshots and native output logs are preserved in the private CP413 consolidation.
- A palette-bank allocator bug was found and fixed: the existing engine scanned the first 32 clone bank reservations, despite 64 available slots. The source patch in this directory changes that bound to ENG_WS_EXT_MAX - ENG_WS_MAX. A high-slot 44 vs 71 match exposed this as a palette collision; the corrected native match displays two independent palettes.
- Existing 1,200-frame stock baseline remains 74c7ed06cbd31352 before and after the patch. The original rumble.c source was compared byte-for-byte to the protected Golden Master and is identical.
- Clang native compilation and LLVM IR were generated; synthetic Clang AddressSanitizer and UndefinedBehaviorSanitizer palette test passed.
- None of these 38 is certified for independent gameplay: art packages retain explicit temporary clone_of:0 stock combat fallback, and only the first 88 native pose codes are covered. Mechanical mapping/contacts/actual animation tests remain outstanding.
- Ghidra was not installed locally. Original commercial sprite packages and source animation tables remain private, not in GitHub.

Apply the patch to a scratch CP409 native engine source tree by running patch -p1 from the scratch workspace root (containing native/src/sprite.c). Do not modify protected original archives. The CP413 consolidated ZIP contains the authentic art files, packer output, executable, replay manifest, and original native match evidence.
