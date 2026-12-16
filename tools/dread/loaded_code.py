"""The code a process runs, and the key of it: the bytes of each tools/ module as the process imported it.

A key of code read from the files when it is computed describes the files, not the code the process imported earlier:
tools/check.py imports its modules, waits for the lock (up to --wait minutes) and only then takes its diff key, so a
merge or a fast-forward of tools/ during the wait gave the new code's key to diffs the old code made, and later runs of
the new code reused them (review of #1278). install(), which check.py and name_check.py call before their other
imports, records the bytes of every tools/ module from then on as the import system finds it, through a finder first on
sys.meta_path whose loader compiles exactly those bytes (_Loader): never a __pycache__ file, which CPython would run
while its recorded size and modification second match the source, so that a same-size edit within the second ran the
old code under the new bytes' key (review of #1278). The modules imported before install() (this one, its package,
the script that calls it) are recorded when it runs, and it checks that the code they run was compiled from those bytes
(Changed otherwise).

key(*roots) is the key of the code: Python's version, the bytes of every tools/ module the roots import, transitively,
in their functions too (dread/import_graph.closure), each as this process imported it or, not imported yet, as the
file is now, and the version of every package outside tools/ and the standard library those modules import. Nothing
of a module is left out: any edit of one changes the key. verify() then fails (Changed) when the process has since
imported one of those modules with other bytes than the key read (a module a function imports at its first call), or
one module file twice with other bytes; strict, also when it has imported a tools/ module no key read (one imported by
a string): what the key describes is then not all the process runs.

Standard library only.
"""

from __future__ import annotations

import ast
import hashlib
import importlib.machinery
import importlib.metadata
import importlib.util
import json
import marshal
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent.parent

_imported: dict[Path, bytes | None] = {}   # a tools/ module's file -> its bytes as imported (None: twice, other bytes)
_digests: dict[Path, str] = {}               # the digest of those bytes
_used: dict[Path, set[str]] = {}              # a file a key read (data) -> the digests of the bytes it read
_noted = 0                 # how many times a module's file was noted (verify's and key's shortcut)
_verified = (-1, False)    # (_noted, strict) when verify last passed
_paths: dict[str, Path | None] = {}           # a file name as a module or a code object gives it -> its resolved path
_keys: dict[tuple, tuple[int, str]] = {}      # roots -> (_noted, key) of key()'s last result
_distributions: dict[str, list[str]] | None = None   # an import name -> "<distribution> <version>" of each giving it


class Changed(RuntimeError):
    """The process runs other code than a key of its code read (install, verify, data)."""


def _resolved(name: str) -> Path | None:
    if name not in _paths:
        try:
            _paths[name] = Path(name).resolve()
        except (OSError, ValueError):
            _paths[name] = None
    return _paths[name]


def _tools_file(name) -> Path | None:
    """The resolved path of a module file named `name` when it is a tools/ .py file, else None."""
    path = _resolved(name) if isinstance(name, str) else None
    return path if path is not None and path.suffix == ".py" and path.is_relative_to(TOOLS) else None


def _rel(path: Path) -> str:
    return path.relative_to(TOOLS).as_posix() if path.is_relative_to(TOOLS) else str(path)


def _note(path: Path, data: bytes) -> None:
    """Record `data` as the bytes of the tools/ module file `path` as imported (a second import of the file, under
    another module name, with other bytes makes it None)."""
    global _noted
    if path not in _imported:
        _imported[path], _digests[path] = data, hashlib.sha256(data).hexdigest()
    elif _imported[path] is not None and _imported[path] != data:
        _imported[path] = None
    _noted += 1


def _compiled(data: bytes, path: Path):
    """The code the import system makes of a module's bytes (SourceLoader.source_to_code's call)."""
    return compile(data, str(path), "exec", dont_inherit=True)


class _Loader(importlib.machinery.SourceFileLoader):
    """Loads a tools/ module from the bytes _Finder recorded, compiled as they are: it neither reads nor writes a
    __pycache__ file."""

    def __init__(self, fullname: str, path: str, source: bytes):
        super().__init__(fullname, path)
        self.source = source

    def get_data(self, path):
        return self.source if _resolved(path) == _resolved(self.path) else super().get_data(path)

    def get_code(self, fullname):
        return _compiled(self.source, Path(self.path))


class _Finder:
    """First on sys.meta_path: finds a tools/ module as the path finder does, reads its bytes once, notes them, and
    hands them to the loader that runs them (_Loader). Any other module is left to the finders after it."""

    @staticmethod
    def find_spec(name, path=None, target=None):
        try:
            spec = importlib.machinery.PathFinder.find_spec(name, path)
        except Exception:   # (the finders after this one report it)
            return None
        if spec is None or type(spec.loader) is not importlib.machinery.SourceFileLoader:
            return None
        file = _tools_file(spec.origin)
        if file is None:
            return None
        data = file.read_bytes()
        _note(file, data)
        spec.loader = _Loader(name, spec.origin, data)
        return spec


