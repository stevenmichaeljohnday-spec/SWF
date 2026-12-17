# CP517 — Independent geometry first pass (17 December 2026)

Development parent: 7cb50ffb90583bbe31585f6889615b0cab71da8c
Geometry source head: c1985e44c96a9bee3bf6140020a4cc153e5a9cab

Implemented profile-driven arcade contact box scaling in independent native singles. Reference calibration is reach 36, radius 8, height 1800 mm; limits reach 1–64, radius 1–32, height 1000–2500 mm. These are provisional game-engine calibration choices, not real-world conversions. Weight is retained as metadata, not used for damage. Legacy stock boxes and gates are preserved. No engine object layout change. No production art or protected assets modified.

Actual local execution: copied the verified live tree into /mnt/data/cp516_resume/cp517-geometry/native, compiled changed modules and relinked with the existing sanitized objects. Clang ASan/UBSan enabled, leak checking disabled. Rebuilt stock using the normal package object, compared 1200-frame stdout to baseline (identical digest 74c7ed06cbd31352). Recompiled strict package lookup trap, checked source syntax with warnings as errors, linked and executed all three independent live scenarios: 1200 frames each, both identity markers visible every frame, same damage and reaction counts as CP516. Geometry scaling symmetry and bounds assertions and invalid binding rejection passed. Native geometry.patch dry-run against prior live source passed. Full clean rebuild of updated script and separate mixed-size live-contact validation not yet performed.

Six source files read back from GitHub and matched the local tested Git blob hashes:
- actor.h: c07d1d87fdbb05ebc79eee205eabb8a6b43aa914
- geometry.h: 96afb65231825bb92f4de7f0d1294f25412a81f0
- geometry.patch: 46b5dd63b90e6d5136c1a9176b19dc737a4cb32b
- live.c: f5495ec6e4c2941362a3f717f8c13db972d4efcb
- live_test.c: 6b6649f63136b0a4e46c7146a23a8cebd0ed24b6
- test-live.sh: c1895591f28816ae30fbe21770b065fad968d51f

Next: integrate approved production sprites, validate varied wrestler dimensions against actual art and contact, then paired animation/moveset support. Preserve accepted Rumble and Tag Gauntlet. No Google Drive private assets changed.
