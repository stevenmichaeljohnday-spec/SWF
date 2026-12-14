# CP434 - Andre the Giant first original WWF Superstars (1989) native appearance

## Actual source and native engine integration
Source: corrected CP426 authentic Andre pose from the original 1989 sprite compositor. Native dimensions: 49x102 pixels, 15 original opaque palette colours. Original raw RGBA SHA256: 3d3cde1ff5d7d2dbc3db822378bdd9ab70cb8b7b5222e4673699a2edf770072d.

In a separate CP380 scratch tree, the real SDL2 WrestleFest native engine builds a new test slot 20 and loads it as ANDRE THE GIANT; real gameplay captured at 320x240 in the ring. Correct original source sprite pixels are shown, with no generative imagery, retint, rescaling, or hand redrawing. Source palette preserved, including its pale skin tone, pending later review. Native body-class giant.

One genuine compositor defect was caught: initial native template-aligned art-ingest imported 17 tiles but corrupted 3 of 2102 original opaque pixels at tile overlaps. We replaced it with an exact direct native tile cut in cp434_stage_andre.py. It produces 20 individual original source tiles; round-trip from authentic source RGBA through native indexed sheet and pose records back to source RGBA is byte-for-byte equal. Source-faithful and mirrored native pose records are packaged. Local native profile cp434-andre-lab used the existing pack-profile mechanism to build slot 20; native log explicitly confirms the 20-tile sprite pak and correct name. Frame 120 was captured both for Andre (slot 20) and the stock Earthquake base (slot 8) as a differential visual check.

Full native source files/screenshots and generated package are included only in the consolidated local and Google Drive archive; GitHub stores source, tests, CI and documentation, not the proprietary sprite pixels.

## Nonclaims
This is an original 1989 **one-pose** native sprite integration and real render, not a complete playable independent Andre. It uses inherited Earthquake move and AI tables temporarily, and all missing native poses fall back to Earthquake artwork. No donor-specific animation sequences, authentic timing, collision dimensions or victim clips certified. Using these as completed art would be unacceptable. 1989 source art remains at exact original 100%, whereas the separate 2012 assets remain 41%.

Clang 17 on the local full engine, Clang sanitizer tests for the 1989 source renderer, GitHub CI LLVM and Ghidra original-source decoder compilation operate at different verification levels. Ghidra decompiles our compiled source-reference C, not copyrighted original game binaries or the full protected native engine.

Golden Master, CP380 protected archives, Royal Rumble and main branch remain untouched. Overall 70% planning. Next: original Andre 1989 action captures, packet ownership and timing, and independent native moves before certifying roster playability.


## Actual native SELECT PLAYERS validation

The CP434 native mod now includes select/20.png, a 80x80 transparent temporary avatar composed by cropping the verified 49x102 original source sprite without rescaling, recolouring or regenerating any source pixel. This is NOT represented as an authentic original 1989 selection portrait. In the real CP380 scratch native renderer, environment-controlled directional inputs navigated to clone display position 12, where the real screen showed the text ANDRE THE GIANT and his original source-derived selection image. The native log confirmed: 'cs: clone 20 select cell loaded (mods/superstars89_andre/select/20.png)'. Actual 320x240 image: CP434_Andre/andre_select_screen_nav_650.png in the private consolidated checkpoint. Both the in-ring pose and SELECT PLAYERS cell are native render observations and do not imply source animation completeness.
