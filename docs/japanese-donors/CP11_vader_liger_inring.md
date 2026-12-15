# CP11 — Vader and Liger in-ring standing bodies, verified

**Two verified, named playable wrestlers recovered in one scripted original-ROM session.**

The exact 1993 New Japan ROM was navigated via Mesen 2 Lua controller injection. The source character-select screen showed Big Van Vader. The live match HUD then displayed **VADER vs LIGER**. Mesen Sprite Viewer exposed both assembled original-colour sprites in a standing pose in the same frame.

| Wrestler | Native in-ring PNG | Preferred body-only PNG | Notes |
|---|---|---|---|
| Big Van Vader | 50×87 RGBA | `NJPW_Big_Van_Vader_in_ring_standing_BODY_ONLY.png` | Entrance armour preserved as a separate 50×89 PNG. 189 original floor-shadow pixels removed only in body-only version. |
| Jushin Thunder Liger | 50×73 RGBA | `NJPW_Jushin_Thunder_Liger_in_ring_standing_BODY_ONLY.png` | 177 original floor-shadow pixels removed only in body-only version. |

Each body otherwise consists only of native original-game pixels, downsampled exactly from Mesen's 2× sprite viewer with nearest-neighbour and a transparent gray viewer background. The original assembled sprite-plane screenshot, named selection screenshot, match screenshot, full-alpha original exports and checksum manifests accompany the local CP11 archive.

**Clang/libpng checks passed 5/5:** native entrance plus two original shadowed standing bodies and their two clean body-only variants. Neither wrestler is a speculative visual identification.

The roster tracker now marks **Scott Norton, Big Van Vader and Jushin Thunder Liger** as 3 positively named extracted wrestlers out of the 26 across both Japanese titles; other unassigned artwork stays provisional and is not double-counted.

Reproduction scripts:
- `tools/donor_extractors/mesen_njpw_vader_inring.lua` selects Vader and halts at in-ring frame.
- `tools/donor_extractors/mesen_njpw_vader_liger_inring.py` exports the authentic body pixels and optional shadow-free versions.

No Golden Master, CP380 Arcade Master, Royal Rumble or main native engine code modified.
