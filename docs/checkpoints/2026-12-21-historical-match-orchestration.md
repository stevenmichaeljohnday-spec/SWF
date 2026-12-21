# Historical Match Orchestration Engine — design checkpoint
21 December 2026 | Parent CP519-C18 / WF3D | Approved design direction; implementation deferred.

Play the match freely. Recreate the iconic finish.

Historical Universe matches should preserve iconic conclusions, not require exhaustive move checklists or cinematics. Use the least intervention necessary:
- Level 0: unrestricted conventional victory, e.g. routine tournament matches.
- Level 1: conditional finish; sufficient combat damage and a designated finisher unlock a normal pin attempt, not an automatic knockout or victory. Example: Austin–Michaels, WrestleMania XIV.
- Level 2: scripted in-engine finish, e.g. Savage–One Man Gang at WrestleMania IV, historical disqualification triggered through gameplay and referee logic.
- Level 3: special match progression, e.g. WrestleMania XII Iron Man match: regulation remains 0–0, neither wrestler concedes a fall, then sudden-death overtime permits Michaels to win following Sweet Chin Music and a successful pin. Exact timer scaling, triggers and failure/retry behaviour remain to be designed.

Most matches should be levels 0–1; reserve 2–3 for significant moments. Preserve player agency and earned victories. Reuse configurable conditions, actions and outcomes, including referee DQ, weapons, manager interference and roll-ups; use native graphical environment and approved animations. Keep historical orchestration separate from standard arcade, What If and general wrestler AI; Classic Arcade invariant. Integrate with existing referee/rules, UML, UPSL, UAPL and historical database work only at appropriate dependency gates. No cinematics, no compulsory spot lists, no automatic finisher victory. Future acceptance: demonstrate ordinary gameplay freedom, historical verdict and progression, no premature victory where gated, and unchanged protected arcade regression.

Carry into next consolidated handover and continuity register as approved design-only scope. No implementation, production merge, roadmap reprioritisation, checkpoint renumbering or completion credit. Existing CP519-C18-B and WF3D pointers remain unchanged.
