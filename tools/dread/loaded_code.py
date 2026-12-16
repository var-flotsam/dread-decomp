"""The code a process runs, and the key of it: the bytes of each tools/ module as the process imported it.

A key of code read from the files when it is computed describes the files, not the code the process imported earlier:
tools/check.py imports its modules, waits for the lock (up to --wait minutes) and only then takes its diff key, so a
merge or a fast-forward of tools/ during the wait gave the new code's key to diffs the old code made, and later runs of
the new code reused them (review of #1278). install(), which check.py and name_check.py call before their other
imports, records the bytes of every module of the repository from then on as the import system finds it, through a
finder first on sys.meta_path whose loader compiles exactly those bytes (_Loader): never a __pycache__ file, which
CPython would run while its recorded size and modification second match the source, so that a same-size edit within
the second ran the old code under the new bytes' key (review of #1278). The modules imported before install() (this
one, its package, the script that calls it) are recorded when it runs, and it checks that the code they run was
compiled from those bytes (Changed otherwise).

key(*roots) is the key of the code: Python's version, the bytes of every tools/ module the roots import, transitively,
in their functions too (dread/import_graph.closure), each as this process imported it or, not imported yet, as the
file is now, and the version of every package outside tools/ and the standard library those modules import (the
distribution an import name finds outside tools/). verify() then fails (Changed) when the process has since imported
one of those modules with other bytes than the key read (a module a function imports at its first call), or one module
file twice with other bytes.

The program's rule (strict: install() called from the process's program, `__main__`, or a worker of its pool,
`__mp_main__`; verify(strict=True)): no code from a file of the repository runs unless this process recorded that
file's bytes and compiled the code run from them, and no result is kept unless every file so recorded is one the key
read, with those bytes. A file of the repository is one under its checkout, or the main checkout of a worktree, as
named or resolved (junctions and links followed), outside the interpreter's own folders (its prefixes and
site-packages: the main checkout's .venv, which a worktree reaches through a junction). Each way out of the rule fails
closed, naming the file and why:
- a module the import system would load from such a file other than from Python source (a sourceless .pyc in the
  legacy location, an extension module, a zip): the finder refuses it (review of #1278, round 3: a stray
  tools/capstone.pyc shadowed the installed capstone for every lazy import, the key unchanged);
- code compiled from such a file and run by any other means than this module's loader (importlib.util.
  spec_from_file_location with exec_module, runpy, exec of a code object): an audit hook on the "exec" event refuses
  it (sys.addaudithook);
- a module of sys.modules whose file is such a file and was not recorded (an extension module loaded by file
  location): verify(strict=True);
- a module the key's import graph does not reach (imported by a name built at run time, or from a folder put on
  sys.path in a form the graph does not follow): verify(strict=True), which also fails on whatever the hook refused
  when a caller swallowed the exception.
Outside the rule, disclosed: the packages outside tools/ are keyed by their distributions' versions, not their bytes
(an in-place edit of site-packages); code compiled from a file's text under another name than the file's path
(exec(Path(...).read_text())) and code objects run without exec (types.FunctionType over a compiled module's
constants) are not tied to the file; an edit landing between this module's own import and install(), when the process
compiled the modules imported before it from their source; and an extension module loaded by file location and never
put in sys.modules (no audit event names it). Elsewhere (another program importing check.py, the tests) nothing is
refused: what it would refuse is recorded, and verify(strict=True) reports it.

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
import os
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent.parent


def _checkouts(root: Path) -> tuple[Path, ...]:
    """`root` and, when it is a linked worktree, the main checkout: its .git file names the worktree's folder of the
    main checkout's .git, whose commondir names that .git."""
    found = [root]
    try:
        line = (root / ".git").read_text(encoding="utf-8").strip()
    except (OSError, UnicodeDecodeError):   # (a folder: the main checkout; or none)
        return tuple(found)
    if line.startswith("gitdir:"):
        gitdir = root / line[len("gitdir:"):].strip()
        try:
            main = (gitdir / (gitdir / "commondir").read_text(encoding="utf-8").strip()).resolve().parent
        except (OSError, UnicodeDecodeError):
            main = None
        if main is not None and main not in found:
            found.append(main)
    return tuple(found)


