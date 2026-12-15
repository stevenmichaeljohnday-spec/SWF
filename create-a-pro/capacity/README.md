# CP409 - Native 76-slot capacity milestone (WIP)

This is a functional native engine change rather than another isolated metadata checkpoint. The compressed CP409_Native_Expanded_Roster.patch.gz is the reversible seven-file patch against the PRIVATE CP408 engine. Apply only to a CLEAN ISOLATED CP408 engine stage, from the directory containing native/, by decompressing with gzip -cd and piping to patch -p1. Never patch protected originals.

Gzip SHA256: 9c4d7dbcf9d4fdc41fcfb19c725fbfe25f953c7816fe70b0c2bfcf1de8e4a399
Decompressed SHA256: a09925dd2cd6bbca2b24295968e0c69c137b84ea27dd2156406417128d2d95a7

### Concrete engineering changes

The engine's virtual sprite row domains for match, entrance, continuation and title were relocated to four disjoint 64-slot domains. The fixed 32-entry bank was expanded to 64 without relocating original wrestler class IDs 39..43. The new 44..75 image area uses isolated sparse storage starting at 0xEC000, with the highest tested image tile at 0x1A6000. The hardware sprite record now retains eight high tile-address bits instead of truncating the high word to a nibble. Character selection and pack/art tools were adapted to this address scheme.

### Actual native verification on private source

- Clang native engine rebuilt; 1200-frame digest remains 74c7ed06cbd31352.
- Native capacity probe registered slots 44 and 75 and verified independent match/entrance sprite rows, high tile banks and 21-bit rasterisation: 224 pixels changed.
- Native ring screenshot shows slots 44 and 75 using test stock-art fallback; NOT Randy Savage.
- Original stock gameplay screenshot vs CP408: zero changed pixels at 240 frames.
- Clang ASan/UBSan instrumented modified native source and passed capacity probe plus original selftest; LLVM IR emitted.
- The isolated CPU sole-survivor Royal Rumble probe fails in BOTH CP408 and CP409 with the SAME result native=0 FAIL result=0000; not a new regression or a pass. Rumble files and mechanics were untouched.

### Strict limitations

The new extension ceiling is 76 slots, not unbounded. Engine slot registration now passes in native games, but many additional gameplay tables still use a stock clone_of fallback; Savage is NOT an authentic independent playable performer yet. Private 2012 artwork is not in GitHub. The Golden Master, CP380 Arcade and Royal Rumble are protected. Public CI validates the patch checksums and metadata layout only; full native test evidence is in the private consolidated checkpoint. PR #37 remains draft and unmerged.
