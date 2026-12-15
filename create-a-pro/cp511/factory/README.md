# CP511 — native artwork audit (updated for the full-colour game engine)

**Art direction / user decision:** the original WrestleFest is an artistic reference, **not a colour limit**. The accepted 52×94 British Bulldog and 54×99 Randy Savage PNG masters are the source of truth. No mandatory palette quantisation. The old 15-colour candidate is an abandoned/optional research experiment and must never replace the approved Bulldog master.

`--factory-audit DIR` in the staged CP125 native executable decodes those two masters using libpng, checks exact dimensions and nonempty artwork, and reports their real colour counts. It deliberately accepts unlimited pixel colours and partial alpha. It is a read-only identity-and-format diagnostic, not a playable wrestler registration or colour approval.

For independent fixture tests: `bash create-a-pro/cp511/factory/tests/run_ci.sh`. Full RGBA compositor, headless native frame preview and test results: `create-a-pro/cp511/rgba/README.md`.

The Golden Master, CP380, Royal Rumble, original wrestler sprites, and approved donor artwork remain unchanged. Separate live actor binding and animation work are still required.
