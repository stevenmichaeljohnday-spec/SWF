# CP513 shared lineup staging

Use the private native working copy described in RUNTIME.md. Apply
admission.patch with patch -p1 from that directory in addition to the motion
and sprite patches. Rebuild the game. Run test-registry.sh as described in
REGISTRY.md. From the isolated runtime directory compare selftest output with
the protected baseline. WF_PICKS=44,2,1,3 must exit with failure before startup.

## Contract

The calling mode owns eligibility, selection and progression. Supply person
and configuration keys, position and controller assignment in swf_lineup.
Never persist transient handles. Team orders use the first team's members
followed by the second's. In a free-for-all, supply active participants in
bell order. Failed staging leaves the previous result unchanged.

The native Arcade path in campaign.c and aisle.c sends four picks into
eng_init_picks. Team setup previously substituted defaults for IDs >=44.
The Rumble branch dispatches to eng_rumble_init, where the fallback picks
0 or 1 and the entrant ledger indexes twelve stock rows. Guards now reject
independent handles on these legacy inputs. Stock and clone behavior within
the old range remains unchanged. Legacy void functions log and return without
changing match state. Front ends must use a checked API before transitioning.

## Limits

This is a staging interface and native rejection test. It does not yet connect
the game menus or progression logic to independent play. No mixed stock teams,
entrance queue, rules, controller execution, combat, AI execution, history
restrictions, Story or Universe implementation is claimed. Keep staging
objects out of eng_update until the missing live integration is reconciled.
Positions are caller-supplied. Test fixtures exercise topology and rendering,
not ring placement or gameplay. The test uses synthetic IDs and a static pose.

Additional regression: WF_RUMBLE=1 with --selftest --frames 1200 returned
81177671d0c9adf8 for both untouched CP512 (UBSan recovery enabled, same four
signed shift findings) and working copy (halt on UB). This comparison is
local evidence only, not a new accepted baseline.
