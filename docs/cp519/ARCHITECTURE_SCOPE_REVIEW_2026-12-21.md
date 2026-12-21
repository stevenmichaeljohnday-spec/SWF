# Architecture scope review — 21 December 2026

Planning addendum; no runtime or asset changes. Preserve CP519-C18-B continuation and approved original assets. No production merge.

## Tool investigations
MediaPipe and Tiled are high-interest candidates: historical footage landmark extraction and structured arena authoring respectively. Evaluate MediaPipe with WF3D, Tiled when arena authoring becomes necessary. FreeMoCap is a complementary candidate, not a prerequisite: test supplied synchronized sample data before considering hardware; calibrated multi-camera footage needed for reliable 3D reconstruction; current Blender export uses MediaPipe. No physical wrestling stunt capture required. Blender upload reported by user, not yet verified. WF3D remains experimental; hand-drawn 1991 style is mandatory, original assets immutable.

## Scope decisions
- Wrestler-specific intelligence, crowd intelligence and wrestling psychology: positive user direction; retain as architecture candidates for detailed design/reconciliation. Do not assume every proposed mechanic approved for immediate implementation.
- Referees explicitly in scope: identities, appearance, behaviour, count cadence, rope breaks, disqualifications, interference and other rule enforcement aligned with respective promotion, era and match type. Historical rules must be researched; preserve classic rules profile.
- Arena intelligence already discussed: extend existing arena architecture rather than duplicate it, particularly as match modes expand. Tiled is a candidate authoring tool, not a required runtime dependency.
- All smaller features retained for review at relevant checkpoints: individual taunts; turnbuckle celebrations; begging off; referee arguments; exposed turnbuckles; manager interference; hot tags; double-team finishers; post-match attacks; championship belt physics; optional blood and visible damage; attire damage; camera flashes; special guest referees; timekeeper and ringside personnel; instant replays; attract-mode demonstrations; tournament brackets; match statistics and records; unlockable historical content. Reconcile against existing scope before implementation.
- Engineering/cabinet requirements accepted in principle: deterministic replay; AI-versus-AI soak tests; save-state compatibility; controller abstraction; input latency tests; CRT display profiles; operator/service menu; persistent statistics; save migration; crash recovery; asset dependency validation; versioned content packages; provenance register. Reconcile existing implementation and phase according to dependency. Prioritize recipient coverage/dependency checks and reproducibility near term.
- Historical database remains a proposed design topic, not newly approved by this discussion.

## Scheduling
No checkpoint renumbering or implementation authorization inferred. Keep classic arcade profile protected; gate optional expanded behaviour by promotion/era/mode. Incorporate this addendum into next consolidated handover and reconcile with authoritative scope register. No claims of completed tooling or tests.
