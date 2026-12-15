# CP497 — RetroMania donor sprite catalogue

**Purpose:** recover/preserve source sprites, arena candidates, props and authored metadata as a reusable source **library** for Super WrestleFest. No RetroMania engine recreation, no source-name-only playable move authorization.

Original CP488 GameMaker SPRT metadata yields **18,893 source sprite records**; exact CP489 indexed-wrestler source frame mapping contains **15,944** unique sprite sequences in 25 wrestler groups and 128,439 indexed frames. Consequently **2,949** sprites remain outside this *wrestler index*. They are not all confirmed arena assets.

CP497 classifies all 18,893 into an auditable table and emits two discovery indices: all 2,949 other sprite names (ring/arena/entrance/crowd/prop/UI discovery tags) and 15,944 actor-linked source-name move suggestions. Tags are nonexclusive and are **NOT recovered authentic move input/state data, arenas or verified effective playback timing**.

Source metadata integrity and per-sprite frame counts checked against original CP488/489 records **locally** using strict Clang C11, ASan/UBSan, LLVM IR; a Python test validates duplicate IDs/actor mappings, missing source frames and false runtime claims.

Public GitHub contains only this analysis tooling and synthetic fixture tests. The complete actual source-name inventory, evidence reports, source input CSVs and verification checksums are in the **private CP497 Drive checkpoint**. No raw RetroMania artwork, original GameMaker bytecode or proprietary master ZIP in the public repository.

Usage with the user-owned recovered source metadata:

~~~sh
python3 cp497_build_donor_inventory.py --sprites /path/to/CP488_all_18893_original_sprite_speeds.csv --sequences /path/to/CP489_native_catalogue_join.csv --output ./proofs
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic cp497_verify_inventory.c -o cp497_verify_inventory
./cp497_verify_inventory proofs/CP497_all_source_sprite_inventory.csv 18893
python3 test_cp497_inventory.py
~~~

**Remaining donor scope:** ROOM/scene layouts, layer order and transforms, backgrounds/audio beyond SPRT, source-authenticated move command lists and effective image_speed, original art extraction and Stage/Wrestler Factory conversion. Treat every arena/moveset name tag as a candidate until actual native visuals and original source relationships are checked.

Golden Master, CP380 Arcade Master, Royal Rumble and approved source art remain unchanged. Ghidra is reserved for original source code investigation; inspecting our metadata CSV parser ELF would not verify RetroMania gameplay behaviour.
