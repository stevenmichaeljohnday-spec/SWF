# CP519 — UAPL source delivery and implementation handoff
21 December 2026. Parent UAPL architecture document: docs/cp519/CP519_UAPL_ARCHITECTURE_FOUNDATION.md. Parent development branch cp516-independent-wrestler-integration. This delivery is *source-safe and non-integrated*; no changes to existing game executable, golden master, build, approved art, entrance, music or combat.

## Scope locked for later implementation
- Central wrestler/gimmick/team presentation identity; context dimensions promotion, year, era, programme, venue, event, match, championship and prescribed Universe scenario.
- Independent reversible layers: entrance and special entrance, music, ring ceremony phrases/names, announcer sprite and crest, select/HUD presentation, era-specific in-match move/name/action replacements, referee, crowd, environment, impacts, victory and championship celebrations.
- Existing arcade commentary triggers and cadence retained. No free-running dialogue engine. Bespoke Universe commentary only at authored exceptional milestone triggers. Era and promotion specific audio banks resolved through metadata, never gameplay sprite donor inheritance.
- Missing name recordings intentionally silent with no false wrestler/team call; ceremony animation, bell and handoff still required. Audio content is a later milestone and not a roster character-completion blocker. Protected originals and donor provenance preserved.

## Executed offline foundation
Complete source and tests archived in private Drive package CP519_UAPL_Architecture_Foundation.zip:
https://drive.google.com/file/d/14GHIj5C9FZ6b1Dj9kEsyJw4JqUTQIZBv/view
SHA-256 a57c0688bb201eb26f40aa0fa87af44788d537c66c98bfd3873c407ae91cf68e.
Source-safe text transfer manifest:
https://drive.google.com/file/d/1NIQJ8tgwyzUtja1hMn4a907vjsvx-ZEx/view
The source-safe manifest contains exactly five transferable text files: src/uapl.h, src/uapl.c, tests/test_uapl.c, compile_manifest.py and roster_coverage.py.
The ZIP is the complete package of 12 files, including metadata, fixtures, full scope, scripts and tests.

Latest local test invocation: cd UAPL_CP519 && ./run_tests.sh. PASS resolver and timing; PASS generated starter manifest with four approved references and silent ring-name fallback, candidate crest not promoted; PASS offline roster queue and malformed-manifest rejection. The 9 missing clips apply only to a 2-identity synthetic fixture, NOT the full roster. No runtime audio integration, actual playback, donor extraction, sample-listening verification, full roster census or historic speaker approval has been executed.

## Research and preservation
The archived 1991 catalogue audit identifies 97 parsed sound sample rows plus one stop command, despite the source header's 98; 73 provisional speech classifications remain *not listening-verified*. Verify count, transcript, aliases, unexplained counts, name clips and performer assignments. Four donor sources: WWF Superstars 1989, WWF WrestleFest 1991, WWE WrestleFest 2012 and RetroMania Wrestling. Candidate historical announcers and teams must be checked event by event. Store source, licence, transcript, checksum and voice provenance for each future recording, pre-generated locally and reviewed. Authorised voice replicas only when licensing permits, otherwise original voices.

## Next integration gates
1. Import canonical roster and gimmick IDs from SWF registry; validate each identity's allowable voice banks and missing assets.
2. Connect C resolver to existing profile and match context, C17 walkin/name cue, current sound dispatcher; do not change triggers or hijack unknown commands.
3. Test one independent roster introduction (silent fallback), one original move/action substitution and one victory; then lifecycle, skip, duration, overlap, ownership, missing/corrupt audio, event override and bank switch regressions.
4. Recover/audio-audit all four donors, produce verified scripts, original or licensed recordings, metadata and local soundbanks, then batch apply to approved roster.
5. Author only prescribed Universe milestone narration; regression-test one-shot priority and normal soundbank restoration.

The completed foundation is **not** production-merged. Retain existing native/uapl legacy stub intact until the future integration task. Continue current CP519 wrestler and geometry roadmap unchanged.