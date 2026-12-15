# CP438 — recovered WrestleFest Premium 2012 ARMv7 function map

Original user-supplied binary SHA256 `1b3b46ef49d60342771a501b593985096ef7e7b9de719ed981ce0d3d1e5ed876`. LLVM Mach-O static inspection shows **3,508 unique text-function symbol addresses**, including **137 class/namespace scopes**. This inventory is only symbol recovery: code has **not** been decompiled in Ghidra yet. Addresses below are Mach-O ARMv7 virtual addresses, not source line numbers.

| Native subsystem | Function | ARMv7 address |
|---|---|---|
| Wrestler configuration | `CWrestler::LoadTableData()` | `0x0000CA3C` |
| Sprite loading | `CWrestler::LoadSpriteData(char const*)` | `0x0000BED0` |
| Paired wrestler positioning | `CWrestler::GetBodyPos(CActor*, CActor*)` | `0x0000D194` |
| Player state entry | `CWrestler::StateOnEnterPlayer(CActor*, unsigned int)` | `0x0000D4AC` |
| Player state tick | `CWrestler::StateTickPlayer(float, CActor*)` | `0x0000FC58` |
| Wrestler state tick | `CWrestler::StateTick(float)` | `0x00019194` |
| Move contact | `CWrestler::GetAttackPosition(unsigned short)` | `0x0001A49C` |
| Movement | `HandleWalk(float, CActor*, unsigned char, float, unsigned int, unsigned int)` | `0x000176E8` |
| Ropes | `BounceRope(CActor*, unsigned char)` | `0x000180E4` |
| Grapple state | `GrappleIdleState::onTick(float)` | `0x0001F310` |
| Attack state | `AttackState::onTick(float)` | `0x0001F5E0` |
| Victim state | `BeAttackedState::onTick(float)` | `0x0001FBF8` |
| Held state | `BeHeldState::onTick(float)` | `0x00020608` |
| Ground attacks | `OnGroundAttackState::onTick(float)` | `0x00020174` |
| Pin legality | `IsPinOK(CActor*)` | `0x0000ECDC` |
| Being pinned | `HandleBePinned(float, CActor*)` | `0x000188C8` |
| Kickout result | `CWrestler::GetKickOutResult(int)` | `0x00019F54` |
| Kickout count | `CWrestler::GetKickOutResultCount()` | `0x00019FFC` |
| Damage | `GetDamageValue(unsigned short)` | `0x0000B54C` |
| Energy damage | `CActor::SetEnergyDamage(float)` | `0x0001A8A4` |
| Energy recovery | `AutoReplyEnergy(float, CActor*, float)` | `0x00018FC4` |
| CPU AI | `tyCAIController::onTick(float)` | `0x000219CC` |
| Built-in editor symbol | `CSpriteEditor::onTick(float)` | `0x00027490` |
| Built-in debug symbol | `CDebugMenu::onTick(float)` | `0x00025C0C` |

Prioritise Ghidra static decompilation of table loading, per-player state, paired-body placement, grapple, victim, kickout and damage. Do not claim that the sprite editor/debug menu can be accessed in the retail game merely because symbol names are present. The native SWF engine and protected Golden Master/CP380/Rumble are unchanged.

**Second parallel avenue:** touchHLE transitive guest-library loader fix on commit `234fc6a8a8f7a8c37f197169123b4652a45971e8`; pinned official touchHLE source commit `ca1de89c578e79746f33c1332e28efd106c334ba`. Its first CI failed on missing upstream submodules; checkout corrected in `a9fa59ae34f143e67b77ca81fc509710fe9d4eda`. Runtime compatibility remains unverified until successful emulator build and private original-game test.
