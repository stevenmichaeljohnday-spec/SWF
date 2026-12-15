# CP483 — RetroMania Source Animation / Geometry Bridge (corrected baseline)
Private source: repaired original RetroMania sheet archive, 25 actors, 128,439 indexed frames. No donor artwork on GitHub. Existing native source-frame resolver and CP478/CP482 crosswalk remain intact.

Implemented:
- Fixed-point nearest-neighbour RGBA geometry, anchored to the source idle center and foot baseline; source palettes and source art unmodified.
- Exact real-source frame ordinal chain verification; frame count truncation rejected.
- Gameplay tick sampling fails closed without authentic duration, explicit native move binding and verified paired art. No invented timing or automatic move-name mapping.
- Actual private-source visual/native C vs independent Python verification: **105 frames across 30 authentic source clips** (Idle / Walk / Run / PunchA / HitStun / KickOutOfPin) for Savage, Hawk, Animal, Smash and Matt Cardona. All native pixels byte-identical to Python proof.
- Native source-only clip gate: **30/30 complete original source ordinal sequences**, **30/30 gameplay routes rejected** pending authentic timing and contact evidence.
- Geometry provenance: five **approved reference dimensions** from original `RetroMania_geometry_review/geometry.csv`, not the later three-row CP482 calibration that disagrees in width. See `cp483_approved_profiles.csv`. Twenty additional ledger profiles remain **provisional**, unconverted and require approval for animation mapping.
- Golden Master CP125, CP380, Royal Rumble and original source sheets remain untouched.

Important: These are verified raster geometry and source ordinal tests, **not** a completed artist treatment, combat timing/paired attacker-victim route, arena or native match integration. Any real visual/gameplay release requires distinct acceptance.
