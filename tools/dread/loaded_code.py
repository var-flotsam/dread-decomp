"""The code a process runs: the bytes of each tools/ module as the process imported it, and a guard that the code a key
leaves out does not run while what the key describes is made.

A key of code taken from the files when it is computed describes the files, not the code the process imported earlier.
tools/check.py imports its modules, waits for the lock (up to --wait minutes), and only then takes its diff key: a merge
or a fast-forward of tools/ during the wait gave the new code's key to diffs the old code made, and later runs of the
new code reused them (review of #1278). install(), which check.py and name_check.py call before their other imports,
records the bytes of every tools/ module the process has imported, and, through a finder placed first on sys.meta_path,
of every one it imports later, as the import system finds it (its loader reads them right after). data() gives a key
those bytes, and a file's bytes now when the process has not imported it; verify() then fails (Changed) when the
process has since imported such a file with other bytes, or one module file twice with other bytes.

guard() closes the other side, whatever reaches the code (a name, a registry a decorator fills, a frame, a string):
while it is on, a start of the code of a definition a key leaves out (sys.monitoring's PY_START and PY_RESUME events,
on those code objects only) raises LeftOutRan, and so does an import that would load such a file again under another
name (new code objects, unwatched). tools/check.py keeps it on from loading what a diff reads to diff_all's
return and in each worker of its pool, so no diff is made with code its key leaves out (the verdicts and the report,
check.POST_DIFF; what a module it imports and never calls defines); tools/name_check.py while it collects.

This module reaches modules by their names (sys.modules, for a module's file and a left-out definition's code) and finds
a module's file through importlib's PathFinder. check.py's key holds it whole, and lets those statements as reviewed
(check.REVIEWED_DYNAMIC, pinned to their code): they call none of what they find.

Standard library only; Python 3.12 (sys.monitoring).
"""

from __future__ import annotations

import contextlib
import functools
import hashlib
import importlib.machinery
import sys
import types
from pathlib import Path

TOOLS = Path(__file__).resolve().parent.parent
TOOL_IDS = (3, 4, 2, 0, 5, 1)   # sys.monitoring tool ids guard() tries, the ones no debugger or coverage tool names first
EVENTS = ("PY_START", "PY_RESUME")   # a function's code starting, a generator's or a coroutine's resuming

_imported: dict[Path, bytes | None] = {}   # a tools/ module's file -> its bytes as imported (None: twice, other bytes)
_digests: dict[Path, str] = {}               # the digest of those bytes
_used: dict[Path, set[str]] = {}              # a file a key read (data) -> the digests of the bytes it read
_noted = 0        # how many times a module's file was noted (verify's shortcut)
_verified = -1    # _noted when verify last passed
_paths: dict[str, Path | None] = {}           # a file name as a module or a code object gives it -> its resolved path
_guarded: dict[Path, int] = {}                # a file guard() watches -> how many guards watch it


class Changed(RuntimeError):
    """The process runs other code than a key of its code read (verify, data)."""


class LeftOutRan(RuntimeError):
    """Code that a key leaves out started while guard() was on."""


def _resolved(name: str) -> Path | None:
    if name not in _paths:
        try:
            _paths[name] = Path(name).resolve()
        except (OSError, ValueError):
            _paths[name] = None
    return _paths[name]


def _rel(path: Path) -> str:
    return path.relative_to(TOOLS).as_posix() if path.is_relative_to(TOOLS) else str(path)


def _note(name: str, again: bool) -> None:
    """Record the bytes of the tools/ module file `name` as imported. `again`: the import system found it for an import
    (a second import of a file noted already, under another module name, compares the bytes); else a module imported
    before install(), noted once."""
    global _noted
    path = _resolved(name)
    if path is None or path.suffix != ".py" or not path.is_relative_to(TOOLS) or (path in _imported and not again):
        return
    try:
        data = path.read_bytes()
    except OSError:
        return
    if path not in _imported:
        _imported[path], _digests[path] = data, hashlib.sha256(data).hexdigest()
    elif _imported[path] is not None and _imported[path] != data:
        _imported[path] = None
    _noted += 1


class _Finder:
    """First on sys.meta_path: notes a tools/ module's bytes as the import system finds it (the loader after it reads
    them, at once), and finds nothing itself. While guard() watches a file, an import that would load it again (under
    another name: its definitions would be new code, unwatched) raises LeftOutRan."""

    @staticmethod
    def find_spec(name, path=None, target=None):
        try:
            spec = importlib.machinery.PathFinder.find_spec(name, path)
        except Exception:   # (the finders after this one report it)
            return None
        if spec is not None and spec.has_location and isinstance(spec.origin, str):
            if _guarded.get(_resolved(spec.origin)):
                raise LeftOutRan(f"{_rel(_resolved(spec.origin))} was imported again, as {name}, while a key that "
                                 "leaves out some of its code was in use: that code would run unwatched")
            _note(spec.origin, True)
        return None


def install() -> None:
    """Record from now on the bytes of each tools/ module this process imports, and now those of the ones it has."""
    if _Finder not in sys.meta_path:
        sys.meta_path.insert(0, _Finder)
    for module in list(sys.modules.values()):
        name = getattr(module, "__file__", None)
        if isinstance(name, str):
            _note(name, False)


