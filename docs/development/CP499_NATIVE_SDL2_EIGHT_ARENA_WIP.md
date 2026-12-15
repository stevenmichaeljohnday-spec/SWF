# Super WrestleFest — CP499 native arena donor engineering extension

**Status: CP499 continues WIP, not final visual approval and not native gameplay integration.**

## Resource inventory

- Canonical GitHub development PR: https://github.com/stevenmichaeljohnday-spec/SWF/pull/37 ; branch `cp381-create-a-pro`. Check head and CI before concurrent edits.
- CP498 verified source registry archive: https://drive.google.com/file/d/1rXAQwoQrK5YXhFDYyO_OQ8uWtJByn4fs/view ; also nested in this package.
- CP499 earlier preliminary archive: https://drive.google.com/file/d/1BLinrfE_KTtvkA1yfyU6F8qALagbcnE_/view
- CP482 original RetroMania source master: https://drive.google.com/drive/folders/1TuYAATwQDgZ7Y5Zh7dwDQxL5uSzPp_4Q
- Mandatory project handover registry: https://docs.google.com/document/d/1A8wKQL-G5NDSIgsb8gomTaKDo_aex8X9EP3QXFZ-WGk/edit

## Source-backed native output

Eight arena static scenes (all 1680 x 720), **443 source sprite records rendered**, from 8 independent per-scene sprite packets. Native C CPU compositor outputs were compared byte-for-byte against independently generated PIL source composites; **each of eight rooms had zero differing pixels** (1,209,600 pixels per scene). bWo 50; RetroPalooza 55; School 37; Beach Wrestling Figure 61; Beach Stomp 61; Blitz Pro Beach 61; TMG 61; Retro World Expo 57. Original source asset references absent for TMG `12762` and Retro World Expo `17505`: these TWO are skipped in *both* comparators and remain unresolved donor references. No original gameplay live-output equivalence claimed.

Strict Clang C11/LLVM IR, SDL2 dummy video driver presentation, ASAN+UBSAN pass, self-contained alpha/clipping/malformed-packet fixtures pass. Headless GitHub Ghidra CI definition included; a fresh CP499 Ghidra run must pass before claiming CI certification. Native artifact is **standalone proof of architecture**, not yet linked into Super WrestleFest's live scene layer or gameplay engine.

## How to reproduce

Extract this ZIP and CP482 beside `CP499` / `CP498`; restore CP482 `private/data.win` and 98 texture donors from the original CP482 source master. Install Clang, SDL2 2.30.12 headers and libSDL2. From the original CP499/native directory:

`SDL2_INC=/path/to/SDL2/include SDL_LIB=-lSDL2 CP482_SOURCE=/path/to/CP482 bash ./run_tests.sh`

Without CP482, unset CP482_SOURCE to run the independent native tests only. All 8 source scene packets and PNG composite references are included, so the C binary can be rebuilt and all 8 `*.swf499` packets replayed without CP482. See `native/NATIVE_INTEGRATION_README.md` for exact commands and limitations.

## Project protections

Original Golden Master CP125, CP380 Arcade Master and Royal Rumble unchanged. Nothing is promoted to full native engine without feature gating, authoritative donor runtime visibility evidence, and visual acceptance. Do not copy this donor artistic treatment onto Golden Master without explicit approval. Ghidra verifies native ELF structure, not accuracy of third-party donor game behaviour. No phase percentage changes are inferred from source record counts.

## Next milestone

CP499 next acceptance: donor visibility states and native runtime insertion, cross-room layout transitions and original layer depth under real actor movement. CP500 should only be issued for independently verified feature-complete milestone, not administrative packaging.

## Mirrored artifact and independent readback (15 December 2026)
- Google Drive CP499 eight-scene native source package: https://drive.google.com/file/d/1HjoPmLfFiuthiCEYlAiBv2xChP0UDnom/view
- Archive: `SWF_CP499_Native_SDL2_Eight_Arena_Source_Pixel_WIP.zip`, SHA-256 `5ea13fbf646b22f002278abae7e2d896c73946a5a46258be51b993d0a3561636`, 15,583,431 bytes.
- Original Google Drive upload was downloaded again and matched byte-for-byte by SHA256. ZIP integrity test passed. Source package includes 8 native depth-ordered RGBA sprite packets, manifest SHA256 records, eight source preview composites, and Clang/SDL2/LLVM/Ghidra implementation/test sources.
- GitHub native SDL2/LLVM/Ghidra workflow: https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49533142538 . Run was queued when this record was written; **do not represent it as a passed Ghidra certification until checks and raw logs confirm it**.
- Native local pixel equivalence: 8 × 1,209,600 pixels = 9,676,800 tested pixels, 0 differing against CP499 **source-compositor** reference. Two nonexternal atlas references unresolved (TMG sprite 12762, Retro World Expo sprite 17505), so actual donor runtime equivalence remains unknown.
