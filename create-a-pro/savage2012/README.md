# CP400 Savage: native frame-index bridge (WIP)

Recovered original 2012 Randy Savage donor: 608 unique SST frames, ZIP SHA-256 `acfa9dd515af66e732eb13cb6382843d5ce18a19fa91104d9f53caa2cec9991b`.

**Implemented:** a verifiable source-filename/geometry catalog of **54 genuine frames** in **11 explicitly identified tracks** (generic animation IDs 0/1/2/3/4/23/28/41/54/55 and local entrance track 10000). Metadata generated from the recovered original SST source and checked locally under Clang C11 optimized + ASan/UBSan; LLVM IR emitted. Exact original geometry scaling is **41/100** with nearest half-up positive dimension rounding. All 608 source frame metadata are preserved in the private checkpoint audit.

**No made-up timing:** the 2012 source's 269 general animation IDs do not establish per-frame tick values in the recovered CSV; runtime calls the next-frame function explicitly. This is a staging bridge, not a movement/collision implementation, release gate, or complete native-engine binding. No Macho Man/Macho King costume or in-ring pass has been certified.

The local checkpoint contains an original-pixel **native C pose contact sheet** (nine authentic frames at 41%) for visual inspection. That standalone pose renderer is **not native-match evidence**; ring, HUD, contacts, reactions, animation durations and transitions remain blocking.

Commercial files (*.sst), decoded sprites, donor archives and images stay outside this public branch. Restore source privately to run the full asset-aware audit. Do **not** alter Golden Master, CP380 or Royal Rumble. Existing CAP0, independent performer/config IDs, sparse package storage and geometry systems remain authoritative. Branch remains draft and unmerged.
