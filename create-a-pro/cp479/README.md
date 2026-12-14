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
