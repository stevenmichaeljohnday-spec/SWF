# CP415 native presentation patch bridge

The full native source and reproducible patch are retained in the CP415 consolidated ZIP (SHA-256 `72bec8bfd3c863fb9d5251d7a7f96db2b100b8a8e2ed90cfb06023c9ad918ff7`).

Native touched source files:
- `native/src/hud.c`: 4 active HUD seat caches indexed by actor slot; 24×24 faces sourced from each wrestler's individual `select/NN.png`, palette bank installed on the HUD video layer.
- `native/src/charselect.c`: expand artwork cache to extended actor capacity and read independently editable ten-character labels `select/NN.txt`.

Tested against CP414 scratch engine. The patch is part of the checkpoint artifact, not a command to modify Golden Master or CP380. Full game uses the real `WF2012` package profile `{"mods":["cp4132012","cp415portraits"]}`.

The current CP415 archive also includes the 38 actual converted image assets and the native binary with genuine screenshot evidence. GitHub stores source-neutral tooling and CI, not the user-supplied original game artwork.
