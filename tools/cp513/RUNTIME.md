# CP513 runtime recovery, 17 December 2026

Use the verified CP512 native directory as the control. Copy only native/build
PAKs from the private Golden Master into an isolated runtime directory.
Keep all archives and packages outside Git. Verify the master first.

    echo 'c7d97fe2d3478663f8b060c6b555d36a71f49f92e210f3fc5a12776f299064cc  golden.zip' | sha256sum -c -
    unzip -q golden.zip 'native/build/*.pak' -d runtime

Build the control and a separate working copy as in README.md. Apply
motion.patch with patch -p1 in the working copy after sprite.patch, rebuild,
then run each executable from runtime/native with --selftest --frames 1200.
Use ASAN_OPTIONS=detect_leaks=0 and UBSAN_OPTIONS=halt_on_error=1 for the
working copy. Compare stdout byte-for-byte with native/baseline.txt.

The control reproduced 74c7ed06cbd31352 with UBSan recovery enabled and
reported negative shifts at motion.c lines 78, 80, 165 and 166. The working
copy uses multiplication for those fixed-point conversions and the adjacent
vertical velocity expression. It reproduced the same digest under strict
UBSan and ASan. The earlier README's missing-data blocker is resolved.
Loading twelve packages does not establish every roster matchup.

CP400, 402, 403, 406 and 407 Savage archives matched Drive SHA-256 metadata.
CP407 explicitly leaves in-ring visual identity unverified. Do not promote
these historical experiments to accepted art. The five late CP513 stages,
combat reproduction, full visual checks and project history remain pending.
