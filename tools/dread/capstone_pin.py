"""The capstone version the proofs' operand roles and tools/abi_facts.py's reads and writes were checked against.

Capstone's access tables are wrong for some encoding forms, form by form (review of 2026-12-08, R2-1): 5.0.7 misses
the write of the 32-bit `adds` with an immediate and of a structure load's list register, and the read of a list of
forms (`smov` and `umov` of element 0 among them). tools/dread/renaming.py joins capstone with a table of roles by
rule and tools/abi_facts.py takes both; tools/tests/test_roles_sweep.py checks the result over slices of the
encoding space against committed expectation files (tools/tests/data/roles_sweep_<n>.txt), made under PINNED.

Another version may correct these forms and get others wrong, so both modules refuse to work under it (require()).
To adopt one: install it, regenerate the expectation files with DREAD_CAPSTONE_UNPINNED=1 (the module docstring of
tools/tests/test_roles_sweep.py says how), read every pattern that changed, then raise PINNED in the same pull
request. The variable is for that regeneration only: the proofs' verdicts under an unread version are not proofs, so
it counts only in a process that called for_sweep() first, which the sweep's --write path alone does; anywhere else
the version is refused whatever the variable says.
"""

from __future__ import annotations

import os

PINNED = "5.0.7"
_ok = False
_sweep = False


def for_sweep() -> None:
    """Let DREAD_CAPSTONE_UNPINNED=1 admit another version in this process: tools/tests/test_roles_sweep.py --write
    only, which writes the expectation files and records no verdict."""
    global _sweep
    _sweep = True


def require() -> None:
    """Raise RuntimeError unless the installed capstone is PINNED (or, after for_sweep(), DREAD_CAPSTONE_UNPINNED=1
    is set)."""
    global _ok
    if _ok:
        return
    import capstone
    have = getattr(capstone, "__version__", "unknown")
    if have != PINNED and not (_sweep and os.environ.get("DREAD_CAPSTONE_UNPINNED") == "1"):
        raise RuntimeError(
            f"capstone {have} is installed; the operand roles of tools/dread/renaming.py and tools/abi_facts.py "
            f"were checked against capstone {PINNED} only (tools/dread/capstone_pin.py). Install it with "
            f"`python -m pip install capstone=={PINNED}`, or adopt the new version as that module's docstring says.")
    _ok = True
