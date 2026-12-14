# CP466 — Authenticated 2012 source-paired frame preview (14 December 2026)

Parent CP465 GitHub PR #37 head `4f306e67a0d1de26eb18ecc3e4243b0d308cf0e8`. Overall project status **76%**, unchanged pending in-match gameplay outcomes. This checkpoint extends independent **native preview infrastructure** without changing live gameplay.

## Native integration completed
- New C11 `swf466_preview_pair` connects the real existing CP463/CP465 canonical wrestler catalogue and authenticated CP464 source-package SHA256 records to the *existing CP443 source animation runtime* (`wf_sa_pair_at`), returning a matched attacker/victim source frame for an explicitly requested original 2012 clip and sample ordinal.
- Looks up actual 2012 original source actor labels, verifies exact master identity and CP465 registration, checks source archive SHA256 against the catalogue, excludes the 30 unreviewed source identities, rejects placeholder frames and external source opponent tokens, and preserves output unchanged on failure. No stock-actor fallback, no copied move mechanics.
- `swf466_pair_preview` is deliberately incapable of emitting damage, contact, or verified native gameplay timing: all three fields are forced to zero. Paired sample artwork includes source sprite identifiers, source-facing, original spatial offsets and earlier approved 41% geometry **from existing CP443 source code**, not a newly generated pose. The caller must separately load an authenticated source animation bank and stage source sprites; there is no game renderer attachment at CP466.
- Authentic CP464 per-character inventory independently confirms **eight** reviewed overlapping wrestlers, **1,382 fully non-placeholder individual source animation combinations** and **12,702 non-placeholder animation positions**. Those numbers are *not* unique moves, pair-valid clips, or native playback certification. Source original 2012 frame cadence remains unmeasured.

## Tests and evidence
- Local Clang 17 strict `-O2 -Wall -Wextra -Werror -pedantic`, LLVM IR, AddressSanitizer and UndefinedBehaviorSanitizer passed against a **temporary source runtime shim** preserving the public function contracts. The temporary test shim is NOT committed in GitHub and NOT a claim of genuine original game playback.
- GitHub CP466 strict workflow compiles **real CP443 `wf_source_anim_runtime.c`**, not shim, with actual CP463/464/465 C modules. It tests source-actor identity, reviewed SHA256, paired source clips, unreviewed identities, missing sprites, external opponent IDs, failure atomicity, and all gameplay flags disabled.
- Ghidra 12.2 headless workflow analyses the actual compiled CP466+CP443 source runtime + CP465 catalogue C program. It must recover `swf466_preview_pair`, `swf465_reconcile_2012`, `wf_sa_pair_at`, `wf_sa_actor_index`, `swf463_lookup_config`. This is compiled SWF code, **not the private 2012 game ELF**.
- Remote GitHub Actions results must be verified before claiming PASS. Private actual source 38-manifest and exact digest readback are included in `private_review`, **not uploaded to public GitHub**.

## Protection and exclusions
- Golden Master CP125, CP380 Arcade Master and Royal Rumble untouched.
- No original 1991 move mappings guessed, no native engine gameplay event registered, no actors wrongly promoted to playable, no changes to the 2012 41% initial source scale, Hogan's pending Treatment D palette or RetroMania standard.
- Real sprites require an authenticated privately loaded CP443 source bank and separate in-ring visual verification; a synthetic test passes only the routing architecture.

## Next
- Inspect real CP443 original animation bank and create a non-generative 41%-scale paired source frame preview for two reviewed characters. Confirm source frame offsets, correct actor ownership, frame ordering and placeholder absence. Only after independent mapping/contact/timing evidence should a source clip be eligible for an opt-in CP459 native combat route. Preserve existing mechanic reuse first.

## Confirmed remote checks — 14 December 2026
- GitHub [Clang/LLVM real-source-runtime workflow 49358683317](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49358683317): **SUCCESS**. `wf_source_anim_runtime.c` from the original CP443 SWF project was linked into the native test; no test shim used in GitHub.
- GitHub [Ghidra 12.2 workflow 49358683392](https://github.com/stevenmichaeljohnday-spec/SWF/actions/runs/49358683392): **SUCCESS**. Original job log marker `SWF_CP466_GHIDRA_PASS source-frame paired-preview real runtime and catalogue compiled functions=90`. Ghidra analysed our compiled C ELF, not a commercial executable.
- Final verified CP466 Drive ZIP https://drive.google.com/file/d/130HfCOTvLPZ2-A2K2Wz7Q1_aXNXi7kOn/view, 91,855 bytes, MD5 `6eb065926fd6768ac525c218343f508f`, SHA256 `15b521505ef3f604f968423adc0ac5f8f845274f4c55573e0ad44353f107048a`. No in-match visual verification. 76% overall baseline unchanged.
