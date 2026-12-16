"""Which tools/ modules a tool loads: its import graph, read from the source text (ast), never by importing.

Used where a list of files must cover what a tool runs: tools/check.py's diff cache key (the modules whose code
decides an object's diff, diff_inputs) and the tests that hold the workflows' path filters to check.py's inputs
(tools/tests/test_decomp_paths.py). Search roots are tools/ (each tool puts it on sys.path) and every directory a
module of the closure adds with `sys.path.insert(0, str(<its dir> / "name"))` (asmdiff.py adds tools/recon, whose
image.py it imports as `image`); a relative import (`from . import x`) from the importing file's folder. The standard
library and third-party packages are not followed. Standard library only.
"""

from __future__ import annotations

import ast
import os
from pathlib import Path

TOOLS = Path(__file__).resolve().parent.parent


def module_files(name: str, roots: list[Path]) -> set[Path]:
    """<root>/<name>.py or <root>/<name>/__init__.py for a dotted module name under any search root; empty for
    the standard library and third-party packages. Each part of the name matches a folder's entry in its exact case,
    as the import system's FileFinder takes it (Path.is_file alone ignores case on Windows: a stray tools/Capstone.py
    made `capstone` tools/'s, review of #1278, round 4); a file's suffix in any case, as FileFinder takes it there."""
    found = set()
    parts = name.split(".")
    for root in roots:
        base = root.joinpath(*parts)
        for p in (base.with_suffix(".py"), base / "__init__.py"):
            if p.is_file() and _exact(root, parts, p.name == "__init__.py"):
                found.add(p)
    return found


def _entries(folder: Path) -> set[str]:
    """`folder`'s entries, each file's suffix in lower case (FileFinder's cache on Windows)."""
    try:
        names = os.listdir(folder)
    except OSError:
        return set()
    return {f"{stem}{dot}{rest.lower()}" for stem, dot, rest in (n.partition(".") for n in names)}


def _exact(root: Path, parts: list[str], package: bool) -> bool:
    """Whether every folder of `parts` below `root`, and the module itself (<last>.py, or the folder <last> of a
    package), is an entry of its folder in exactly that case."""
    folder = root
    for i, part in enumerate(parts):
        last = i == len(parts) - 1
        if (part if package or not last else f"{part}.py") not in _entries(folder):
            return False
        folder = folder / part
    return True


def _scanned(tree: ast.AST) -> tuple[list[ast.Import | ast.ImportFrom], list[ast.Call]]:
    """One walk of `tree`: its import statements and its `sys.path.insert(...)` calls, at any depth."""
    imps, inserts = [], []
    for node in ast.walk(tree):
        if isinstance(node, (ast.Import, ast.ImportFrom)):
            imps.append(node)
        elif (isinstance(node, ast.Call) and isinstance(node.func, ast.Attribute) and node.func.attr == "insert"
                and ast.unparse(node.func.value) == "sys.path"):
            inserts.append(node)
    return imps, inserts


def _roots_of(path: Path, inserts: list[ast.Call]) -> set[Path]:
    roots = set()
    for node in inserts:
        for c in ast.walk(node):
            if isinstance(c, ast.Constant) and isinstance(c.value, str) and (path.parent / c.value).is_dir():
                roots.add((path.parent / c.value).resolve())
    return roots


def path_roots(path: Path, tree: ast.AST) -> set[Path]:
    """Directories a module puts on sys.path as `sys.path.insert(0, str(<its dir> / "name"))`."""
    return _roots_of(path, _scanned(tree)[1])


def imports(tree: ast.AST, roots: list[Path], path: Path | None = None) -> set[Path]:
    """The tools/ modules one file imports, at any depth of `tree`: function-level imports count unless the caller
    passes load_time(tree). `path`, the file's: its relative imports too (`from . import x`)."""
    return _files_of(_scanned(tree)[0], roots, path)


