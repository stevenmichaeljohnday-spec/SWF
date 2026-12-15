# CP438 — Original WrestleFest 2012 .sml table names

**Evidence source:** static printable strings in the supplied WrestleFest Premium 1.05 ARMv7 Mach-O (SHA256 `1b3b46ef49d60342771a501b593985096ef7e7b9de719ed981ce0d3d1e5ed876`). These are **filename references, not recovered table contents**.

49 unique .sml filename patterns are present. The core wrestling and game-system ones include:

```
StateTable.sml
WrestleStyleList.sml
SuperStarWSTable.sml
WrestlerAT.sml
wrestlerData.sml
AllSuperStarTable.sml
AllSuperStarTableDLC0%d.sml
ClotheslineWSTable.sml
RamWSTable.sml
ForceWSTable.sml
ForceWSJumpTable.sml
SubmissionWSTable.sml
HitTargetWSTable.sml
SpringboardWSTable.sml
TurnbuckleWSTable.sml
TagAttackWSTable.sml
RushForceWSTable.sml
AirborneTable.sml
FallAwayTable.sml
ButtonCountTable.sml
CommonDamageInfo.sml
CommonVariableInfo.sml
WS_EFXListTable.sml
EFXTable.sml
CommonEFXListTable.sml
```

Other filenames include `AllArenaTable.sml`, `AllEntranceSceneTable.sml`, `EntranceInfo.sml`, `animLayer.sml`, `RefereeAT.sml`, `LanguageTable_iOS.sml`, `BaseInfo.sml`, `InGameTable.sml`, `MainFolderData.sml`, `VersionInfo.sml`, `SFXTable.sml`, `ParticleTable.sml`, `crowd_instance.sml` through `crowd_instance5.sml`, `crowd_sprite_offset.sml`, `itemData.sml`, `AnnouncerAT.sml`, `announcerData.sml`, `ItemAT.sml`, `refData.sml`.

The ARMv7 function `CWrestler::LoadTableData()` at `0xCA3C` makes genuine calls to `LoadWrestleStyleTable()`, `LoadFWSTable()`, `LoadEFXTable()`, and overloaded `CTableHandler::Load(...)`. This establishes a structured source-table architecture and supplies targeted Ghidra decompilation candidates.

**Next:** investigate the table-file schema, pointer fields, per-wrestler entry ID relationships and animation references; make a source-neutral compatible format for the native Wrestler Factory. Do not claim runtime compatibility, authentic table values, or any complete move library from filename strings alone.
