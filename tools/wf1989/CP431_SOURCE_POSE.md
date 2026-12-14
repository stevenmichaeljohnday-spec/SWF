# CP431 — authentic-format source-only pose compositor

Base: verified CP430 / GitHub head 89340a8a5b6bfb8beb6d5f9a0b17c1db937a2df4. Planning baseline 70%.

## Working implementation
- Native Clang C11 module wf89_pose_render.c/h uses the corrected original Superstars Technos sprite decoder and xBGR444 palette compositor. It selects only explicitly requested original source sprite-RAM packet indices, preserves packet order, maintains zero-pen transparency, measures original 256x240 alpha bounds, and refuses blank/incomplete input. The C API has atomic failure semantics for pixel buffers.
- wf89_pose_review.py binds the native compositor to CP429's SHA256 frame capture audit and CP430's review queue. It independently revalidates all source sprite/palette pairs, native CSV packet values, the source selection, indexed 16384x16x16 tilebank and hashed source reference screenshot.
- Output is a full source sprite canvas, original-pixel cropped candidate PNG and provenance-rich JSON. The selected candidate wrestler is **NOT certified**, source attribution may be wrong, screenshot provenance remains unverified, overlap may remain. No automatic scaling, AI-generation, animation timing guesses or substitute portraits.
- Eight regression tests use fabricated 1989-format source memory and indexed tiles purely to verify the pipeline, NEVER as proof of recovered wrestlers. Additional Clang C11 unit tests cover pixel colour, transparency, source bounds, multipacket draw, duplicate/disabled/clipped rejection and failure atomicity.
- Clang LLVM IR and Ghidra 12.2 headless decompilation of the compiled source compositor run in a dedicated GitHub workflow.

## Real-source run
Produce CP429 original consecutive RAM captures, CP430 audit+CSV+queue and genuine decoded source tilebank (16,384 x 16 x 16 uint8 npz). Provide a same-frame 256x240 source screenshot with SHA256 and a manually selected packet list:
{"schema":"swf.wf89.cp431.pose-selection.v1","frame":335,"packet_indices":[0],"candidate_wrestler":"Hulk Hogan","reference_screenshot":"source_335.png","reference_screenshot_sha256":"<actual_sha256>","review_note":"Describe observed source screen and packets."}

Compile shared compositor with Clang:
clang -std=c11 -O2 -fPIC -shared -Wall -Wextra -Werror -pedantic tools/wf1989/wf89_video.c tools/wf1989/wf89_pose_render.c -o /tmp/libwf89pose.so

Invoke:
python3 tools/wf1989/wf89_pose_review.py --capture-root CAPTURES --audit audit.json --packets packets.csv --roster tools/wf1989/superstars_eight_review_manifest.json --queue review_queue.json --selection selected_pose.json --tiles original_tiles.npz --native-library /tmp/libwf89pose.so --out source_pose_candidate

## Strict non-claims
Original CP426–CP430 archives lack a complete consecutive source RAM/colour frame series and original tilebank usable by this new pipeline. Current tests are synthetic-format contract tests; no authentic wrestler animation sequence, SELECT/HUD, native playable identity, collision model or genuine mixed-source match is certified by CP431.
Golden Master, CP380 and Royal Rumble remain protected; no main-branch modification. No protected commercial ROM bytes enter GitHub.