def data(path) -> bytes:
    """A file's bytes as this process imported it, or as they are now when it has not imported it (a module a function
    imports later, a module of a test): what a key of the code reads, noted for verify(). Changed when the process
    imported the file twice, with other bytes the second time."""
    p = Path(path).resolve()
    if p in _imported:
        found = _imported[p]
        if found is None:
            raise Changed(f"{_rel(p)} was imported twice, with other bytes the second time")
        _used.setdefault(p, set()).add(_digests[p])
        return found
    found = p.read_bytes()
    _used.setdefault(p, set()).add(hashlib.sha256(found).hexdigest())
    return found


def text(path) -> str:
    """data() as text, its line ends as Path.read_text gives them."""
    return data(path).decode("utf-8").replace("\r\n", "\n").replace("\r", "\n")


def digest(path) -> str:
    """sha256 of data()."""
    return hashlib.sha256(data(path)).hexdigest()


def verify() -> None:
    """Changed when this process imported a file a key read (data) with other bytes than the key read, or one module file
    twice with other bytes: what that key describes is not what runs. Cheap when nothing was imported since the last
    call."""
    global _verified
    if _verified == _noted:
        return
    bad = sorted(_rel(p) for p, read in _used.items()
                 if p in _imported and (_imported[p] is None or read != {_digests[p]}))
    if bad:
        raise Changed(f"this process imported {', '.join(bad)} with other bytes than its key of the code read")
    _verified = _noted


def _codes(found, name: str, path: Path, out: set[types.CodeType]) -> None:
    """Into `out`, the code objects of the definition `found` named `name` (a function, with what wraps it; a class, with
    its members and what is made for it) and of what is nested in them: each whose file is `path` and whose qualified
    name is `name` or under it (a held function a class keeps as an attribute is not under it)."""
    todo, seen = [found], set()
    while todo:
        o = todo.pop()
        if o is None or id(o) in seen:
            continue
        seen.add(id(o))
        if isinstance(o, types.CodeType):
            if _resolved(o.co_filename) == path and (o.co_qualname == name or o.co_qualname.startswith(name + ".")):
                out.add(o)
                todo += [c for c in o.co_consts if isinstance(c, types.CodeType)]
        elif isinstance(o, types.FunctionType):
            todo += [o.__code__, getattr(o, "__wrapped__", None)]
        elif isinstance(o, type):
            if o.__qualname__ == name or o.__qualname__.startswith(name + "."):
                todo += list(vars(o).values())
        elif isinstance(o, (staticmethod, classmethod)):
            todo.append(o.__func__)
        elif isinstance(o, property):
            todo += [o.fget, o.fset, o.fdel]
        elif isinstance(o, functools.cached_property):
            todo.append(o.func)
        else:
            todo.append(getattr(o, "__wrapped__", None))   # (functools.lru_cache and the like)


def left_codes(left: dict[Path, tuple[frozenset[str], frozenset[str]]]) -> set[types.CodeType]:
    """The code objects guard() watches: of each file of `left` (path -> (the top-level definitions a key leaves out,
    the functions it keeps only the start of: run(), whose rest it leaves out)), in every module loaded from that file,
    the code of each definition of the first and what is nested in it, and the code of each function of the second
    alone (a second start of it would run its rest)."""
    out: set[types.CodeType] = set()
    for path, (whole, head) in left.items():
        path = Path(path).resolve()
        for module in list(sys.modules.values()):
            name = getattr(module, "__file__", None)
            if not isinstance(name, str) or _resolved(name) != path:
                continue
            space = vars(module)
            for n in whole:
                _codes(space.get(n), n, path, out)
            for n in head:
                f = space.get(n)
                if isinstance(f, types.FunctionType) and f.__code__.co_qualname == n and \
                        _resolved(f.__code__.co_filename) == path:
                    out.add(f.__code__)
    return out


@contextlib.contextmanager
def guard(left: dict[Path, tuple[frozenset[str], frozenset[str]]]):
    """While on, a start of code left_codes(left) finds raises LeftOutRan, in any thread, and so does an import that
    would load a file of `left` again (_Finder)."""
    watched = left_codes(left)
    files = [Path(p).resolve() for p, (whole, head) in left.items() if whole or head]
    mon = sys.monitoring
    tool = next((i for i in TOOL_IDS if mon.get_tool(i) is None), None)
    if tool is None:
        raise RuntimeError("no sys.monitoring tool id is free to watch the code a key leaves out")
    mon.use_tool_id(tool, "dread-decomp loaded_code.guard")
    for p in files:
        _guarded[p] = _guarded.get(p, 0) + 1

    def started(code: types.CodeType, _offset: int):
        raise LeftOutRan(f"{code.co_qualname} ({_rel(_resolved(code.co_filename) or Path(code.co_filename))}) ran "
                         "while a key that leaves it out was in use: it is listed as running only afterwards "
                         "(check.POST_DIFF, name_check.REPORT) or as a module's code that nothing calls, and is not")
    events = 0
    try:
        for e in EVENTS:
            mon.register_callback(tool, getattr(mon.events, e), started)
            events |= getattr(mon.events, e)
        for code in watched:
            mon.set_local_events(tool, code, events)
        yield
    finally:
        for p in files:
            _guarded[p] -= 1
        for code in watched:
            mon.set_local_events(tool, code, 0)
        for e in EVENTS:
            mon.register_callback(tool, getattr(mon.events, e), None)
        mon.free_tool_id(tool)
