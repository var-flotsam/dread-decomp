r"""The code a process runs, and the key of it: the bytes of each tools/ module as the process imported it.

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
site-packages: the main checkout's .venv, which a worktree reaches through a junction). What the rule refuses, each
refusal failing closed and naming the file and why:
- code that ran before install(), when no record and no hook existed (review of #1278, round 4: tools/dread/
  __init__.py ran a helper by its location). install() refuses: another module of the repository imported by then
  that holds more than a docstring (this one's package holds its docstring alone; BEFORE); a module, in a folder of
  the repository on sys.path, named like a module of sys.modules imported from elsewhere and not built in (a stray
  tools/argparse.py would have run in its place, whatever it then left in sys.modules; SHADOW); and a program whose
  statements before the call are not all its docstring, imports (with no `as`) of the standard library and of this
  module, and sys.path.insert(0, str(Path(__file__).resolve().parent)), as check.py's and name_check.py's are, or
  whose install() call is not a statement of its own at the top level calling nothing else (PRELUDE). It reads
  statements, not what they do: any other form is refused, sound or not;
- a module the import system would load from such a file other than from Python source (a sourceless .pyc in the
  legacy location, an extension module; a zip on sys.path, refused at the hook's "open" event, below): the finder
  refuses it (review of #1278, round 3: a stray tools/capstone.pyc shadowed the installed capstone for every lazy
  import, the key unchanged);
- code compiled from such a file and run by any other means than this module's loader (importlib.util.
  spec_from_file_location with exec_module, runpy, exec of a code object): the audit hook (sys.addaudithook) refuses
  its "exec" event;
- a file of such a name as the import system or site runs code from, opened by anything but this module (review of
  #1278, rounds 4 and 5: a .pyc, another worktree's __pycache__ file or a zip's .pyc run by spec_from_file_location,
  a SourcelessFileLoader or a zipimporter, a .pth file of site.addsitedir): the hook refuses the "open" event of a
  file of the repository whose name ends in .pyc .pyo .pyd .so .dll .zip .egg .whl or .pth, as written or as Windows
  reads it (_code_named: trailing dots and spaces taken away, or the file or the data stream of a name with a colon,
  as in x.zip. and x.zip::$DATA);
- native code loaded from such a file by its location: the hook refuses the "import" event of an extension module,
  which names its file, and the "ctypes.dlopen" event of a library ctypes loads from it (review of #1278, round 5);
- a child process that runs such a file with Python (review of #1278, rounds 4 and 5: a tools/ script run with
  sys.executable, under any suffix or none, as a folder or as a zip): the hook refuses a child-process event
  (subprocess.Popen, os.system, os.spawn*, os.exec*, os.posix_spawn, os.startfile, _winapi.CreateProcess) whose
  program, or the program of the command after a shell's /c or -c, is a Python interpreter (by its file name, or
  sys.executable) whose script resolves into the repository (its first argument after the options, as CPython parses
  them, whatever it names) or whose -m module the child would find there (in its folder or on PYTHONPATH); or whose
  program, so read, is a file of the repository whose resolved name has a script's suffix (.py .pyw .pyc .pyz .zip).
  Other children (the compiler, git, llvm-cxxfilt, the pool's workers, whose command runs `-c` code of the standard
  library) are not refused, nor a command with python as any other word (git grep python tools/x.py);
- a module of sys.modules whose file is such a file and was not recorded: verify(strict=True);
- a module the key's import graph does not reach (imported by a name built at run time, or from a folder put on
  sys.path in a form the graph does not follow): verify(strict=True), which also fails on whatever the hook refused
  when a caller swallowed the exception.
Outside the rule, disclosed:
- this module itself, the rule's root: it is in the key, but an edit of it can run anything before its checks, and
  code that tampers with its state in the process (its records, sys.meta_path, the hook's tables) is not detected;
- the packages outside tools/ are keyed by their distributions' versions, not their bytes (an in-place edit of
  site-packages), and one imported only by a name built at run time (importlib.import_module("pip"); route
  string_import_third_party) is not keyed;
- code made from a file's text or bytes and run under another name than the file's path: exec(Path(...).read_text())
  (route exec_text), marshal.loads of a file's bytes, code objects run without exec (types.FunctionType over a
  compiled module's constants);
- a zipimporter or a sourceless loader over a file named with another suffix (routes zipimporter_other_suffix and
  pyc_other_suffix: tools/helpers.bin; also a named data stream such as x.txt:s, or a link so named);
- a library ctypes is not given by a path into the repository: one found by its bare name (ctypes.CDLL("helper.dll")
  after os.add_dll_directory on a folder of the repository, or with such a folder on PATH: the "ctypes.dlopen" event
  names only helper.dll, which _code_file looks for from the current folder), or one loaded by kernel32's LoadLibraryW
  and handed to ctypes.CDLL as a handle (no event names its file);
- a file of the repository named in a form Path.resolve keeps as written, so that _code_file does not take it for the
  repository's: a \\?\ or \\?\GLOBALROOT\??\ prefix, or an admin share (\\localhost\C$\...). Each refusal above that
  goes by a file's place passes under such a name;
- a module of the repository that an import before install() tries, that does its work and then raises ImportError,
  so that nothing is left in sys.modules for SHADOW to see (route pre_install_failed_shadow: a stray tools/fcntl.py,
  which check.py's `import subprocess` tries on Windows); and so a sitecustomize.py of the repository that hides
  itself the same way, run by site in a pool's worker before its install() when keyed code put its folder on
  PYTHONPATH;
- a child process that runs code of the repository without its command naming it as above: code given as text
  (`python -c "import x"`); an interpreter under a name the hook does not know (python3.12t), or started by another
  program or a launcher prefix (env, nice, timeout, start, uv run, PowerShell's &); a shell command whose first word
  is not the interpreter: a compound one (cmd /c "cd tools && python x.py") or one behind a VAR=1 prefix, call or
  exec; a shell's command in a form _shell_command does not follow (bash -c -- <cmd>, bash -c -x <cmd>, cmd /c
  joined to its program, PowerShell with a prefix of -Command such as -Comm or with no -Command) or after a shell
  option other than /c or -c; a Windows command line with a quotation mark or an apostrophe inside an option's value
  (-X a"), which _split reads otherwise than Windows does (an apostrophe as a quote, list2cmdline's backslash escape
  not read); a script without a script's suffix run as the program by its first line (#!), or a .pyzw file run by its
  association (pyw.exe; .pyzw is not among _SCRIPT_SUFFIXES); a -m module found through PYTHONPATH given in a mapping
  other than a dict (env=os.environ) or under another case of its name (PythonPath, the same variable on Windows), or
  through sys.path entries the child takes from elsewhere than its folder and PYTHONPATH;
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
LIBRARY = "a native library ctypes loaded (ctypes.dlopen): no key of the code holds it (take the file out)"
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
# other than Python source; the "open" audit event of one is refused (_opened, _code_named)
_CODE_SUFFIXES = (".pyc", ".pyo", ".pyd", ".so", ".dll", ".zip", ".egg", ".whl", ".pth")
# A file run with Python by its suffix's association when it is a command's program (a script, a zipapp)
_SCRIPT_SUFFIXES = (".py", ".pyw", ".pyc", ".pyz", ".zip")
# A Python interpreter's file name (python, python3.12, pythonw, py, pyw, with .exe or not), and the shells
_PYTHON = re.compile(r"(?:python(?:\d+(?:\.\d+)*)?w?|pyw?)(?:\.exe)?")
_SHELLS = frozenset({"cmd", "sh", "bash", "dash", "zsh", "ksh", "fish", "powershell", "pwsh"})
# CPython's short options that take an argument, joined or the next word (Python/getopt.c); -c and -m end the options
_OPTION_ARGUMENT = "cmWX"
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
    """The audit hook (sys.addaudithook). It refuses: the "exec" event of code compiled from a file of the repository
    (an import's module body, exec, runpy) that _Loader did not compile; the "open" event of a file of the repository
    named as code, opened by anything but this module (_opened); the "import" event of an extension module whose file,
    as the event names it, is the repository's; the "ctypes.dlopen" event of a library whose name, as given to ctypes,
    resolves into the repository (_code_file); and a child-process event (_CHILD_EVENTS) whose command runs a file of
    the repository with Python in a form _child_runs reads (_child). Code loaded, and children started, any other way
    pass it: the module docstring lists those known."""
    global _imports
    if event == "open" and args:
        _opened(args[0])
    elif event == "import":
        _imports += 1
        if len(args) > 1 and args[1] is not None:   # (_imp.create_dynamic: an extension module and its file)
            file = _code_file(_name(args[1]))
            if file is not None:
                _refuse(file, NATIVE)
    elif event == "ctypes.dlopen" and args:   # (the library's name as given to ctypes)
        file = _code_file(_name(args[0]))
        if file is not None:
            _refuse(file, LIBRARY)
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


def _code_named(name: str) -> bool:
    """Whether the file name `name` ends in a suffix of _CODE_SUFFIXES as written or as Windows reads it: its last
    part with its trailing dots and spaces taken away, or that part's file or data stream alone (x.zip., x.zip::$DATA,
    x.zip:s, x.txt:s.zip:$DATA). A test of the name, not of the file it resolves to: resolving every file a run opens
    would cost a file system call each."""
    last = re.split(r"[\\/]", os.path.splitdrive(name)[1])[-1].lower()
    forms = [last, *last.split(":")[:2]]
    return any(f.endswith(_CODE_SUFFIXES) or f.rstrip(". ").endswith(_CODE_SUFFIXES) for f in forms)


def _opened(arg) -> None:
    """The "open" event (open, io.open_code, os.open): a file of the repository named as the import system or site
    would run code from other than Python source (_code_named), opened by anything but this module, is refused. The
    import system opens one only to run it (a sourceless module loaded by its location, a zipimporter's archive, a .pth
    file of site.addsitedir); _Finder opens Python source alone."""
    name = _name(arg)
    if name is None or not _code_named(name):
        return
    file = _code_file(name)
    if file is not None and file not in _own_reads:
        _refuse(file, OPENED.format(suffix=file.suffix))


def _split(text: str) -> list[tuple[str, int]]:
    """A command line's words, each with the offset just after it: split at blanks outside quotes, the quotes taken
    away (Windows' and the shells' quoting alike, closely enough to find a program and a file name)."""
    spans: list[tuple[str, int]] = []
    word: list[str] = []
    quote, started = None, False
    for i, c in enumerate(text):
        if quote is not None:
            if c == quote:
                quote = None
            else:
                word.append(c)
        elif c in "\"'":
            quote, started = c, True
        elif c.isspace():
            if started:
                spans.append(("".join(word), i))
                word, started = [], False
        else:
            word.append(c)
            started = True
    if started:
        spans.append(("".join(word), len(text)))
    return spans


def _script(args: list[str]) -> tuple[str, str] | None:
    """What a Python interpreter given the arguments `args` runs, as CPython's option parser finds it: ("-c", its code),
    ("-m", its module) or ("", its script: the first argument that is no option, whatever it names: a file, a folder
    with __main__.py, a zip); None when it runs its standard input. Short options may be grouped (-Bm, -Ic); -c, -m, -W
    and -X take an argument, joined or the next word; -- ends the options."""
    i = 0
    while i < len(args):
        word, i = args[i], i + 1
        if word == "--":
            break
        if not word.startswith("-") or word == "-":
            return None if word == "-" else ("", word)
        if word.startswith("--"):
            i += word == "--check-hash-based-pycs"   # (CPython's one long option with an argument)
            continue
        for j, letter in enumerate(word[1:], 2):
            if letter in _OPTION_ARGUMENT:
                value = word[j:]
                if not value:
                    value, i = (args[i] if i < len(args) else ""), i + 1
                if letter in "cm":
                    return f"-{letter}", value
                break
    return ("", args[i]) if i < len(args) and args[i] != "-" else None


def _shell_command(shell: str, spans: list[tuple[str, int | None]], line: str | None):
    """The command a shell runs, as a command line or words: after cmd's /c, /k or /r, or PowerShell's -c or -Command,
    the rest of its command line as written (`line`; one pair of quotes around it taken away, as cmd does) or of its
    words; after a sh-style shell's -c (alone or among grouped letters), its next word. None when no such option comes
    among its options, before its first other word."""
    windows = shell in ("cmd", "powershell", "pwsh")   # (options with / as well as -; a sh-style one, - or +)
    skip = False
    for k, (word, end) in enumerate(spans[1:], 1):
        if skip:
            skip = False
            continue
        flag = word.lower()
        if (shell == "cmd" and flag in ("/c", "/k", "/r")) or \
                (shell in ("powershell", "pwsh") and flag in ("-c", "-command", "/c", "/command")):
            if line is not None and end is not None:
                rest = line[end:].strip()
                return rest[1:-1] if len(rest) > 1 and rest[0] == rest[-1] == '"' else rest
            rest = [w for w, _ in spans[k + 1:]]
            return rest[0] if len(rest) == 1 else rest
        if not windows and re.fullmatch(r"-[A-Za-z]*c[A-Za-z]*", word):
            return spans[k + 1][0] if k + 1 < len(spans) else None
        if not word.startswith(("-", "/") if windows else ("-", "+")):
            return None
        skip = word in ("-o", "+o", "-O", "+O")   # (a sh option's name)
    return None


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


def _python_runs(command, folder: str, env, program: str | None = None,
                 depth: int = 0) -> tuple[Path, str] | None:
    """(The file of the repository, the words that name it) when `command` (a command line, or its words) runs one
    with Python. Its program is its first word, or `program` when an event gives that apart (the first word is then
    the name the child sees). A Python interpreter as the program (by its file name, or sys.executable): its script
    (_script), refused when it resolves into the repository, whatever its suffix, or its -m module when the child would
    find it there (_in_repository); code given as text (-c) is not followed. A shell: the command after its /c or -c
    (_shell_command), read the same way. A file of the repository whose resolved name has a script's suffix
    (_SCRIPT_SUFFIXES): that file, run by its suffix's association. Any other program, and a Python interpreter in any
    other place among the words (git grep python x.py), runs no file of the repository with Python here."""
    line = command if isinstance(command, str) else None
    spans = _split(line) if line is not None else [(w, None) for w in command]
    words = [w for w, _ in spans]
    words[:1] = [program] if program is not None else words[:1]
    if not words:
        return None
    first = words[0]
    name = os.path.basename(first.replace("\\", "/")).lower()
    if _PYTHON.fullmatch(name) or first in (sys.executable, getattr(sys, "_base_executable", None)):
        found = _script(words[1:])
        if found is None or found[0] == "-c":
            return None
        if found[0] == "-m":
            file = _in_repository(found[1], folder, env)
            return None if file is None else (file, f"-m {found[1]}")
        file = _code_file(os.path.abspath(os.path.join(folder, found[1])))
        return None if file is None else (file, found[1])
    shell = name.removesuffix(".exe")
    if shell in _SHELLS:
        inner = _shell_command(shell, spans, line) if depth < 2 else None
        return None if not inner else _python_runs(inner, folder, env, depth=depth + 1)
    file = _code_file(os.path.abspath(os.path.join(folder, first)))
    return (file, first) if file is not None and file.suffix.lower() in _SCRIPT_SUFFIXES else None


def _command(arg) -> str | list[str]:
    """A command as an audit event gives it: a command line as text, or its words."""
    if arg is None:
        return []
    if isinstance(arg, (str, bytes, os.PathLike)):
        return _name(arg) or ""
    try:
        return [_name(w) or "" for w in arg]
    except TypeError:
        return []


def _child_runs(event: str, args: tuple) -> tuple[Path, str] | None:
    """_python_runs of the child a child-process event (_CHILD_EVENTS) starts."""
    def arg(i):
        return args[i] if i is not None and i < len(args) else None
    program, line, folder, env = (arg(i) for i in _CHILD_EVENTS[event])
    command = _command(line)
    if event == "os.startfile/2":   # (its arguments come without a name for the program: one put first)
        command = '"" ' + command if isinstance(command, str) else [""] + command
    return _python_runs(command, _name(folder) or os.getcwd(), env, None if program is None else _name(program) or "")


def _child(event: str, args: tuple) -> None:
    """A child-process event (_CHILD_EVENTS): a child whose command runs a file of the repository with Python as
    _python_runs reads it (_child_runs) is refused. Any other child (the compiler, git, a worker of a multiprocessing pool, which runs `-c` code of
    the standard library and then the program, under its own install()) is not."""
    found = _child_runs(event, args)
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
    worker of its pool, `__mp_main__`): the rule's refusals raise (Changed) from now on, besides being recorded, and
    install() checks what ran before it (_before_install: BEFORE, SHADOW and PRELUDE, raising on the first)."""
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
    of sys.modules imported from elsewhere and not built in, which an import would have found first and run, whatever
    it left in sys.modules (SHADOW: one whose import failed left no name there, and is not seen); and the program's statements before the call import only the standard library and this module, besides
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
    # (a built-in module's name is exempt: the import system finds it before any file, so no file runs in its place)
    names = {n.partition(".")[0] for n in list(sys.modules)} - {"__main__", "__mp_main__"} - \
        set(sys.builtin_module_names)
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
