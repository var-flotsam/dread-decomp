"""Edits of the tools/ code a key reads, for the tests of tools/check.py's diff key and tools/name_check.py's collection
key. Those keys read each module as this process imported it (dread/loaded_code.data), not the file, so a test edits
the code there."""

import contextlib
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import loaded_code


@contextlib.contextmanager
def edited(edits: dict | None = None, changed=()):
    """loaded_code.data with each edit of `edits` (path -> (old, new): `old` must be in the text; replaced by `new`)
    made, and each file of `changed` read as other bytes with the same code (a comment added); no key taken before
    is reused (loaded_code._keys)."""
    real = loaded_code.data
    edits = {Path(p).resolve(): e for p, e in (edits or {}).items()}
    changed = {Path(p).resolve() for p in changed}

    def data(path) -> bytes:
        found = real(path)
        p = Path(path).resolve()
        if p in edits:
            text = found.decode("utf-8").replace("\r\n", "\n")
            old, new = edits[p]
            if old not in text:
                raise AssertionError(f"{old!r} is not in {p}")
            found = text.replace(old, new).encode("utf-8")
        if p in changed:
            found += b"\n# changed\n"
        return found
    with mock.patch.object(loaded_code, "data", data), mock.patch.object(loaded_code, "_keys", {}):
        yield
