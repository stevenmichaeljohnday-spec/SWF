# CP483 — RetroMania Source Animation / Geometry Bridge
References private source archive: repaired RetroMania original animation sheets (25/25 actors, 128,439 indexed frames). Private RGBA/source sheets never enter GitHub.
Clang-built source frame retrieval is carried forward from CP482 and this branch's existing native source resolver.

New:
- Native fixed-point nearest-neighbour actor geometry, anchored to source idle pose actor center and foot baseline; RGBA original art only, zero inferred shading.
- Sorted source animation clip proof through original sprite frame ordinals, rejects truncated frame sequences.
- Gameplay route refuses absent original durations, absent native move ID or absent paired actor art evidence. **No invented native animation timing**.
- Local private-source verification: 63 independent native/Pillow byte-identical frames spanning 18 clips (idle, walk, run, punch, hit reaction, kickout) for Savage, Hawk and Animal.
- CP482 has exactly three measured source-to-CP475 source idle profiles; all other 22 are unchanged; no blanket artist-treatment assignment.
- Original source pages, CP125 Golden Master, CP380 Arcade Master and Royal Rumble untouched.

This is a geometry and source sequence proof **not playable match integration**. Remaining gates: real animation timings, paired attack/victim artwork, move library certified crosswalk, artist treatment acceptance, and visually verified staged match.
