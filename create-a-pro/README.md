# CP381 — Create-A-Pro

Separate development branch based on accepted CP380 Arcade; Golden Master protected.

- Clang 17 rebuilt the existing native engine from its archived sources.
- 1,200-frame engine selftest PASS, digest `74c7ed06cbd31352`.
- Evidence-derived 64-byte generic move map uses the most frequently observed assignment at every input slot across 12 original wrestlers; tie = lowest move ID.
- LLVM Clang AddressSanitizer/UndefinedBehaviorSanitizer C test PASS.
- 2012 Savage donor: 269 animations, 1,093 sprite references, 189 native pose mapping keys. Only 11 exact-label candidate move mappings; 0 verified motion/paired-victim parity.
- Physical calibration: 12 arcade movement-speed and idle-pose composition records; 1990 billed height/weight and visually measured sprite dimensions still awaiting source verification.
- Basic Fun image requires separate filesystem extraction.

**This research does not change playable characters, original movesets, signed-off Arcade, audio or Royal Rumble.** Native paired animation, appearance, identity and collision tests are mandatory before any new wrestler acceptance.

Local deliverable: `CP381_Create_A_Pro_Development.zip` with original Python generators, complete slot provenance, tests, donor correspondence and baseline JSON.
