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
compiled from those bytes (Changed otherwise); in the program, also that they ran no other code of the repository (the
rule's first check, below).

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
- code that ran before install(), when no record and no hook existed (review of #1278, round 4: tools/dread/
  __init__.py ran a helper by its location): install() checks that every other module of the repository imported by
  then holds at most a docstring (this one's package), that no folder of the repository on sys.path holds a module
  named like one imported from elsewhere (a stray tools/argparse.py would have run in its place, whatever it then left
  in sys.modules), and that the program's statements before the call are its docstring, imports (with no `as`) of the
  standard library and of this module, and sys.path.insert(0, str(Path(__file__).resolve().parent)), as check.py's
  and name_check.py's are. Any other form is refused, sound or not: the check reads statements, not what they do;
- a module the import system would load from such a file other than from Python source (a sourceless .pyc in the
  legacy location, an extension module, a zip): the finder refuses it (review of #1278, round 3: a stray
  tools/capstone.pyc shadowed the installed capstone for every lazy import, the key unchanged);
- code compiled from such a file and run by any other means than this module's loader (importlib.util.
  spec_from_file_location with exec_module, runpy, exec of a code object): the audit hook (sys.addaudithook) refuses
  its "exec" event;
- sourceless or native code loaded from such a file by its location and kept out of sys.modules (review of #1278,
  round 4: a .pyc, another worktree's __pycache__ file or a zip's .pyc run by spec_from_file_location or a
  zipimporter, an extension module by spec_from_file_location, a .pth file of site.addsitedir): the hook refuses the
  "open" event of such a file with the suffix of a file the import system or site runs code from (.pyc .pyo .pyd .so
  .dll .zip .egg .whl .pth) unless this module reads it, and the "import" event of an extension module, which names
  its file;
- a child process that runs such a file with Python (review of #1278, round 4: a tools/ script run with
  sys.executable): the hook refuses a child-process event (subprocess.Popen, os.system, os.spawn*, os.exec*,
  os.posix_spawn, os.startfile, _winapi.CreateProcess) whose command has a Python interpreter (by its file name, or
  sys.executable) followed by a file of the repository with a script's suffix (.py .pyw .pyc .pyz .zip) or by -m and a
  module the child would find there, or such a file as the program or under a shell. Other children (the compiler,
  git, the pool's workers, whose command runs `-c` code of the standard library) are not refused;
- a module of sys.modules whose file is such a file and was not recorded: verify(strict=True);
- a module the key's import graph does not reach (imported by a name built at run time, or from a folder put on
  sys.path in a form the graph does not follow): verify(strict=True), which also fails on whatever the hook refused
  when a caller swallowed the exception.
Outside the rule, disclosed:
- this module itself, the rule's root: it is in the key, but an edit of it can run anything before its checks, and
  code that tampers with its state in the process (its records, sys.meta_path, the hook's tables) is not detected;
- the packages outside tools/ are keyed by their distributions' versions, not their bytes (an in-place edit of
  site-packages), and one imported only by a name built at run time (importlib.import_module("pip")) is not keyed;
- code made from a file's text or bytes and run under another name than the file's path: exec(Path(...).read_text()),
  marshal.loads of a file's bytes, a sourceless loader given a file whose suffix is not one above, code objects run
  without exec (types.FunctionType over a compiled module's constants);
- a child process that runs code of the repository without naming its file in its command: code given as text
  (`python -c "import x"`), an interpreter under a name the hook does not know, a module found through sys.path
  entries the child takes from elsewhere than its folder and PYTHONPATH;
- an edit landing between this module's own import and install(), when the process compiled the modules imported
  before it from their source.
Elsewhere (another program importing check.py, the tests) nothing is refused: what it would refuse is recorded, and
verify(strict=True) reports it.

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
import re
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
OPENED = ("a file the import system or site runs code from other than Python source ({suffix}), read other than by "
          "dread/loaded_code (a sourceless or zipped module loaded by its location, a .pth file): no key of the code "
          "holds it (take the file out; a module of tools/ is a .py file imported with an import statement)")
NATIVE = ("an extension module loaded by its location, not through dread/loaded_code's finder: no key of the code "
          "holds it (take the file out)")
CHILD = ("run by a child process this one started ({how}): no key of this process's code holds what the child runs "
         "(import it with an import statement)")
BEFORE = ("imported before dread/loaded_code.install(), when no record and no hook existed: the code it ran there is "
          "outside every key (it may hold its docstring alone)")
SHADOW = ("a module named like {name}, which this process imported before install() from outside the repository: "
          "an import before install() would have found this file first and run it unrecorded (rename it)")
PRELUDE = ("line {line} runs before dread/loaded_code.install(), when no record and no hook existed: before it a "
           "program may only have its docstring, imports (with no `as`) of the standard library and of "
           "dread.loaded_code, and sys.path.insert(0, str(Path(__file__).resolve().parent)); the install() call "
           "itself calls nothing in its arguments")
# What a strict install() checks ran before it (_before_install): the one statement besides imports a program may have
_PATH_LINE = ast.dump(ast.parse("sys.path.insert(0, str(Path(__file__).resolve().parent))").body[0])
# A file the import system (a sourceless or extension module, a zip or egg on sys.path) or site (.pth) runs code from,
# other than Python source; the "open" audit event of one is refused (_opened)
_CODE_SUFFIXES = (".pyc", ".pyo", ".pyd", ".so", ".dll", ".zip", ".egg", ".whl", ".pth")
# A file a Python interpreter runs when its command names it (a script, a zipapp, a zip with __main__.py)
_SCRIPT_SUFFIXES = (".py", ".pyw", ".pyc", ".pyz", ".zip")
# A Python interpreter's file name (python, python3.12, pythonw, py, pyw, with .exe or not), and the shells
_PYTHON = re.compile(r"(?:python(?:\d+(?:\.\d+)*)?w?|pyw?)(?:\.exe)?")
_SHELLS = frozenset({"cmd", "sh", "bash", "dash", "zsh", "ksh", "fish", "powershell", "pwsh"})
# The audit events that start a child process -> the indexes of (its program, its arguments or command line, its
# folder, its environment) among the event's arguments (None: the event gives none)
_CHILD_EVENTS = {"subprocess.Popen": (0, 1, 2, 3), "os.system": (None, 0, None, None),
                 "os.spawn": (1, 2, None, 3), "os.exec": (0, 1, None, 2), "os.posix_spawn": (0, 1, None, 2),
                 "os.startfile": (0, None, None, None), "os.startfile/2": (0, 2, 3, None),
                 "_winapi.CreateProcess": (0, 1, 2, None)}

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
_own_reads: set[Path] = set()    # a file this module is reading itself (_cached_code): not refused (_opened)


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
        except Changed:   # (the audit hook refused what a path hook read: a zip of the repository on sys.path)
            raise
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
    import's module body, exec, runpy) only when _Loader compiled it; no code is loaded from a file of the repository
    other than Python source (_opened, and the "import" event of an extension module, which names its file); and no
    child process runs a file of the repository with Python (_child)."""
    global _imports
    if event == "open" and args:
        _opened(args[0])
    elif event == "import":
        _imports += 1
        if len(args) > 1 and args[1] is not None:   # (_imp.create_dynamic: an extension module and its file)
            file = _code_file(_name(args[1]))
            if file is not None:
                _refuse(file, NATIVE)
    elif event == "exec" and args:
        code = args[0]
        if _ours.get(id(code)) is not code:
            file = _code_file(getattr(code, "co_filename", None))
            if file is not None:
                _refuse(file, OUTSIDE_LOADER)
    elif event in _CHILD_EVENTS:
        _child(event, args)


def _name(arg) -> str | None:
    """A file name as an audit event gives it (str, bytes, a path), as text; None for anything else (a descriptor)."""
    if isinstance(arg, str):
        return arg
    if isinstance(arg, (bytes, os.PathLike)):
        try:
            return os.fsdecode(arg)
        except (TypeError, ValueError):
            return None
    return None


def _opened(arg) -> None:
    """The "open" event (open, io.open_code, os.open): a file of the repository the import system or site would run
    code from other than Python source (_CODE_SUFFIXES), opened by anything but this module, is refused. The import
    system opens one only to run it (a sourceless module loaded by its location, a zipimporter's archive, a .pth file
    of site.addsitedir); _Finder opens Python source alone."""
    name = _name(arg)
    if name is None or not name.lower().endswith(_CODE_SUFFIXES):
        return
    file = _code_file(name)
    if file is not None and file not in _own_reads:
        _refuse(file, OPENED.format(suffix=file.suffix))


def _words(line) -> list[str]:
    """A command's words: a sequence's items, or a command line split at blanks outside quotes (Windows' and the
    shells' quoting alike, closely enough to find file names)."""
    if line is None:
        return []
    if isinstance(line, (str, bytes)):
        text = _name(line) or ""
        return [a or b or c for a, b, c in re.findall(r'"([^"]*)"|\'([^\']*)\'|(\S+)', text)]
    try:
        return [_name(w) or "" for w in line]
    except TypeError:
        return []


def _in_repository(module: str, folder: str, env) -> Path | None:
    """The file or folder of the repository that `python -m <module>` started in `folder` with `env` runs from: its
    top-level name as found in that folder or a folder of PYTHONPATH, which come first on the child's sys.path."""
    top = module.partition(".")[0]
    if not top.isidentifier():
        return None
    paths = ""
    if isinstance(env, dict):
        paths = _name(env.get("PYTHONPATH") or env.get(b"PYTHONPATH")) or ""
    elif env is None:
        paths = os.environ.get("PYTHONPATH", "")
    entries = [folder] + [os.path.join(folder, p) for p in paths.split(os.pathsep) if p]
    try:
        spec = importlib.machinery.PathFinder.find_spec(top, entries)
    except (ImportError, OSError, ValueError):
        return None
    for name in ([spec.origin] + list(spec.submodule_search_locations or [])) if spec is not None else []:
        file = _code_file(name)
        if file is not None:
            return file
    return None


def _python_runs(words: list[str], folder: str, env, depth: int = 0) -> tuple[Path, str] | None:
    """(The file of the repository, the words that name it) when the command `words` runs one with Python: a file with
    a script's suffix (_SCRIPT_SUFFIXES) or a -m module after a Python interpreter, or such a file as the program
    itself or under a shell (a script run by its first line or its suffix's association); a word that is itself a
    command line (cmd /c "...", sh -c '...') is read as one too. Code given as text (-c) is not followed."""
    python = shell = skip = False
    for i, word in enumerate(words):
        if skip:
            skip = False
            continue
        name = os.path.basename(word.replace("\\", "/")).lower()
        if _PYTHON.fullmatch(name) or word in (sys.executable, getattr(sys, "_base_executable", None)):
            python = True
            continue
        if i == 0 and name.removesuffix(".exe") in _SHELLS:
            shell = True
            continue
        if python and word == "-c":
            skip = True
            continue
        if python and word.startswith("-m"):
            module = word[2:] or (words[i + 1] if i + 1 < len(words) else "")
            skip = not word[2:]
            file = _in_repository(module, folder, env)
            if file is not None:
                return file, f"-m {module}"
            continue
        if (python or shell or i == 0) and word.lower().endswith(_SCRIPT_SUFFIXES):
            file = _code_file(os.path.join(folder, word))
            if file is not None:
                return file, word
        if depth < 2 and any(c.isspace() for c in word):
            found = _python_runs(_words(word), folder, env, depth + 1)
            if found is not None:
                return found
    return None


def _child(event: str, args: tuple) -> None:
    """A child-process event (_CHILD_EVENTS): a child that runs a file of the repository with Python is refused
    (_python_runs). Any other child (the compiler, git, a worker of a multiprocessing pool, which runs `-c` code of
    the standard library and then the program, under its own install()) is not."""
    def arg(i):
        return args[i] if i is not None and i < len(args) else None
    program, line, folder, env = (arg(i) for i in _CHILD_EVENTS[event])
    words = ([_name(program) or ""] if program is not None else []) + _words(line)
    found = _python_runs(words, _name(folder) or os.getcwd(), env)
    if found is not None:
        _refuse(found[0], CHILD.format(how=f"{event}, {found[1]}"))


def _cached_code(path: Path, module):
    """The code of the __pycache__ file of a module imported before install() when the import system takes that file
    for the source as it is now (CPython checks the source's size and modification second, or a hash it may be told to
    skip), else None: the import compiled the source."""
    cached = getattr(getattr(module, "__spec__", None), "cached", None)
    if not isinstance(cached, str):
        return None
    own = _resolved(cached)
    _own_reads.add(own)   # (this module's read, to compare: not refused, _opened)
    try:
        data, stat = Path(cached).read_bytes(), path.stat()
    except OSError:
        return None
    finally:
        _own_reads.discard(own)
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
    found: dict[Path, object] = {}
    for module in list(sys.modules.values()):
        file = _code_file(getattr(module, "__file__", None))
        if file is not None and not isinstance(getattr(module, "__loader__", None), _Loader):
            found.setdefault(file, module)
    for file in running:   # (a running file that is no module of sys.modules: its frame's code)
        found.setdefault(file, None)
    for file, module in found.items():
        if file in _imported:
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
    if strict:
        _before_install(caller)


def _only_docstring(data: bytes) -> bool:
    body = ast.parse(data).body
    return not body or (len(body) == 1 and isinstance(body[0], ast.Expr) and isinstance(body[0].value, ast.Constant)
                        and isinstance(body[0].value.value, str))


def _module_names(folder: Path) -> dict[str, Path]:
    """The top-level modules the import system can find in `folder` -> their files: a file with a module suffix (its
    name's case as FileFinder takes it, exact; the suffix's any, as on Windows) or a folder with an __init__ file."""
    suffixes = importlib.machinery.all_suffixes()
    found: dict[str, Path] = {}
    try:
        entries = os.listdir(folder)
    except OSError:
        return found
    for entry in entries:
        stem, dot, rest = entry.partition(".")
        if dot and f".{rest.lower()}" in suffixes:
            found.setdefault(stem, folder / entry)
        elif not dot:
            init = next((folder / entry / f"__init__{s}" for s in suffixes
                         if (folder / entry / f"__init__{s}").is_file()), None)
            if init is not None:
                found.setdefault(stem, init)
    return found


def _harmless(stmt: ast.stmt) -> bool:
    """A statement a program may have before install() (PRELUDE): one that runs no code of the repository."""
    if isinstance(stmt, ast.Expr) and isinstance(stmt.value, ast.Constant) and isinstance(stmt.value.value, str):
        return True
    if isinstance(stmt, ast.Import):
        return all(a.asname is None and (a.name.partition(".")[0] in sys.stdlib_module_names or a.name == __name__)
                   for a in stmt.names)
    if isinstance(stmt, ast.ImportFrom):
        if stmt.level or any(a.asname is not None or a.name == "*" for a in stmt.names):
            return False
        package, _, own = __name__.rpartition(".")
        return (stmt.module or "").partition(".")[0] in sys.stdlib_module_names or \
            (stmt.module == package and [a.name for a in stmt.names] == [own])
    return ast.dump(stmt) == _PATH_LINE


def _prelude_fault(data: bytes, frame) -> int | None:
    """The line of the program's first statement before its install() call that could run code of the repository
    (_harmless), or of that call when its own expression calls anything else; None when there is none. A call from
    inside a function: the function's first line (what ran before it is not read)."""
    if frame.f_code.co_name != "<module>":
        return frame.f_code.co_firstlineno
    line = frame.f_lineno
    for stmt in ast.parse(data).body:
        if stmt.lineno <= line <= stmt.end_lineno:
            call = stmt.value if isinstance(stmt, ast.Expr) else None
            ok = isinstance(call, ast.Call) and not any(isinstance(n, ast.Call) and n is not call
                                                        for n in ast.walk(stmt))
            return None if ok else stmt.lineno
        if not _harmless(stmt):
            return stmt.lineno
    return line


def _before_install(caller) -> None:
    """In the program (install(strict=True)): fail closed (Changed) unless no code of the repository besides this
    module and the program's own statements before its install() call ran before install(), when no record and no
    hook existed. Every other module of the repository imported by then holds at most a docstring (BEFORE: this
    module's package, tools/dread/__init__.py); no folder of the repository on sys.path holds a module named like one
    imported from elsewhere, which an import would have found first and run, whatever it left in sys.modules
    (SHADOW); and the program's statements before the call import only the standard library and this module, besides
    putting its own folder on sys.path (PRELUDE). The standard library and the packages run no code of the repository
    (none is a file of it)."""
    own = Path(__file__).resolve()
    program = _code_file(caller.f_code.co_filename)
    if isinstance(caller.f_globals.get("__loader__"), _Loader):
        program = None   # (imported under the hook: _Finder recorded it and the hook watched its statements)
    for module in list(sys.modules.values()):
        file = _code_file(getattr(module, "__file__", None))
        if file is None or file in (own, program) or isinstance(getattr(module, "__loader__", None), _Loader):
            continue
        data = _imported.get(file)
        if data is None or not _only_docstring(data):
            _refuse(file, BEFORE)
    names = {n.partition(".")[0] for n in list(sys.modules)} - {"__main__", "__mp_main__"}
    for entry in list(sys.path):
        folder = _code_file(entry or os.getcwd()) if isinstance(entry, str) else None
        if folder is None or not folder.is_dir():
            continue
        for name, file in sorted(_module_names(folder).items()):
            if name in names and _code_file(getattr(sys.modules.get(name), "__file__", None)) is None:
                _refuse(file, SHADOW.format(name=name))
    if program is not None:
        data = _imported.get(program)
        line = 1 if data is None else _prelude_fault(data, caller)
        if line is not None:
            _refuse(program, PRELUDE.format(line=line))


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
