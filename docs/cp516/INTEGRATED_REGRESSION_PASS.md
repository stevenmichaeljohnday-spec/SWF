# CP516 integrated native regression — 17 December 2026

Frozen implementation: 087d745228f0aa8813960385428d265aef054e92.
Prior handover: 856efbe2c38abc7d42a637b480829548ac7859a3.

## Execution
Restored CP512 native source and existing private runtime packs; two disposable native source copies. Existing SDL2 2.30.12 headers and system SDL2 runtime reused without downloading. Clang 17.0.0; ASan and UBSan enabled, UBSan halt_on_error=1, ASan detect_leaks=0. CPATH set to the existing SDL2 include directory and its SDL2 parent alias. All 17 implementation, patch and test files were materialised and their Git blob hashes matched the frozen commit. Registry tree: sprite, motion and admission patches applied. Live tree: fresh CP512 source, all four patches applied by the original test-live.sh. Original scripts unchanged.

## Registry runner — exit 0
```
PASS 1024 synthetic records, duplicate, capacity and invalid record rejection
PASS 36 team layouts, 11 free-for-all sizes, transactional rejection
PASS native team and Rumble entry reject independent handles before substitution
PASS stable roster keys after reversing registry order
PASS 13 synthetic entrants, 6 active limit, 12 ordered eliminations
PASS 20 synthetic entrants, 12 active limit, 19 ordered eliminations
PASS 30 synthetic entrants, 6 active limit, 29 ordered eliminations
PASS 40 synthetic entrants, 12 active limit, 39 ordered eliminations
PASS 50 synthetic entrants, 5 active limit, 49 ordered eliminations
PASS 1024 synthetic entrants, 12 active limit, 1023 ordered eliminations
PASS eng_sprite_emit -> draw_sprites handles 44 and 1067, no eng_ws_base calls
PASS unknown pose cleared buffered output
```
Registry log SHA-256: e5c9d99ac392f9b1c94242aeff59dc9fe7eb6924e42fe1827a349b7eabd8dcd7.

## Native live runner — exit 0
Stock self-test output exactly matches baseline.txt:
```
selftest: 1200 frames digest 74c7ed06cbd31352
```
All three live runs passed, with two independent synthetic identity colors visible on every frame and strict eng_ws_base trap enabled.
```
seat=0 person=1 strike_frames=999 reaction_frames=0 damage_taken=0 poses=1200 hp=150
seat=2 person=2 strike_frames=53 reaction_frames=680 damage_taken=18 poses=1200 hp=132
PASS 1200 native updates, both colors on 1200 frames
seat=2 person=1 strike_frames=999 reaction_frames=0 damage_taken=0 poses=1200 hp=150
seat=0 person=2 strike_frames=53 reaction_frames=680 damage_taken=18 poses=1200 hp=132
PASS 1200 native updates, both colors on 1200 frames
seat=2 person=1 strike_frames=120 reaction_frames=570 damage_taken=30 poses=1200 hp=120
seat=0 person=2 strike_frames=725 reaction_frames=0 damage_taken=0 poses=1200 hp=150
PASS 1200 native updates, both colors on 1200 frames
```
Live log SHA-256: eea187b031fa623d6475ddeff63a4c340c0cf7ab0d23a43a693cacf5d60a206b.
Both runners emitted existing compiler warnings; registry fixture logged an unloaded body palette table and the expected missing-pose and admission rejection messages. No sanitizer abort. Leak checking disabled.

## Local recovery and next development
Local evidence (session-specific): /mnt/data/cp516_resume/{registry-full.log,registry-full.exit,live-full.log,live-full.exit}; source at cp516-source/; patched live source at verified-live/; private runtime at restored/native/. These paths must be reverified in a new runtime. No protected archive, accepted gameplay build, or private asset uploaded to GitHub.

Integrated registry/render and independent strike-only combat regression gates are closed for the frozen source. This is not final roster or gameplay acceptance: synthetic tiles, limited independent singles strike policy, no paired grapples, full movesets, victory, mixed-roster regression or authenticated production art demonstrated by these runners. Preserve accepted Rumble and tag gauntlet. Resume geometry, approved sprite integration and paired animation/moveset development on the independent wrestler branch; do not repeat the completed integrated regression remediation as a standalone workstream.
