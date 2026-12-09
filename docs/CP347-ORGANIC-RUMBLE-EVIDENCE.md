# CP347 — native organic Royal Rumble evidence audit

Base: CP345 public source; native CP346 physics update retained privately in the user's local consolidated engine.

## Verified in local native build (9 December 2026)
- 1,200-frame unmodified-stock regression digest: `74c7ed06cbd31352`.
- Genuine CPU-vs-CPU finite Rumble with no `SWF_RR_EDGE_PROBE`, arcade clock suspended **only in the verification run** via `WF_MODRULES=unlimited_time=1`.
- One observed unassisted slam-launched elimination at native frames **10472–10609** in the same match. Native rendered contact sheet inspected. This proves the event can eliminate through ordinary CPU combat, not a probe.
- That event has **13 registered IDs (2 starters + 11 queued)**; only **5 entrants total** had entered by frame 13000. Full match victory, 30 wrestlers and menu integration remain open.
- A separate 30000-frame run with normal arcade time started **three different games**, so it cannot be represented as a single completed Royal Rumble. Original arcade timer/credit rules were not changed.
- A local legacy stock selftest and existing pure-C event/rope/ticker/elimination tests passed.

## Auditing
`python tools/swf_rr_organic_audit.py trace.log`

The parser reports per-game events, counts actual landings, excludes controlled probe traces and requires a single game, all queued entrants and a winner before declaring a finite Rumble complete.

## Savage / reusable artwork pipeline
An inventory of the private Macho King package counted **2,802 directly mapped records / 2,912 stock-package-union required records (96.22%)**. The 110 direct gaps are 68 holder + 42 victim, each symmetric across facings: **55 paired requirements**. No unmapped row has a known direct donor sprite candidate in this particular inventory. These counts are **not an overall gameplay completion percentage**. No private art or unverified generated sprite is included here.

## Outstanding
Organic full-entrant-to-winner match; CPU elimination pacing and survivability; visual authenticity in crowded frames; front-rope group eliminations (approved future design, not implemented); eligible independent characters beyond 13; Savage art and moves acceptance. Preserve protected Golden Master and 1991 approved arcade environment.