def _relative(node: ast.ImportFrom, path: Path) -> set[Path]:
    """The files a relative import (`from . import x`, `from ..a import b`) of the module file `path` loads: its
    package's folder (the file's, `level - 1` folders up), that package, the module named and each name as a
    submodule."""
    base = path.parent
    for _ in range(node.level - 1):
        base = base.parent
    found = module_files("__init__", [base])
    parts = node.module.split(".") if node.module else []
    for k in range(1, len(parts) + 1):
        found |= module_files(".".join(parts[:k]), [base])
    for alias in node.names:
        found |= module_files(".".join([*parts, alias.name]), [base])
    return found


def _files_of(statements: list[ast.Import | ast.ImportFrom], roots: list[Path], path: Path | None = None) -> set[Path]:
    found = set()
    for node in statements:
        if isinstance(node, ast.Import):
            for alias in node.names:
                parts = alias.name.split(".")
                for k in range(1, len(parts) + 1):  # `import a.b` loads a and a.b
                    found |= module_files(".".join(parts[:k]), roots)
        elif isinstance(node, ast.ImportFrom) and node.level:
            if path is not None:
                found |= _relative(node, path)
        elif isinstance(node, ast.ImportFrom) and node.module:
            parts = node.module.split(".")
            for k in range(1, len(parts) + 1):
                found |= module_files(".".join(parts[:k]), roots)
            for alias in node.names:  # `from dread import names` imports a submodule
                found |= module_files(f"{node.module}.{alias.name}", roots)
    return found


def load_time(tree: ast.Module) -> ast.Module:
    """The statements a module runs when it is imported: its body without function and class definitions."""
    return ast.Module(body=[n for n in tree.body
                            if not isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef))],
                      type_ignores=[])


_scans: dict[tuple[Path, str], tuple[list, list, list]] = {}   # (module, text) -> _scanned(tree), at load's imports


def closure(*starts: Path, at_load: bool = False, tools: Path = TOOLS, read=None,
            statements: list[ast.Import | ast.ImportFrom] | None = None, search: list[Path] | None = None) -> set[Path]:
    """`starts` and every tools/ module they import, transitively, relative imports included, as resolved paths.
    `at_load`: only the imports a module makes when it is loaded, not those inside its functions. `read(path) -> str`: a
    module's text (the key of a process's code: the text it imported, dread/loaded_code.text); the file's by default.
    `statements`, when given, gets the import statements of every module of it that it followed; `search`, the roots
    it found top-level modules in (tools/, then the folders its modules add). A module's text is parsed and walked once
    per process."""
    roots = [tools.resolve()]
    found: dict[Path, list[ast.Import | ast.ImportFrom]] = {}   # each module's import statements followed
    known: dict[Path, set[Path]] = {}   # each module's imports, resolved with the roots there are now
    more = {s.resolve() for s in starts}
    while more:  # until nothing changes: a root added late may resolve an import an earlier module made
        for q in more:
            text = read(q) if read is not None else q.read_text(encoding="utf-8")
            if (q, text) not in _scans:
                tree = ast.parse(text, str(q))
                _scans[(q, text)] = (*_scanned(tree), _scanned(load_time(tree))[0])
            imps, inserts, at_load_imps = _scans[(q, text)]
            found[q] = at_load_imps if at_load else imps
            added = sorted(_roots_of(q, inserts) - set(roots))
            if added:
                roots += added
                known.clear()
        for q, imps in found.items():
            if q not in known:
                known[q] = {p.resolve() for p in _files_of(imps, roots, q)}
        more = set().union(*known.values()) - found.keys()
    if statements is not None:
        statements += [s for q in sorted(found) for s in found[q]]
    if search is not None:
        search[:] = roots
    return set(found)


def function_imports(path: Path, tools: Path = TOOLS) -> set[Path]:
    """The tools/ modules `path` imports only inside its functions or classes (not when it is loaded)."""
    tree = ast.parse(path.read_text(encoding="utf-8"), str(path))
    roots = [tools.resolve(), *sorted(path_roots(path, tree))]
    at_load = imports(load_time(tree), roots, path)
    return {q.resolve() for q in imports(tree, roots, path) - at_load}
