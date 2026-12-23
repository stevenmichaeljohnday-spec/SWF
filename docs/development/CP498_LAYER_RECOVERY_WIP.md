# CP498 source-backed room and background layer extension (work in progress)

**Status:** reproducible local verification passed; CP498 not yet certified. Protected Golden Master, CP380, and Royal Rumble untouched.

Recovered RetroMania CP482 original data.win SHA256: `f88c892b6554ce27b67d964bc8d2da8b9e9d85d249c61f46620d875571fe4c10`.
CP498 room recovery: 46 ROOM structures, 1,912 instances, 1,302 layers, 1,912 instance-layer memberships, 28 rooms at 1680×720 (NOT necessarily 28 unique playable arenas).

CP498 layer follow-up: original 945 background payloads (40 bytes each) independently compared with source bytes; all 1,302 layer payloads matched source, 52,216 bytes total. 681 distinct nonnegative asset-index candidates, **not yet verified sprite identities**. Remaining types: 312 instance layers, 27 path layers, 14 asset layers, 4 tile layers.

Locally reproduced: strict `clang -std=c11 -O2 -Wall -Wextra -Werror -Wconversion -Wshadow -pedantic` compile, independent C verification `945 / 945 PASS`; `-fsanitize=address,undefined` PASS; LLVM IR generated; Python binary replay PASS.

Local source files: `CP498/recover_rooms.py`, `CP498/decode_layers.py`, `CP498/verify_background.c`, `CP498/background_layer_fields.csv`, `CP498/layers.csv`, `CP498/layer_decode_verification.json`. Full local package: `SWF_CP498_Layer_Recovery_WIP.zip` (not yet mirrored to Drive). The code below is represented by its source file hashes to prevent implying missing remote attachments:
- decode_layers.py SHA256 `196d07b509971eb2eee48b414d7608515c933b7ac9b3748b9cb89e8774b84598`
- verify_background.c SHA256 `c16f23620b8f2cae45b25e5214ba2c41270c120ad0b0d393e7125154db0f6983`

Ghidra: active remote CP477 workflow is available but no fresh Ghidra execution for these CP498 layer fields is certified. The field labels and offsets are provisional, not authoritative GameMaker schema.

Next: decode 14 asset-layer payloads and 4 tile layers, cross-reference background asset candidates against sprite source tables, and verify arena image reconstruction, while continuing RetroMania move metadata and paired animation work. Preserve concurrent Japanese donor development on PR #37.

Mandatory handover registry: https://docs.google.com/document/d/1A8wKQL-G5NDSIgsb8gomTaKDo_aex8X9EP3QXFZ-WGk/edit
Baseline https://drive.google.com/file/d/1JJSN-GSdoLQudIcflXZ7829rapIM610a/view
