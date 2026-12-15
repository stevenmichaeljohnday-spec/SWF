# CP11 — Big Van Vader authentic in-ring donor sprite

**Recovered and verified from the original 1993 NJPW Super Famicom ROM.**

- Source: `Shin Nihon Pro Wrestling - Chou Senshi in Tokyo Dome - Fantastic Story (Japan).sfc`.
- Verified identity: 5th portrait in top character-selection row, **Big Van Vader**; in-match HUD displays **VADER vs LIGER**.
- Assembled sprite: native **50×87 RGBA**, standing pose without entrance armour, original colour palette.
- Preferred Wrestler Factory asset: `NJPW_Big_Van_Vader_in_ring_standing_BODY_ONLY.png`.
- Alternate unmodified foreground: `NJPW_Big_Van_Vader_in_ring_standing_native.png` (original flat game floor shadow retained).
- Entrance asset preserved separately: `NJPW_Big_Van_Vader_ENTRANCE_ARMOUR_original.png`, 50×89.
- Shadow-free treatment removes only **189 pixels of RGB (41,41,41)** belonging to the floor shadow; no artwork is redrawn.
- Original source screen, game-selection screenshot, full 256×224 Sprite Viewer plane, SHA-256 manifest and Clang/libpng audit are packaged in CP11.
- Clang/libpng validation: **3/3 pass**, 8-bit original-resolution RGBA, transparent background, no partially transparent or opaque viewer-grey pixels.

Reproduction: run `tools/donor_extractors/mesen_njpw_vader_inring.lua` with a fresh ROM in Mesen 2.1.1; open Debug > Sprite Viewer at the paused in-ring frame, and isolate Vader's body from the 256×224 sprite layer. No game binaries or protected Super WrestleFest builds are modified.

This closes Vader's **in-ring** roster-body requirement. Entrance armour is retained as an additional presentation asset.