ROOTS = _checkouts(TOOLS.parent)   # the checkouts whose files are the repository's (_code_file)
NOT_SOURCE = ("a module file the import system would load with {loader}, not from Python source: no key of the code can "
              "hold it (take the file out; a module of tools/ is a .py file)")
OUTSIDE_LOADER = ("code compiled from it ran other than through dread/loaded_code's loader (importlib.util."
                  "spec_from_file_location, runpy, exec of a code object): no key of the code holds what ran (import it "
                  "with an import statement)")

_imported: dict[Path, bytes | None] = {}   # a module's file -> its bytes as imported (None: twice, other bytes)
_digests: dict[Path, str] = {}               # the digest of those bytes
_used: dict[Path, set[str]] = {}              # a file a key read (data) -> the digests of the bytes it read
_noted = 0                 # how many times a module's file was noted (verify's and key's shortcut)
_verified: tuple = (None, False)   # (the state verify last passed in: _state(), strict)
_paths: dict[str, Path | None] = {}           # a file name as a module or a code object gives it -> its resolved path
_kinds: dict[str, Path | None] = {}           # such a name -> its resolved path when it is the repository's (_code_file)
_trees: dict[tuple, tuple[Path, ...]] = {}    # ROOTS -> the interpreter's folders inside them (_interpreter_trees)
_keys: dict[tuple, tuple[int, str]] = {}      # roots -> (_noted, key) of key()'s last result
_distributions: dict[str, list[str]] | None = None   # an import name -> "<distribution> <version>" of each giving it
_refused: dict[Path, str] = {}   # a file of the repository whose code ran, or would have, outside the rule -> why
_ours: dict[int, object] = {}    # id -> each code object _Loader compiled (kept: no id is reused)
_strict = False                  # refuse (raise) as well as record: install() from the program
_hooked = False                  # the audit hook is installed
_imports = 0                     # import events the hook saw (verify's shortcut)


class Changed(RuntimeError):
    """The process runs other code than a key of its code read (install, verify, data), or code of the repository a
    key cannot hold (the rule). `again`: whether running again can help (an edit during the run), or not (the file
    stays as it is until someone changes it)."""

    def __init__(self, message: str, again: bool = True):
        super().__init__(message)
        self.again = again

    def __reduce__(self):
        return type(self), (str(self), self.again)


def _resolved(name: str) -> Path | None:
    if name not in _paths:
        try:
            _paths[name] = Path(name).resolve()
        except (OSError, ValueError, RuntimeError):
            _paths[name] = None
    return _paths[name]


def _interpreter_trees() -> tuple[Path, ...]:
    """The interpreter's own folders (its prefixes, site-packages) that do not hold a checkout, resolved: the standard
    library and the packages, keyed by versions, not bytes (a checkout's .venv)."""
    if ROOTS not in _trees:
        import site
        names = [sys.prefix, sys.base_prefix, sys.exec_prefix, sys.base_exec_prefix]
        names += list(getattr(site, "getsitepackages", list)())
        user = getattr(site, "getusersitepackages", None)
        if user is not None:
            names.append(user())
        trees = {_resolved(n) for n in names if isinstance(n, str) and n}
        _trees[ROOTS] = tuple(t for t in trees if t is not None and not any(r.is_relative_to(t) for r in ROOTS))
    return _trees[ROOTS]


def _code_file(name) -> Path | None:
    """The resolved path of the file `name` (a module's origin, a code object's file name) when it is the repository's:
    under a checkout (ROOTS), as named or resolved, and outside the interpreter's own folders; else None. A name that
    is neither absolute nor an existing file ('<string>', '<frozen ...>') is no file."""
    if not isinstance(name, str):
        return None
    if name not in _kinds:
        found = None
        if os.path.isabs(name) or os.path.exists(name):
            path = _resolved(name)
            if path is not None:
                named = Path(os.path.abspath(name))
                if any(path.is_relative_to(r) or named.is_relative_to(r) for r in ROOTS) and \
                        not any(path.is_relative_to(t) for t in _interpreter_trees()):
                    found = path
        _kinds[name] = found
    return _kinds[name]


def _is_source(path: Path) -> bool:
    return path.suffix in importlib.machinery.SOURCE_SUFFIXES


