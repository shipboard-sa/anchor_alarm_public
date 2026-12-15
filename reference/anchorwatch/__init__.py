"""
Purpose: Package marker for the Python reference models of the support modules (boat time, monitoring-host watch).
Version: v1 (2026-12-15)
Scope: STANDALONE UTILITY - test reference only; nothing on the box imports it.
Architecture: reference/ - the Python models the C ports in main/ must match (boattime.py, hostwatch.py); the
    host tests generate their vectors from them. The anchor watch itself is NOT here: see docs/Watch-Interface.md.
Invocation: imported as `anchorwatch` by the tests and tools/make_*_vectors.py; `python -m pytest` from reference/.
"""
