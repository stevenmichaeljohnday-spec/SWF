# CP430 — source-backed eight-wrestler attribution review queue

**Base:** verified CP429 / commit 9ac8cba6bf4946bd0fc1fd16dba33722be8da314.
**Planning:** 70%; no playable character or native match is certified by this work.

## Delivered

wf89_review_queue.py combines the CP429 capture SHA-256 audit, actual binary sprite/palette RAM pairs, native Clang packet-continuity CSV, and complete eight-person roster review manifest. It independently re-decodes the original Technos five-word RAM layout to verify every packet row, including exact frame coverage, tile, palette bank, chain and coordinates. Invalid/forged records, truncated RAM, missing frames, hash mismatches, duplicate/invalid identifiers and impossible continuity are rejected. The resulting JSON groups packet lifetimes as review tasks, explicitly **without assigning wrestler identities**.

This reduces friction to attribute authentic source animation poses while preserving a hard distinction between provisional source-packet tracking, manual artwork ownership and genuine native gameplay. André retains the giant body class, and his nonexistent selectable/HUD portrait is never invented. All eight review queues remain pending until genuine source capture and animation/portrait review.

## How to use with actual source evidence

1. Capture consecutive sprite and palette RAM with wf89_source_capture.lua in offline MAME reference mode. MAME never becomes an SWF engine dependency.
2. python3 tools/wf1989/wf89_capture_sequence.py /path/to/frames --out /path/to/audit.json
3. Build the CP429 native C packet reader using Clang and run it against the audited frame range, writing /path/to/packets.csv.
4. python3 tools/wf1989/wf89_review_queue.py --capture-root /path/to/frames --capture-audit /path/to/audit.json --native-packets /path/to/packets.csv --roster tools/wf1989/superstars_eight_review_manifest.json --out /path/to/review_queue.json
5. Use source screenshots and genuine character animation for manual grouping, silhouette and palette review. Do not mark these candidate tracks as native-ready. The existing native art compiler and eight-wrestler staged import gates require independently approved real assets.

## Testing and safeguards

Synthetic binary RAM fixtures exercise the engineering contract **only**; they are not presented as authentic Superstars wrestling artwork. Clang strict optimised, ASan/UBSan, LLVM IR, and headless Ghidra binary decompilation run in the dedicated GitHub Actions workflow.

No protected Golden Master, CP380, Royal Rumble or playable engine files are modified. Original graphics/ROM bytes remain outside the GitHub repository. The pipeline cannot claim authentic actor ownership, complete native character integration, authentic SELECT/HUD, collision or gameplay. Source captures and match footage remain required for those milestones.