def _rel(path: Path) -> str:
    return path.relative_to(TOOLS).as_posix() if path.is_relative_to(TOOLS) else str(path)


def _shown(path: Path) -> str:
    """A file of the repository as a message names it: from its checkout's root."""
    for root in ROOTS:
        if path.is_relative_to(root):
            return path.relative_to(root).as_posix()
    return str(path)


def _refuse(file: Path, why: str) -> None:
    """Record that code of the repository's file `file` ran, or would have, outside the rule (verify(strict=True)
    fails on it), and, in the program (_strict), refuse it: Changed."""
    _refused.setdefault(file, why)
    if _strict:
        raise Changed(f"{_shown(file)}: {why}", again=False)


def _note(path: Path, data: bytes) -> None:
    """Record `data` as the bytes of the module file `path` as imported (a second import of the file, under another
    module name, with other bytes makes it None)."""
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
    """Loads a module of the repository from the bytes _Finder recorded, compiled as they are: it neither reads nor
    writes a __pycache__ file. The code it compiles is the only code of the repository the audit hook lets run."""

    def __init__(self, fullname: str, path: str, source: bytes):
        super().__init__(fullname, path)
        self.source = source

    def get_data(self, path):
        return self.source if _resolved(path) == _resolved(self.path) else super().get_data(path)

    def get_code(self, fullname):
        code = _compiled(self.source, Path(self.path))
        _ours[id(code)] = code
        return code


class _Finder:
    """First on sys.meta_path: finds a module as the path finder does; when its file is the repository's, reads its
    bytes once, notes them and hands them to the loader that runs them (_Loader), or, not Python source, refuses it
    (_refuse). Any other module is left to the finders after it."""

    @staticmethod
    def find_spec(name, path=None, target=None):
        try:
            spec = importlib.machinery.PathFinder.find_spec(name, path)
        except Exception:   # (the finders after this one report it)
            return None
        file = _code_file(spec.origin) if spec is not None else None
        if file is None:
            return None
        if type(spec.loader) is not importlib.machinery.SourceFileLoader:
            _refuse(file, NOT_SOURCE.format(loader=type(spec.loader).__name__))
            return None
        data = file.read_bytes()
        _note(file, data)
        spec.loader = _Loader(name, spec.origin, data)
        return spec


def _audit(event: str, args: tuple) -> None:
    """The audit hook (sys.addaudithook): code compiled from a file of the repository may run (the "exec" event: an
    import's module body, exec, runpy) only when _Loader compiled it."""
    global _imports
    if event == "import":
        _imports += 1
    elif event == "exec" and args:
        code = args[0]
        if _ours.get(id(code)) is not code:
            file = _code_file(getattr(code, "co_filename", None))
            if file is not None:
                _refuse(file, OUTSIDE_LOADER)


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


def install(strict: bool | None = None) -> None:
    """Record from now on the bytes of each module of the repository this process imports, and load it from them
    (_Finder); refuse code of the repository run otherwise (_audit); and now record those of the ones it has imported,
    each checked to run the code those bytes compile to: a module whose top level is running (the script, a module
    whose import called this), by its frame's code; another, by the __pycache__ file the import would have taken.
    Changed when one does not. `strict` (by default: whether the caller is the process's program, `__main__`, or a
    worker of its pool, `__mp_main__`): the rule's refusals raise (Changed) from now on, besides being recorded."""
    global _strict, _hooked
    caller = sys._getframe(1)
    if strict is None:
        strict = caller.f_globals.get("__name__") in ("__main__", "__mp_main__")
    if _Finder not in sys.meta_path:
        sys.meta_path.insert(0, _Finder)
    _interpreter_trees()   # (now, not first in the hook, during an import)
    if not _hooked:
        sys.addaudithook(_audit)
        _hooked = True
    _strict = _strict or strict
    running = {}
    frame = caller
    while frame is not None:
        file = _code_file(frame.f_code.co_filename)
        if frame.f_code.co_name == "<module>" and file is not None and \
                not isinstance(frame.f_globals.get("__loader__"), _Loader):
            running.setdefault(file, frame.f_code)
        frame = frame.f_back
    for module in list(sys.modules.values()):
        file = _code_file(getattr(module, "__file__", None))
        if file is None or file in _imported or isinstance(getattr(module, "__loader__", None), _Loader):
            continue
        if not _is_source(file):
            _refuse(file, NOT_SOURCE.format(loader=type(getattr(module, "__loader__", None)).__name__))
            continue
        data = file.read_bytes()
        _note(file, data)
        ran = running.get(file) or _cached_code(file, module)
        if ran is not None and ran != _compiled(data, file):
            _imported[file] = None
            raise Changed(f"{_shown(file)} runs other code than its bytes compile to (an edit after this process read "
                          "it, or a __pycache__ file older than the source with its size and modification second)")