def _cached_code(path: Path, module):
    """The code of the __pycache__ file of a module imported before install() when the import system takes that file
    for the source as it is now (CPython checks the source's size and modification second, or a hash it may be told to
    skip), else None: the import compiled the source."""
    cached = getattr(getattr(module, "__spec__", None), "cached", None)
    if not isinstance(cached, str):
        return None
    try:
        data, stat = Path(cached).read_bytes(), path.stat()
    except OSError:
        return None
    if len(data) < 16 or data[:4] != importlib.util.MAGIC_NUMBER:
        return None
    if int.from_bytes(data[4:8], "little") == 0 and (
            int.from_bytes(data[8:12], "little") != int(stat.st_mtime) & 0xFFFFFFFF or
            int.from_bytes(data[12:16], "little") != stat.st_size & 0xFFFFFFFF):
        return None
    try:
        return marshal.loads(data[16:])
    except (EOFError, ValueError, TypeError):
        return None


def install() -> None:
    """Record from now on the bytes of each tools/ module this process imports, and load it from them (_Finder); and
    now those of the ones it has imported, each checked to run the code those bytes compile to: a module whose top
    level is running (the script, a module whose import called this), by its frame's code; another, by the
    __pycache__ file the import would have taken. Changed when one does not."""
    if _Finder not in sys.meta_path:
        sys.meta_path.insert(0, _Finder)
    running = {}
    frame = sys._getframe(1)
    while frame is not None:
        file = _tools_file(frame.f_code.co_filename)
        if frame.f_code.co_name == "<module>" and file is not None and \
                not isinstance(frame.f_globals.get("__loader__"), _Loader):
            running.setdefault(file, frame.f_code)
        frame = frame.f_back
    for module in list(sys.modules.values()):
        file = _tools_file(getattr(module, "__file__", None))
        if file is None or file in _imported or isinstance(getattr(module, "__loader__", None), _Loader):
            continue
        data = file.read_bytes()
        _note(file, data)
        ran = running.get(file) or _cached_code(file, module)
        if ran is not None and ran != _compiled(data, file):
            _imported[file] = None
            raise Changed(f"{_rel(file)} runs other code than its bytes compile to (an edit after this process read "
                          "it, or a __pycache__ file older than the source with its size and modification second)")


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


def _versions(name: str) -> list[str] | None:
    """"<distribution> <version>" of each installed distribution that gives the top-level module `name`, None when
    no path entry has it."""
    global _distributions
    if importlib.machinery.PathFinder.find_spec(name) is None:
        return None
    if _distributions is None:
        _distributions = {}
        for dist in importlib.metadata.distributions():
            for top in (dist.read_text("top_level.txt") or "").split():
                _distributions.setdefault(top, []).append(f"{dist.metadata['Name']} {dist.version}")
    found = _distributions.get(name)
    if found is None:
        try:
            found = [f"{name} {importlib.metadata.version(name)}"]
        except importlib.metadata.PackageNotFoundError:
            found = [f"{d} {importlib.metadata.version(d)}"
                     for d in importlib.metadata.packages_distributions().get(name, [])]
    return sorted(set(found))


def code(*roots) -> tuple[list[Path], list[list]]:
    """(`roots` and every tools/ module they import, transitively, in their functions too, sorted by their path below
    tools/; [name, its versions (_versions)] of each top-level module outside tools/ and the standard library those
    modules import, sorted). Each module's text is the one this process imported (data), or the file's."""
    from dread import import_graph
    statements: list[ast.Import | ast.ImportFrom] = []
    files = import_graph.closure(*(Path(r).resolve() for r in roots), tools=TOOLS, read=text, statements=statements)
    names = set()
    for node in statements:
        if isinstance(node, ast.Import):
            names |= {a.name.split(".")[0] for a in node.names}
        elif node.level == 0 and node.module:
            names.add(node.module.split(".")[0])
    # (a top-level name that is a tools/ module names a module of the closure: the closure follows every import)
    own = {f.parent.name if f.name == "__init__.py" else f.stem for f in files}
    outside = sorted(names - own - set(sys.stdlib_module_names))
    return sorted(files, key=_rel), [[n, _versions(n)] for n in outside]


def key(*roots) -> str:
    """sha256 of Python's version and optimization level, each module of code(*roots) with the digest of its bytes as
    this process imported it (data), and the packages' versions: once per set of roots while the process imports
    nothing more."""
    at = tuple(sorted(str(Path(r).resolve()) for r in roots))
    if at in _keys and _keys[at][0] == _noted:
        return _keys[at][1]
    files, packages = code(*roots)
    parts = [sys.version, sys.flags.optimize, [[_rel(p), digest(p)] for p in files], packages]
    _keys[at] = (_noted, hashlib.sha256(json.dumps(parts).encode()).hexdigest())
    return _keys[at][1]


def verify(strict: bool = False) -> None:
    """Changed when this process imported a file a key read (data) with other bytes than the key read, or one module
    file twice with other bytes; `strict` (in the process whose program a key's root is), also when it imported a
    tools/ module no key read. Cheap when nothing was imported since the last call."""
    global _verified
    if _verified[0] == _noted and (_verified[1] or not strict):
        return
    bad = sorted(_rel(p) for p, read in _used.items()
                 if p in _imported and (_imported[p] is None or read != {_digests[p]}))
    if bad:
        raise Changed(f"this process imported {', '.join(bad)} with other bytes than its key of the code read")
    unread = sorted(_rel(p) for p in _imported if p not in _used) if strict else []
    if unread:
        raise Changed(f"this process imported {', '.join(unread)}, which no key of its code holds")
    _verified = (_noted, strict)
