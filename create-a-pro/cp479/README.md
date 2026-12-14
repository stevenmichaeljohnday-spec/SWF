# CP479 — read-only GameMaker FORM chunk inventory

Source: CP478 GitHub draft PR #37. This isolated C11 module inventories GameMaker FORM resource directories to support authentic RetroMania SPRT/TPAG/TXTR discovery.

**Provenance boundary:** Currently accessible RetroMania Drive data includes independently decoded arena YYTEX pages and game-related OGG samples, but **no genuine data.win was recovered**. The FORM parser tests use **synthetic** source fixtures; presence of SPRT/TPAG/TXTR chunks does not certify any sprite, artist, gameplay or move mapping. It is not a retail executable reverse-engineering claim.

Read-only usage:
```bash
clang -std=c11 -O2 -Wall -Wextra -Werror -pedantic swf479_gm_form.c swf479_probe.c -o /tmp/swf479_probe
/tmp/swf479_probe /path/to/data.win
```

Security: conservative 1-GiB read cap, 4096 maximum chunks, exact FORM length checks, duplicate chunk rejection, checked bounds, atomic rejection (no partially altered output). The parser inventories outer chunk headers but does not interpret version-specific SPRT or TPAG payloads.

After acquiring an authentic resource file, first verify its SHA256 and GameMaker build/version, then check texture-page reference integrity, sprite-frame source rectangles, source frame timing and measured collision/contact points against CP478 and the existing CP448 Universal Move Library. Never make a gameplay-certification claim from a source-file header.

CP125, CP380, Royal Rumble and approved art/presentation unchanged.


## Verified RetroMania Drive inventory (14 Dec 2026)
Full pagination of the supplied game directory returned **212 immediate children**, not merely the first 100 visible through a bounded fetch:
- 198 OGG audio files, 3 YYTEX texture pages, 2 JSON metadata files, 2 INI files, 1 DLL, 1 TXT, 5 folders.
- No `data.win` / GameMaker resource database or game executable among those 212 immediate children; no genuine SPRT/TPAG frame mapping can yet be authenticated.
- Third texture `cage_0.yytex`: SHA256 `2764ae910dace024adacd74f03ebfa3dcd688de3c12da69fea0e657294e47a96`, decoded 512x1024 RGBA, FNV64 `8689979686fe812a` in the independently compiled CP477 native decoder. The decoded texture depicts cage fence/panel artwork. It does not prove playable cage-match logic.
- `texture_group_names.json`: 64 unique string labels, SHA256 `8c933919021d4c6288e89ab11fc054626374a58a7c89a10e21c2699483de35b4`. It contains named groups `MachoMan`, `Ax`, `Smash`, `hawk_sprites`, `animal_sprites`, and other wrestler/arena labels. Group names indicate planned/separate texture allocation but do **not** authenticate a sprite frame or active gameplay.
- `git_build_info.json` SHA256 `9e2557dad0dd8638925f86627dab6778a5486ba38dfc61a8a305135941a422f3`; observed branch `nik-console-dlc` / commit `96ddff08810d8e3ed8cc55660542e873e44d8cf5`. No claim that this commit is accessible on public GitHub.
All original source files remain in the user's own Drive, not the repository.