def data(path) -> bytes:
    """A file's bytes as this process imported it, or as they are now when it has not imported it (a module a function
    imports later, a module of a test): what a key of the code reads, noted for verify(). Changed when the process
    imported the file twice, with other bytes the second time."""
    p = Path(path).resolve()
    if p in _imported:
        found = _imported[p]
        if found is None:
            raise Changed(f"{_shown(p)} was imported twice, with other bytes the second time")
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
    modules import, sorted). Each module's text is the one this process imported (data), or the file's. A top-level
    name is tools/'s when a search root of the closure has it as a module or a package (import_graph.module_files):
    then the closure holds its bytes; any other is a package's, whatever a module of tools/ below the top is called."""
    from dread import import_graph
    statements: list[ast.Import | ast.ImportFrom] = []
    search: list[Path] = []
    files = import_graph.closure(*(Path(r).resolve() for r in roots), tools=TOOLS, read=text, statements=statements,
                                 search=search)
    names = set()
    for node in statements:
        if isinstance(node, ast.Import):
            names |= {a.name.split(".")[0] for a in node.names}
        elif node.level == 0 and node.module:
            names.add(node.module.split(".")[0])
    outside = sorted(n for n in names - set(sys.stdlib_module_names) if not import_graph.module_files(n, search))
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


def _unrecorded() -> list[Path]:
    """The files of the repository that a module of sys.modules was loaded from (its __file__ or its spec's origin)
    and that this process did not record."""
    found = set()
    for module in list(sys.modules.values()):
        attrs = getattr(module, "__dict__", None)
        if not isinstance(attrs, dict):
            continue
        for name in (attrs.get("__file__"), getattr(attrs.get("__spec__"), "origin", None)):
            file = _code_file(name)
            if file is not None and file not in _imported:
                found.add(file)
    return sorted(found)


def _state() -> tuple:
    return _noted, len(_refused), len(sys.modules), _imports


def verify(strict: bool = False) -> None:
    """Changed when this process imported a file a key read (data) with other bytes than the key read, or one module
    file twice with other bytes; `strict` (in the process whose program a key's root is), also when it ran code of the
    repository outside the rule (the module docstring: what the finder or the audit hook refused, a module of
    sys.modules from a file of the repository it did not record), or imported a module of the repository no key read.
    Cheap when nothing was imported since the last call."""
    global _verified
    state = _state()
    if _verified[0] == state and (_verified[1] or not strict):
        return
    if strict and _refused:
        raise Changed("this process ran code of the repository that no key of its code can hold: "
                      + "; ".join(f"{_shown(p)}: {why}" for p, why in sorted(_refused.items())), again=False)
    stray = _unrecorded() if strict else []
    if stray:
        raise Changed(f"this process has modules from {', '.join(_shown(p) for p in stray)}, loaded outside the import "
                      "system's finders (dread/loaded_code did not record their bytes): no key of its code holds them",
                      again=False)
    bad = sorted(_shown(p) for p, read in _used.items()
                 if p in _imported and (_imported[p] is None or read != {_digests[p]}))
    if bad:
        raise Changed(f"this process imported {', '.join(bad)} with other bytes than its key of the code read")
    unread = sorted(_shown(p) for p in _imported if p not in _used) if strict else []
    if unread:
        raise Changed(f"this process imported {', '.join(unread)}, which no key of its code holds: a key holds the "
                      "modules that import statements reach from its program (dread/import_graph), and these were "
                      "reached otherwise (a name built at run time, a folder put on sys.path in a form the graph does "
                      "not follow)", again=False)
    _verified = (state, strict)
