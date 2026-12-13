#!/usr/bin/env python3
"""Give a function a readable name: the name map (data/names.csv), the function list and every hand-written use.

A name the binary does not carry is chosen by reading what the function does (name_source `inferred`, owner,
2026-11-14) and recorded with its reason in data/names.csv (tools/dread/names.py). This tool is the only way it
gets there: it writes the map's row, applies it to data/functions/ the way tools/gen_functions_csv.py does, and
replaces the old name in the code of every hand-written file (src/ and include/ outside the generated
directories, drafts/, port/). Comments and string literals are left alone: a NON_MATCHING note names a callee by
its address, and keeps doing so. Generated sources keep the placeholder (they are regenerated, and
tools/check.py and tools/port_link.py resolve both names to the one address).

A rename keeps the function where it is: the qualifier of the new name must be the scope the definition is
written in (namespaces, class, and a `Class::` on the definition's line). Making a free function a member, or
moving it to another class, is a change of signature: do it in the source first, with the class's layout batch.
Renaming a name the map already gave (a better reading, or a real name found later) works the same way.

`--revert` takes an inferred name back, the exact inverse of a rename: the map's row goes, the function list's row
is `fn_<addr>` with name_source `unknown` again, and every use in the code is spelled as the placeholder. Only a
name the map gave (name_source `inferred`) is reverted; one the binary carries is not this tool's to remove. The
map keeps reasons for the names it holds and no history, so the reason for a revert is printed, and belongs in
the commit and the pull request that carry it.

Which occurrences are the function's. Renaming from `fn_<addr>` is a plain replacement: the placeholder names
nothing else. Renaming from a readable name (a revert, or a second rename) is not: `Name` can also be a type, a
member, a local, a template parameter or another class's method. Such a rewrite is scoped (review finding T1,
2026-12-01). Each occurrence of the name's last component is first read as text: the function's own
declarations and definition, and uses qualified with its scope, are rewritten; a type, a variable, a parameter,
another scope's declaration or a use qualified with another scope is kept; the rest (unqualified uses, member
accesses, uses inside macros) is undecided. The project compiler then decides: with the declarations renamed, a
syntax-only build of every source that spells the name (and up to three includers of each header that does)
reports each genuine use as an unresolved name, which is rewritten in turn until the build is as clean as it was
before. An undecided occurrence the compiler accepts names something else and is kept. Last, every source that
compiled cleanly is compiled to an object before and after: the two must be the same, bytes, relocations and
symbols, once the function's own symbol is spelled as its placeholder (tools/objsame.py's records); otherwise
nothing is written. An occurrence no compile reached (a draft or port file that does not build with the project
flags, a header no source includes) stays undecided: it is listed and the command stops, unless `--by-hand`
says the person will edit those, or `--no-compile` was asked for (text rule only; then every undecided
occurrence is listed). A dry run compiles too (it writes the files and restores them). tools/rename_global.py
uses the same rewrite for a global's readable spellings, with a variable's text rule (`entity` VARIABLE).

Gates (CLAUDE.md, "Conventions"): a rename changes no code. After one, `python tools/check.py --version <ver>
--update` reports no REGRESSION (one is reported for an `O` function no source defines any more: a name check.py
cannot resolve) and `git diff data/functions/` shows only the renamed rows' name and name_source.
data/equivalence.csv's verdicts stay current (tools/equiv_test.py spells a mapped name as its placeholder in
its digest). `--check` (CI's policy job) verifies the map, that the function list carries it, and that no
hand-written code still uses a mapped function's old placeholder.

Usage:
  python tools/rename.py 0x7100219588 UnkRenderManager::ProjectToScreen --reason "projects a point through the view"
  python tools/rename.py 0x7100219588 ... --dry-run    # what would change, nothing written
  python tools/rename.py --revert 0x7100219588 --reason "the code does not support the name" [--dry-run]
  python tools/rename.py --revert 0x7100219588 --reason "..." --by-hand   # leave undecided occurrences to you
  python tools/rename.py --check                       # the map is valid, applied and complete; exit 1 if not
  python tools/rename.py --list                        # the map
Standard library only, no game data (the compiler step needs the project toolchain).
"""

from __future__ import annotations

import argparse
import bisect
import os
import posixpath
import re
import subprocess
import sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import changed_paths  # noqa: E402  (unquoted file lists: a non-ASCII name is read like any other)
import decl_check  # noqa: E402
from dread import functions  # noqa: E402
from dread import names  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
GENERATED_FILES = ("include/base/reflection/UnkClassGetters.h",)
TOOL_DIRS = ("tools/",)
SOURCES = (".cpp", ".cc", ".cxx")
INCLUDERS_PER_HEADER = 3
MAX_ROUNDS = 8


def hand_written(path: str) -> bool:
    """A file whose code people write: the sources and headers outside the generators' outputs, drafts and the
    port's own code."""
    if not path.endswith(decl_check.SUFFIXES) or path.startswith(decl_check.GENERATED) or path in GENERATED_FILES:
        return False
    return path.startswith(("src/", "include/", "drafts/", "port/"))


def tracked_files() -> list[str]:
    """The hand-written files in the working tree, tracked and untracked (not ignored), listed unquoted
    (tools/changed_paths.py): `git ls-files` text printed a non-ASCII name in quotes, which no `src/` prefix
    matched, so --check never read such a file. A name with a control character fails."""
    listed = changed_paths.files(ROOT, None, ("src", "include", "drafts", "port"))
    return [p for p in changed_paths.refuse_control(listed, "rename") if hand_written(p) and (ROOT / p).is_file()]


def read(path: str) -> str:
    """A file's text exactly as stored (line endings kept), so writing it back changes nothing else."""
    with open(ROOT / path, encoding="utf-8", newline="") as fh:
        return fh.read()


def write(path: str, text: str) -> None:
    with open(ROOT / path, "w", encoding="utf-8", newline="") as fh:
        fh.write(text)


def word(ident: str) -> re.Pattern:
    return re.compile(rf"(?<![\w$]){re.escape(ident)}(?![\w$])")


def code_spans(text: str):
    """(is_code, piece) for the text in order: comments and string or character literals are not code."""
    pos = 0
    for m in decl_check.LEXEMES.finditer(text):
        if m.start() > pos:
            yield True, text[pos:m.start()]
        yield False, m.group(0)
        pos = m.end()
    if pos < len(text):
        yield True, text[pos:]


def replace_in_code(text: str, old: str, new: str) -> tuple[str, int, int]:
    """(text with `old` replaced in its code, replacements, uses inside string literals)."""
    pat = word(old)
    out, count, literal = [], 0, 0
    for is_code, piece in code_spans(text):
        if is_code:
            piece, n = pat.subn(new, piece)
            count += n
        elif piece[0] in "\"'":
            literal += len(pat.findall(piece))
        out.append(piece)
    return "".join(out), count, literal


def uses_in_code(text: str, ident: str) -> int:
    pat = word(ident)
    return sum(len(pat.findall(p)) for is_code, p in code_spans(text) if is_code)


def literal_uses(text: str, ident: str) -> int:
    pat = word(ident)
    return sum(len(pat.findall(p)) for is_code, p in code_spans(text) if not is_code and p[0] in "\"'")


def definition_scopes(text: str, ident: str) -> list[str]:
    """The scopes (`ns::Class`, "" at global scope) of every definition of `ident` in the file: a line starting
    at column 0 with the name, optionally qualified, its parameter list, and then a body."""
    stripped = decl_check.strip(text)
    out = []
    head = re.compile(rf"^(?:[A-Za-z_][\w:<>,*& \t]*?[\s*&])?((?:[A-Za-z_]\w*::)*){re.escape(ident)}\s*\(", re.M)
    for m in head.finditer(stripped):
        depth, i = 1, m.end()
        while i < len(stripped) and depth:
            depth += {"(": 1, ")": -1}.get(stripped[i], 0)
            i += 1
        tail = re.match(r"[^;{}()]*", stripped[i:]).group(0)
        if i + len(tail) >= len(stripped) or stripped[i + len(tail)] != "{":
            continue
        written = m.group(1)[:-2] if m.group(1) else ""
        enclosing = [n for n in enclosing_scopes(stripped, m.start()) if n]
        out.append("::".join(enclosing + ([written] if written else [])))
    return out


def enclosing_scopes(stripped: str, offset: int) -> list[str]:
    """The namespace and class names open at `offset` of comment-stripped text (decl_check.classify)."""
    stack: list[tuple[str, str]] = []
    start = 0
    for m in re.finditer(r"[{};]", stripped[:offset]):
        c = m.group(0)
        if c == "{":
            stack.append(decl_check.classify(stripped[start:m.start()]))
        elif c == "}" and stack:
            stack.pop()
        start = m.end()
    return [n for k, n in stack if k in ("ns", "struct") and n != "(anonymous)"]


# --- Which occurrences of a readable name are the function's (review finding T1) -----------------------------

OWN, OTHER, UNSURE = "own", "other", "undecided"
# What is being renamed: a function (tools/rename.py) or a variable, a global of the original
# (tools/rename_global.py). The text rule differs (a variable's declaration is a declarator without a parameter
# list, and a variable is an operand: `a * g_x` is an expression); the compiler and object steps are the same.
FUNCTION, VARIABLE = "function", "variable"
# Alternative spellings of operators: after a name, they make it an operand, not a type.
OPERATOR_WORDS = frozenset("and or not and_eq or_eq not_eq bitand bitor xor xor_eq compl".split())
# Words that may follow a variable's declarator: not a sign that the name is a type.
NOT_TYPE_FOLLOWERS = frozenset("asm __asm__ __attribute__ alignas".split())
# Words after which a name is an expression, not a declarator.
EXPR_WORDS = frozenset("""return case else new delete throw sizeof alignof typeid decltype noexcept do goto and or
not co_return co_yield co_await operator if while for switch""".split())
TYPE_WORDS = frozenset("class struct union enum typename namespace".split())
QUAL_TAIL = re.compile(r"(::\s*)?((?:[A-Za-z_]\w*\s*::\s*)*)$")
USING = re.compile(r"\busing\s+namespace\b|\bnamespace\s+\w+\s*=")
BODY_QUALIFIER = re.compile(r"((?:[A-Za-z_]\w*\s*::\s*)+)~?[A-Za-z_]\w*\s*\(")


@dataclass
class Use:
    """One occurrence of the old identifier in a file's code."""
    path: str
    start: int           # offset of the identifier in the file's text
    qual_start: int      # offset of its written qualifier (== start when unqualified)
    verdict: str         # OWN, OTHER or UNSURE
    why: str
    fixed: bool = False  # a declaration or definition in the function's own scope: the compiler cannot overturn it
    flips: int = 0
    internal: bool = False  # declares a function with internal linkage (`static`, or in an anonymous namespace)


def comparable(text: str) -> str:
    """The text with comments, preprocessor lines and literals blanked, offsets and newlines kept."""
    s = decl_check.strip(text.replace("\r", " "))
    return decl_check.LEXEMES.sub(decl_check.blank, s)


def frames(s: str) -> list[tuple[int, int, str, str, str]]:
    """(open, close, kind, name, head) for every brace pair of blanked text; kind as decl_check.classify."""
    out, stack, start = [], [], 0
    for m in re.finditer(r"[{};]", s):
        c = m.group(0)
        if c == "{":
            kind, name = decl_check.classify(s[start:m.start()])
            stack.append([m.start(), len(s), kind, name, s[start:m.start()]])
        elif c == "}" and stack:
            f = stack.pop()
            f[1] = m.end()
            out.append(tuple(f))
        start = m.end()
    out += [tuple(f) for f in stack]
    return sorted(out)


def lookup_scopes(fs: list, offset: int) -> tuple[list[str], list[list[str]], bool, list[str]]:
    """At `offset`: the open namespaces and classes (outermost first), the classes an out-of-line member body
    looks into, whether it is inside a function body or initializer, and the open class names."""
    scope: list[str] = []
    bodies: list[list[str]] = []
    classes: list[str] = []
    in_body = False
    for o, c, kind, name, head in fs:
        if not o < offset < c:
            continue
        if kind in ("ns", "struct") and name != "(anonymous)":
            scope += name.split("::")
            if kind == "struct":
                classes.append(name)
        elif kind == "other":
            in_body = True
            m = BODY_QUALIFIER.search(" ".join(head.split()))
            if m:
                bodies.append(scope + re.findall(r"[A-Za-z_]\w*", m.group(1)))
    return scope, bodies, in_body, classes


def is_declarator(s: str, end: int) -> bool:
    """Does the text before `end` end in a type, so that the name after it is being declared?"""
    before = s[:end].rstrip()
    if before.endswith(">") and not before.endswith("->"):
        return True
    if before.endswith(("*", "&")):
        before = before.rstrip("*& \t\n")
        before = re.sub(r"\bconst\s*$", "", before).rstrip()
        if before.endswith(">") and not before.endswith("->"):
            return True
    m = re.search(r"([A-Za-z_]\w*)$", before)
    return bool(m) and m.group(1) not in EXPR_WORDS


def scope_kind(texts: dict[str, str], scope: str) -> str:
    """'namespace', 'class' or 'unknown': what the function's qualifier names, from the hand-written code."""
    if not scope:
        return "namespace"
    parts = scope.split("::")
    head = re.compile(rf"\b(?:struct|class|union|namespace)\s+(?:[\w:]+::)?{re.escape(parts[-1])}\b")
    found = set()
    for t in texts.values():
        if not head.search(t):
            continue
        fs = frames(comparable(t))
        for o, _, kind, name, _ in fs:
            if kind in ("ns", "struct") and name.split("::")[-1] == parts[-1]:
                outer, *_ = lookup_scopes(fs, o)
                if outer + name.split("::") == parts:
                    found.add("class" if kind == "struct" else "namespace")
    return found.pop() if len(found) == 1 else "unknown"


def classify(text: str, path: str, ident: str, scope: str, kind: str, entity: str = FUNCTION) -> list[Use]:
    """Every occurrence of `ident` in the file's code, with what the text says it is (`entity`: FUNCTION or
    VARIABLE, what the name being renamed is)."""
    s = comparable(text)
    target = scope.split("::") if scope else []
    fs = frames(s)
    using = bool(USING.search(s))
    pat = word(ident)
    found: list[tuple[int, int, str, str, bool]] = []
    pos = 0
    for is_code, piece in code_spans(text):
        if is_code:
            for m in pat.finditer(piece):
                found.append(classify_one(s, fs, pos + m.start(), ident, target, kind, using, entity))
        pos += len(piece)
    # A file that declares another entity of the same name may mean it by any unqualified use.
    shadowed = any(v == OTHER and shadow for _, _, v, _, shadow in found)
    out = []
    for start, qual_start, verdict, why, _ in found:
        fixed = why.startswith(("the declaration", "the definition"))
        if shadowed and verdict == UNSURE and qual_start == start:
            why += "; the file also declares something else of this name"
        internal = entity == FUNCTION and verdict == OWN and fixed and internal_linkage(s, fs, qual_start)
        out.append(Use(path, start, qual_start, verdict, why, fixed, internal=internal))
    return out


def internal_linkage(s: str, fs: list, qual_start: int) -> bool:
    """Whether the function declared at `qual_start` (blanked text) has internal linkage: it is inside an anonymous
    namespace, or its declaration says `static` outside any class (a `static` member is not file-local)."""
    open_ = [(kind, name) for o, c, kind, name, _ in fs if o < qual_start < c]
    if any(kind == "ns" and name == "(anonymous)" for kind, name in open_):
        return True
    if any(kind == "struct" for kind, _ in open_):
        return False
    head_start = max(s.rfind(c, 0, qual_start) for c in ";{}") + 1
    return bool(re.search(r"\bstatic\b", s[head_start:qual_start]))


INCLUDE_LINE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)


def _included(text: str, paths) -> set[str]:
    """The files among `paths` that `text` includes directly (`#include "x/y.h"` names a path ending in x/y.h)."""
    out = set()
    for inc in INCLUDE_LINE.findall(text):
        inc = inc.replace("\\", "/").lstrip("./")
        out |= {p for p in paths if p.replace("\\", "/") == inc or p.replace("\\", "/").endswith("/" + inc)}
    return out


def keep_file_local(uses: dict[str, list[Use]], log=print, use_compiler: bool = True,
                    texts: dict[str, str] | None = None) -> bool:
    """Review finding R2-8: a `static` or anonymous-namespace function of the renamed name, in a file that does not
    declare the renamed function, is another function, and is kept with every unqualified use in that file. The
    object comparison cannot see it (a function with internal linkage changes no external symbol, and at -O2 often
    leaves none), so the text decides here. When the function itself has internal linkage (no declaration of it
    anywhere is external), it is the file-local function of the one file that defines one; in two or more files
    the text cannot tell which, and False is returned (nothing may be written).

    A file sees a file-local function when it defines one or includes (directly, `texts` given) a header that
    does, and sees the function when it declares it or includes a header that does. A file that sees only the
    file-local one keeps every use. One that sees both and calls the name is the compiler's to settle (overload
    resolution); without the compiler (review of #1177) the text cannot tell which each call finds, and False is
    returned."""
    external = {p for p, us in uses.items() if any(u.verdict == OWN and u.fixed and not u.internal for u in us)}
    local = {p for p, us in uses.items() if any(u.internal for u in us)}
    if not external:
        if len(local) > 1:
            log(f"rename: a file-local function of this name is defined in {len(local)} files "
                f"({', '.join(sorted(local)[:5])}) and none declares it with external linkage: which one is the "
                "function, the text cannot tell; rename by hand")
            return False
        return True
    includes = {p: _included(t, uses) for p, t in (texts or {}).items() if p in uses}
    sees_local = local | {p for p in uses if includes.get(p, set()) & local}
    sees_external = external | {p for p in uses if includes.get(p, set()) & external}
    if not use_compiler:
        both = sorted(p for p in sees_local & sees_external
                      if any(not u.internal and not u.fixed and u.verdict in (OWN, UNSURE) for u in uses[p]))
        if both:
            log(f"rename: {', '.join(both[:5])} sees both a file-local function of this name and the function, and "
                "calls the name: which one each call finds, the text cannot tell; rename with the compiler or by hand")
            return False
    for p in sorted(sees_local - sees_external):
        for u in uses[p]:
            if u.internal:
                u.verdict, u.why, u.fixed = OTHER, "a file-local function of this name (static or in an anonymous " \
                                                   "namespace) in a file that does not declare the function", False
            elif u.verdict in (UNSURE, OWN):   # a use, qualified or not: the file-local function is what it finds
                u.verdict, u.why = OTHER, (f"{u.why}; the file defines (or includes) a file-local function of this "
                                           "name and does not declare the function")
    for p in sorted(local & sees_external):
        for u in uses[p]:
            if u.internal:
                u.verdict, u.why, u.fixed = OTHER, "a file-local function of this name (static or in an anonymous " \
                                                   "namespace), an overload beside the function", False
    return True


def classify_one(s: str, fs: list, o: int, ident: str, target: list[str], kind: str,
                 using: bool, entity: str = FUNCTION) -> tuple[int, int, str, str, bool]:
    """(start, qualifier start, verdict, why, declares another entity) for the occurrence at `o`."""
    if s[o:o + len(ident)] != ident:
        return o, o, UNSURE, "in a preprocessor line (a macro)", False
    window = s[max(0, o - 400):o]
    m = QUAL_TAIL.search(window)
    qual_start = o - len(window) + m.start()
    leading_global = bool(m.group(1))
    written = re.findall(r"[A-Za-z_]\w*", m.group(2))
    before = s[:qual_start].rstrip()
    after = s[o + len(ident):o + len(ident) + 120].lstrip()
    scope, bodies, in_body, classes = lookup_scopes(fs, o)
    qualified = leading_global or bool(written)
    if leading_global and before.endswith(">"):
        return o, qual_start, UNSURE, "qualified through a template", False
    if before.endswith("~") or (written and written[-1] == ident) or (not qualified and ident in
                                                                     [c.split("::")[-1] for c in classes]):
        return o, qual_start, OTHER, "a class's own name (constructor or destructor)", True
    if after.startswith("::"):
        return o, qual_start, OTHER, "a qualifier: a class or namespace of this name", True
    prev = re.search(r"([A-Za-z_]\w*)$", before)
    if prev and prev.group(1) in TYPE_WORDS:
        return o, qual_start, OTHER, f"names a type ({prev.group(1)})", True
    if entity == VARIABLE:
        found = classify_variable(s, o, ident, qual_start, before, after, written, leading_global, scope, in_body,
                                  target, kind)
        if found:
            return (o, qual_start, *found)
        return classify_use(o, qual_start, target, kind, using, leading_global, written, scope, bodies)
    if after.startswith("<") and not after.startswith(("<<", "<=")):
        return o, qual_start, OTHER, "a template", True
    if before.endswith((".", "->")) and not qualified:
        if kind == "namespace":
            return o, qual_start, OTHER, "a member of an object (the function is not a member)", False
        return o, qual_start, UNSURE, "a member access (the object's type decides)", False
    if before.endswith("*") and before[:-1].rstrip().endswith("(") and after.startswith(")"):
        return o, qual_start, OTHER, "declares a function pointer", True
    if re.match(r"(?:\*|&&?)\s*(?:const\b|[A-Za-z_>),])|[A-Za-z_]", after):
        return o, qual_start, OTHER, "used as a type", True
    if is_declarator(s, qual_start):
        if not after.startswith("("):
            return o, qual_start, OTHER, "declares a variable, parameter or member", True
        if in_body:
            return o, qual_start, UNSURE, "a declaration inside a body", False
        declared = (written if leading_global else scope + written)
        if declared == target:
            what = "the definition" if body_follows(s, o + len(ident)) else "the declaration"
            return o, qual_start, OWN, what, False
        return o, qual_start, OTHER, f"declares a function of scope {'::'.join(declared) or '(global)'}", True
    return classify_use(o, qual_start, target, kind, using, leading_global, written, scope, bodies)


def classify_use(o: int, qual_start: int, target: list[str], kind: str, using: bool, leading_global: bool,
                 written: list[str], scope: list[str], bodies: list[list[str]]) -> tuple[int, int, str, str, bool]:
    """An occurrence that declares nothing: decided by its qualifier and where it is."""
    qualified = leading_global or bool(written)
    if qualified:
        if leading_global:
            candidates = [written]
        else:
            candidates = [scope[:k] + written for k in range(len(scope), -1, -1)]
            candidates += [b[:k] + written for b in bodies for k in range(len(b), -1, -1)]
        if target in candidates:
            return o, qual_start, OWN, "qualified with its scope", False
        if using:
            return o, qual_start, UNSURE, "qualified, in a file with a using-directive or namespace alias", False
        return o, qual_start, OTHER, f"qualified with {'::'.join(written)}:: (another scope)", False
    if kind == "class":
        visible = scope[:len(target)] == target or any(b[:len(target)] == target for b in bodies)
        if not visible:
            return o, qual_start, OTHER, "unqualified, outside the class's members", False
    elif kind == "namespace":
        if scope[:len(target)] != target and not using:
            return o, qual_start, OTHER, f"unqualified, outside namespace {'::'.join(target)}", False
    return o, qual_start, UNSURE, "an unqualified use", False


def classify_variable(s: str, o: int, ident: str, qual_start: int, before: str, after: str, written: list[str],
                      leading_global: bool, scope: list[str], in_body: bool, target: list[str],
                      kind: str) -> tuple[str, str, bool] | None:
    """(verdict, why, declares another entity) when the text decides what a variable's name is here, or None for
    an occurrence that declares nothing (classify_use decides it).

    A global's spelling may also be a local, a parameter, a member or a type. A declarator is told from an
    operand by the token before it: a type's last word (`T g_x`) can only declare; `*`, `&` and `>` can also be
    operators (`a * g_x`, `a > g_x`), so they declare only at namespace or class scope outside an initializer, and
    are undecided inside a body or parentheses (the compiler decides)."""
    qualified = leading_global or bool(written)
    if before.endswith((".", "->")) and not qualified:
        if kind == "namespace":
            return OTHER, "a member of an object (the global is not a member)", False
        return UNSURE, "a member access (the object's type decides)", False
    follower = re.match(r"[A-Za-z_]\w*", after)
    if follower and follower.group(0) not in OPERATOR_WORDS | NOT_TYPE_FOLLOWERS:
        return OTHER, "used as a type", True
    if after.startswith("<") and not after.startswith(("<<", "<=")):
        return UNSURE, "a template, or a comparison", False
    head_start = max(s.rfind(c, 0, qual_start) for c in ";{}") + 1
    head = s[head_start:qual_start]
    flat = " ".join(head.replace("::", " ").replace("->", " ").split())
    flat = re.sub(r"\b(?:public|private|protected)\s*:", "", flat)
    in_parens = head.count("(") > head.count(")")
    in_template = bool(re.match(r"template\s*<", flat)) and flat.count("<") > flat.count(">")
    bare = flat
    while True:   # template arguments left out: their commas are not operators
        shorter = re.sub(r"<[^<>;={}]*>", " ", bare)
        if shorter == bare:
            break
        bare = shorter
    prev = re.search(r"([A-Za-z_]\w*)$", before)
    strong = bool(prev) and prev.group(1) not in EXPR_WORDS | OPERATOR_WORDS
    # `*`, `&` or `>` after a type's last word or a template's `>` (a unary `&g_x` or `*g_x` is an operand).
    typed = before.rstrip("*& \t\n") if before.endswith(("*", "&")) else before
    last = re.search(r"([A-Za-z_]\w*)$", typed)
    weak = (before.endswith(("*", "&", ">")) and not before.endswith("->")
            and ((typed.endswith(">") and not typed.endswith("->"))
                 or (bool(last) and last.group(1) not in EXPR_WORDS | OPERATOR_WORDS)))
    pointer = re.search(r"([A-Za-z_]\w*|[>*&])\s*\(\s*\*$", before)   # T (*g_x)(...): a function pointer
    if pointer and after.startswith(")") and pointer.group(1) not in EXPR_WORDS:
        strong, weak = True, False
    expression = bool(re.search(r"[=+\-/%|^!?:~,<>]", bare)) or bool(set(bare.split()) & EXPR_WORDS)
    if not (strong or weak) or (weak and expression):
        return None
    if in_template:
        return OTHER, "a template parameter", True
    if in_parens:
        if strong:
            return OTHER, "declares a parameter (or a variable in a condition)", True
        return UNSURE, "a parameter, or an operand in parentheses", False
    if in_body:
        if re.match(r"extern\b", flat):
            return UNSURE, "a block-scope extern declaration", False
        if strong:
            return OTHER, "declares a local variable", True
        return UNSURE, "a local declaration, or an operand", False
    declared = written if leading_global else scope + written
    if declared == target:
        return OWN, "the declaration", False
    return OTHER, f"declares a variable or member of scope {'::'.join(declared) or '(global)'}", True


def body_follows(s: str, end: int) -> bool:
    """After a parameter list starting at `end`: is the next `{` before any `;`?"""
    i = s.find("(", end)
    if i < 0:
        return False
    depth = 0
    while i < len(s):
        depth += {"(": 1, ")": -1}.get(s[i], 0)
        i += 1
        if depth == 0:
            break
    tail = re.match(r"[^;{}]*", s[i:]).group(0)
    return s[i + len(tail):i + len(tail) + 1] == "{"


def render(text: str, uses: list[Use], new: str, ident_len: int) -> tuple[str, dict[int, tuple[int, int, int, int]]]:
    """The text with every OWN use spelled `new`, and per use (by id) its (line, col, qual line, qual col) in
    the result (1-based, columns in bytes as the compiler counts them)."""
    out, pos, delta = [], 0, 0
    new_start: dict[int, tuple[int, int]] = {}
    for u in sorted(uses, key=lambda u: u.start):
        new_start[id(u)] = (u.start + delta, u.qual_start + delta)
        if u.verdict == OWN:
            out += [text[pos:u.start], new]
            pos = u.start + ident_len
            delta += len(new) - ident_len
    out.append(text[pos:])
    result = "".join(out)
    lines = [0] + [i + 1 for i, c in enumerate(result) if c == "\n"]

    def at(off: int) -> tuple[int, int]:
        n = bisect.bisect_right(lines, off) - 1
        return n + 1, len(result[lines[n]:off].encode("utf-8")) + 1
    return result, {k: (*at(a), *at(b)) for k, (a, b) in new_start.items()}


# --- The compiler: which undecided occurrences are uses, and are the objects the same ------------------------

DIAG = re.compile(r"^(.+?):(\d+):(\d+): (fatal error|error|warning|note): (.*)$")


def compiler_ready() -> bool:
    import buildcfg
    import fetch_toolchains
    return fetch_toolchains.clang_path(buildcfg.COMPILER).is_file()


def repo_path(p: str) -> str:
    """A diagnostic's file as a repository path: `src/a/../b.h` (an include by a relative path) is `src/b.h`."""
    p = p.replace("\\", "/")
    root = str(ROOT).replace("\\", "/")
    if p.lower().startswith(root.lower() + "/"):
        p = p[len(root) + 1:]
    return posixpath.normpath(p) if p else p


def syntax_check(paths: list[str]) -> dict[str, tuple[bool, list[list[tuple[str, int, int, str]]]]]:
    """path -> (fatal, error groups): each group an error's location and message, then its notes'."""
    import buildcfg
    import objsame

    def one(path: str):
        cmd = objsame.relative_command(buildcfg.cxx_command(ROOT / path, ROOT / "build" / "rename.o"), ROOT)
        i = cmd.index("-o")
        del cmd[i:i + 2]
        cmd.remove("-c")
        cmd += ["-fsyntax-only", "-ferror-limit=0", "-fno-caret-diagnostics", "-fno-color-diagnostics"]
        r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
        groups, fatal, current = [], False, None
        for line in r.stderr.splitlines():
            m = DIAG.match(line)
            if not m:
                continue
            loc = (repo_path(m.group(1)), int(m.group(2)), int(m.group(3)), m.group(5))
            if m.group(4) in ("error", "fatal error"):
                fatal |= m.group(4) == "fatal error"
                current = [loc]
                groups.append(current)
            elif m.group(4) == "note" and current is not None:
                current.append(loc)
            else:
                current = None
        if r.returncode != 0 and not groups:
            fatal = True
        return fatal, groups
    with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        return dict(zip(paths, pool.map(one, paths)))


def object_records(paths: list[str], tag: str) -> dict[str, dict]:
    """objsame's record (sections, relocations, defined symbols) of each source as it is on disk now."""
    import objsame
    return objsame.build_all(paths, ROOT / "build" / "rename" / tag, os.cpu_count() or 4)


def symbol_renamer(rows: list[dict], entity: str = FUNCTION):
    """Spell every symbol in a record string that names one of `rows` as its placeholder: a function's mangled
    name (names.SymbolNormaliser), or a global's plain or nested name (global_names.GlobalNames.normalise)."""
    if entity == VARIABLE:
        from dread import global_names
        mapped = global_names.GlobalNames(rows)

        def spell(s: str) -> str:
            # A global's address as a template argument is its mangled name inside another symbol's:
            # `L_Z13g_string_poolE` (or `_ZN...E` in a namespace).
            out, pos = [], 0
            for start, end, qualified in mangled_names(s):
                a = mapped.address(qualified)
                if a is not None and start >= pos:
                    ph = global_names.placeholder(a)
                    out += [s[pos:start], f"_Z{len(ph)}{ph}"]
                    pos = end
            s = "".join(out) + s[pos:]
            return re.sub(r"[A-Za-z_$][\w$]*", lambda m: mapped.normalise(m.group(0)), s)
        return spell
    norm = names.SymbolNormaliser(rows)
    return lambda s: re.sub(r"_Z[\w.$]*", lambda m: norm(m.group(0)), s)


def mangled_names(s: str):
    """(start, end, qualified name) of every `_Z<len><name>` and `_ZN<len><name>...E` in `s`, nested or not."""
    i = s.find("_Z")
    while i >= 0:
        j = i + 2
        nested = s.startswith("N", j)
        j += nested
        parts = []
        while j < len(s) and s[j].isdigit():
            k = j
            while k < len(s) and s[k].isdigit():
                k += 1
            n = int(s[j:k])
            if n == 0 or k + n > len(s):
                break
            parts.append(s[k:k + n])
            j = k + n
            if not nested:
                break
        if parts and not nested:
            yield i, j, parts[0]
        elif parts and s.startswith("E", j):
            yield i, j + 1, "::".join(parts)
        i = s.find("_Z", i + 2)


def object_differences(before: dict[str, dict], after: dict[str, dict], before_rows: list[dict],
                       after_rows: list[dict], entity: str = FUNCTION) -> list[str]:
    """Each source whose objects differ in anything but the renamed entity's own name, with what differs."""
    import objsame
    out = []
    for p in sorted(before):
        # Symbols with their binding (review finding R2-8): only the renamed entity's own global symbol may change
        # its name. A local symbol (a `static` or anonymous-namespace function or variable) whose name changed is
        # another entity renamed with it, which the normalised comparison below would accept.
        old_spell, new_spell = symbol_renamer(before_rows, entity), symbol_renamer(after_rows, entity)
        was = local_symbols(before[p], lambda s: new_spell(old_spell(s)))
        now = local_symbols(after[p], lambda s: new_spell(old_spell(s)))
        if was != now:
            gone, new = sorted(n for n, _ in was - now), sorted(n for n, _ in now - was)
            out.append(f"{p}: a local symbol changed its name ({', '.join(gone[:3]) or '-'} -> "
                       f"{', '.join(new[:3]) or '-'}): only the {entity}'s own global symbol may change")
            continue
        # A local symbol is never the renamed entity's (see above), so it is not respelled: a kept static of the
        # same name stays itself on both sides.
        keep = {n for n, _ in was}
        a = objsame.normalised(before[p], globals_only(symbol_renamer(before_rows, entity), keep))
        b = objsame.normalised(after[p], globals_only(symbol_renamer(after_rows, entity), keep))
        if a != b:
            out.append(f"{p}: {'; '.join(objsame.differences(a, b)) or 'objects differ'}")
    return out


STB_LOCAL = 0


def globals_only(spell, local_names: set[str]):
    """`spell` for every name but a local symbol's (a symbol, a relocation's target or a section named after one)."""
    import objsame

    def out(s: str) -> str:
        bare = s[len("section "):] if s.startswith("section ") else s
        m = objsame.mangled_part(bare)
        return s if bare in local_names or (m and m[1] in local_names) else spell(s)
    return out


def local_symbols(rec: dict, spell_section) -> set[tuple]:
    """(name as compiled, section) of an object record's defined symbols with local binding. The section's name is
    normalised (`spell_section`): a mapping symbol in the renamed function's own section stays the same symbol."""
    if "error" in rec:
        return set()
    return {(s[0], spell_section(s[1])) for s in rec.get("symbols", []) if len(s) > 5 and s[5] == STB_LOCAL}


def compile_set(texts: dict[str, str], uses: dict[str, list[Use]]) -> tuple[list[str], dict[str, list[str]]]:
    """The sources to build: every source with an occurrence, and up to INCLUDERS_PER_HEADER includers of each
    header with one (sources with occurrences first). Also header -> the chosen includers."""
    import baseline
    sources = {p for p in uses if p.endswith(SOURCES)}
    via: dict[str, list[str]] = {}
    for h in uses:
        if h.endswith(SOURCES):
            continue
        inc = sorted((f for f in baseline.includers(h) if f.endswith(SOURCES) and hand_written(f)),
                     key=lambda f: (f not in uses, f))
        via[h] = inc[:INCLUDERS_PER_HEADER]
        sources |= set(via[h])
    return sorted(sources), via


def settle(texts: dict[str, str], uses: dict[str, list[Use]], old: str, new: str,
           log) -> tuple[set[str], list[str], list[str]]:
    """Let the compiler decide the occurrences the text could not: build with the OWN ones renamed, rewrite the
    occurrences it cannot resolve, undo the ones it rejects, until nothing changes. The files are written while it
    runs and restored after. Returns (files the compiler reached, sources that built cleanly before, errors it
    could not place)."""
    sources, via = compile_set(texts, uses)
    for p in sources:
        texts.setdefault(p, read(p))
    base = syntax_check(sources)
    built = [p for p in sources if not base[p][0]]
    clean = [p for p in built if not base[p][1]]
    reached = set(built) | {h for h, inc in via.items() if set(inc) & set(built)}
    for p in sorted(set(sources) - set(built)):
        log(f"note: {p} does not build with the project flags; its occurrences are decided by the text alone")
    expected = Counter((src, g[0][0], g[0][1], g[0][3]) for src in built for g in base[src][1])
    unplaced: list[str] = []
    try:
        for _ in range(MAX_ROUNDS):
            where: dict[tuple[str, int, int], Use] = {}
            for p, us in uses.items():
                text, pos = render(texts[p], us, new, len(old))
                if text != texts[p]:
                    write(p, text)
                for u in us:
                    line, col, qline, qcol = pos[id(u)]
                    where[(p, line, col)] = u
                    where.setdefault((p, qline, qcol), u)
            diags = syntax_check(built)
            seen = Counter()
            flips, unplaced = 0, []
            for src in built:
                for g in diags[src][1]:
                    key = (src, g[0][0], g[0][1], g[0][3])
                    seen[key] += 1
                    if seen[key] <= expected[key]:
                        continue
                    # The error or one of its notes (a macro's expansion) is at an occurrence: decided by it.
                    hit = next((where[loc[:3]] for loc in g if loc[:3] in where), None)
                    if hit is None or hit.fixed or hit.flips:
                        unplaced.append(f"{g[0][0]}:{g[0][1]}:{g[0][2]}: {g[0][3]}")
                        continue
                    hit.flips += 1
                    flips += 1
                    if hit.verdict == OWN:
                        hit.verdict, hit.why = OTHER, f"the compiler rejects the function here ({g[0][3]})"
                    else:
                        hit.verdict, hit.why = OWN, "the compiler resolves it to the function"
            if not flips:
                break
    finally:
        for p in uses:
            write(p, texts[p])
    for p, us in uses.items():
        if p in reached:
            for u in us:
                if u.verdict == UNSURE:
                    u.verdict, u.why = OTHER, f"{u.why}; it builds without the function, so it is something else"
    return reached, clean, sorted(set(unplaced))


def scoped_rewrite(texts: dict[str, str], old_full: str, new_full: str, address: int, *, use_compiler: bool,
                   by_hand: bool, log=print, entity: str = FUNCTION) -> tuple[dict[str, str] | None, int]:
    """Rewrite the function's (or, with `entity` VARIABLE, the global's) own occurrences of `old_full`'s last
    component as `new_full`'s. `texts` are the files to look in, as on disk. Returns (changed files' new texts,
    uses rewritten), or (None, 0) when it stops: the reason has been printed."""
    scope, old = names.split(old_full)
    new = names.split(new_full)[1]
    if entity == FUNCTION and scope.split("::")[-1] == old:
        log(f"rename: {old_full} is a constructor: its name is its class's, which no rewrite of the code may "
            "change; do it by hand")
        return None, 0
    literals =[p for p, t in texts.items() if old in t and literal_uses(t, old)]
    if literals:
        log(f"note: {old} is spelled in string literals in {', '.join(literals[:5])}"
            f"{' and more' if len(literals) > 5 else ''}; literals are left alone (an asm label naming the function "
            "is renamed by hand)")
    kind = scope_kind(texts, scope)
    uses = {p: us for p, t in texts.items() if word(old).search(t)
            for us in [classify(t, p, old, scope, kind, entity)] if us}
    if entity == FUNCTION and not keep_file_local(uses, log, use_compiler, texts):
        return None, 0
    reached, clean, unplaced = set(), [], []
    if use_compiler:
        if not compiler_ready():
            log("rename: the project compiler is not installed (tools/fetch_toolchains.py); --no-compile uses the "
                "text rule alone")
            return None, 0
        reached, clean, unplaced = settle(texts, uses, old, new, log)
    kept = [(p, u) for p, us in uses.items() for u in us if u.verdict == OTHER]
    open_ = [(p, u) for p, us in uses.items() for u in us if u.verdict == UNSURE]
    for p, u in kept:
        log(f"kept {where_of(texts[p], p, u)}: {u.why}")
    for p, u in open_:
        log(f"UNDECIDED {where_of(texts[p], p, u)}: {u.why}")
    for e in unplaced:
        log(f"ERROR {e}")
    if unplaced:
        log("rename: the build has errors the rewrite cannot place: nothing written; rename by hand")
        return None, 0
    if open_ and not by_hand:
        log(f"rename: {len(open_)} occurrences are undecided: nothing written. Edit those by hand and give "
            "--by-hand to write the rest")
        return None, 0
    changed: dict[str, str] = {}
    total = 0
    for p, us in uses.items():
        text, _ = render(texts[p], us, new, len(old))
        n = sum(u.verdict == OWN for u in us)
        if n:
            changed[p] = text
            total += n
            log(f"{p}: {n}")
    log(f"{len(kept)} occurrences of {old} kept (not the {'function' if entity == FUNCTION else 'global'}), "
        f"{len(open_)} undecided")
    if use_compiler and clean and changed:
        rows = [{"address": f"{address:#x}", "name": n} for n in (old_full, new_full)]
        problems = verify_objects(clean, changed, texts, rows[:1], rows[1:], entity)
        for p in problems:
            log(f"CHANGED {p}")
        if problems:
            log(f"rename: the objects differ in more than the {entity}'s own name: nothing written; rename by hand")
            return None, 0
        log(f"objects: {len(clean)} sources compile to the same objects, apart from the {entity}'s own name")
    return changed, total


def verify_objects(paths: list[str], changed: dict[str, str], texts: dict[str, str], before_rows: list[dict],
                   after_rows: list[dict], entity: str = FUNCTION) -> list[str]:
    """Compile `paths` before and after the rewrite (written, then restored) and compare (tools/objsame.py)."""
    before = object_records(paths, "before")
    try:
        for p, t in changed.items():
            write(p, t)
        after = object_records(paths, "after")
    finally:
        for p in changed:
            write(p, texts[p])
    return object_differences(before, after, before_rows, after_rows, entity)


def where_of(text: str, path: str, u: Use) -> str:
    line = text.count("\n", 0, u.start) + 1
    col = u.start - (text.rfind("\n", 0, u.start) + 1) + 1
    return f"{path}:{line}:{col}"


# --- The commands --------------------------------------------------------------------------------------------

def rename(address: int, new: str, reason: str, dry_run: bool, use_compiler: bool = True,
           by_hand: bool = False) -> int:
    addr = f"{address:#x}"
    rows = functions.by_file()
    every = [r for frows in rows.values() for r in frows]
    row = next((r for r in every if r["address"] == addr), None)
    if row is None:
        return fail(f"{addr} is not a function of data/functions/")
    if row["status"] == "L":
        return fail(f"{addr} is library code (status L): it keeps the library's name")
    if row["name_source"] in names.GENERATED_SOURCES:
        return fail(f"{addr} is named by the binary: {row['name']} ({row['name_source']})")
    why = names.name_problem(new)
    if why:
        return fail(f"{new}: {why}")
    taken = [r["address"] for r in every if r["name"] == new and r["address"] != addr]
    if taken:
        return fail(f"{new} already names {', '.join(taken)}: tools/check.py resolves a name only when it is unique")
    if not reason.strip():
        return fail("a name needs its reason (--reason)")

    old = row["name"]
    old_qual, old_ident = names.split(old)
    new_qual, new_ident = names.split(new)
    placeholder = names.placeholder(address)

    texts = {p: read(p) for p in tracked_files()}
    if old_ident == placeholder:
        scopes = sorted({s for p, t in texts.items() if word(old_ident).search(t)
                         for s in definition_scopes(t, old_ident)})
    else:
        scopes = [old_qual]  # the map's name is the authority; another scope's definition is another function
    if len(scopes) > 1:
        return fail(f"{old_ident} is defined in more than one scope ({', '.join(s or '(global)' for s in scopes)})")
    if scopes and scopes[0] != new_qual:
        return fail(f"the definition is in scope {scopes[0] or '(global)'}, the new name in {new_qual or '(global)'}: "
                    "a rename keeps the scope (change the signature in the source first)")
    if not scopes:
        print(f"note: no hand-written definition of {old_ident}; the scope {new_qual or '(global)'} is taken as given")

    literals = [p for p, t in texts.items() if old_ident in t and literal_uses(t, old_ident)]
    if literals and old_ident == placeholder:
        return fail(f"{old_ident} is spelled in a string literal (an asm label?) in {', '.join(literals[:5])}: "
                    "rename by hand")
    if old_ident == placeholder:
        changed: dict[str, str] = {}
        total = 0
        for p, t in texts.items():
            out, n, _ = replace_in_code(t, old_ident, new_ident)
            if n:
                changed[p] = out
                total += n
                print(f"{p}: {n}")
    else:
        result, total = scoped_rewrite(texts, old, new, address, use_compiler=use_compiler, by_hand=by_hand)
        if result is None:
            return 1
        changed = result
    for p in tools_mentioning(old_ident):
        print(f"warning: {p} mentions {old_ident}; if it looks the function up by that name, make it use the address")

    mapped = [r for r in names.read() if r["address"] != addr]
    mapped.append({"address": addr, "name": new, "name_source": "inferred", "reason": " ".join(reason.split())})
    print(f"{addr}: {old} -> {new}, {total} uses in {len(changed)} files")
    if dry_run:
        print("dry run: nothing written")
        return 0
    for p, t in changed.items():
        write(p, t)
    names.write(mapped)
    for fname, frows in rows.items():
        if any(r["address"] == addr for r in frows):
            names.apply(frows, [m for m in mapped if m["address"] == addr])
            functions.write(fname, frows)
    print("next: python tools/check.py --version <ver> --update (no REGRESSION, and git diff data/functions/ shows "
          "only this row), python tools/decl_check.py --strict --base origin/main, python tools/rename.py --check")
    return 0


def tools_mentioning(ident: str) -> list[str]:
    """The tools whose text spells `ident`: one that looks a function up by name needs the address instead."""
    out = subprocess.run(["git", "ls-files", *TOOL_DIRS], cwd=ROOT, capture_output=True, text=True,
                         check=True).stdout.splitlines()
    return [p for p in out if p.endswith(".py") and word(ident).search((ROOT / p).read_text(encoding="utf-8"))]


def revert(address: int, reason: str, dry_run: bool, use_compiler: bool = True, by_hand: bool = False) -> int:
    """Take an inferred name back: the inverse of `rename`, in the map, the function list and the code."""
    addr = f"{address:#x}"
    rows = functions.by_file()
    every = [r for frows in rows.values() for r in frows]
    row = next((r for r in every if r["address"] == addr), None)
    if row is None:
        return fail(f"{addr} is not a function of data/functions/")
    placeholder = names.placeholder(address)
    old = row["name"]
    if row["name_source"] in names.GENERATED_SOURCES or row["status"] == "L":
        return fail(f"{addr} is named by the binary: {old} ({row['name_source']}); only an inferred name is reverted")
    if row["name_source"] not in names.SOURCES:
        return fail(f"{addr} has no name to revert: {old} ({row['name_source']})")
    mapped = names.read()
    if not any(r["address"] == addr for r in mapped):
        return fail(f"{addr} ({old}) has no row in data/names.csv: the function list and the map disagree "
                    "(python tools/rename.py --check)")
    if not reason.strip():
        return fail("a revert needs its reason (--reason)")

    old_ident = names.split(old)[1]
    texts = {p: read(p) for p in tracked_files()}
    for p, t in texts.items():
        if placeholder in t and uses_in_code(t, placeholder):
            return fail(f"{p} already uses {placeholder} beside {old_ident}: the rename was not complete "
                        "(python tools/rename.py --check)")
    changed, total = scoped_rewrite(texts, old, placeholder, address, use_compiler=use_compiler, by_hand=by_hand)
    if changed is None:
        return 1
    for p in tools_mentioning(old_ident):
        print(f"warning: {p} mentions {old_ident}; if it looks the function up by that name, make it use the address")

    print(f"{addr}: {old} -> {placeholder}, {total} uses in {len(changed)} files")
    print(f"reason: {' '.join(reason.split())}")
    if dry_run:
        print("dry run: nothing written")
        return 0
    for p, t in changed.items():
        write(p, t)
    names.write([r for r in mapped if r["address"] != addr])
    for fname, frows in rows.items():
        for r in frows:
            if r["address"] == addr:
                r["name"], r["name_source"] = placeholder, "unknown"
                functions.write(fname, frows)
    print("next: python tools/check.py --version <ver> --update (no REGRESSION, and git diff data/functions/ shows "
          "only this row), python tools/decl_check.py --strict --base origin/main, python tools/rename.py --check")
    return 0


def check() -> list[str]:
    """Every problem with the map: its rows, the function list carrying them, and code still using placeholders."""
    mapped = names.read()
    problems = names.row_problems(mapped)
    every = functions.rows()
    by_addr = {r["address"]: r for r in every}
    mapped_addr = {r["address"] for r in mapped}
    counts: dict[str, int] = {}
    for r in every:
        counts[r["name"]] = counts.get(r["name"], 0) + 1
    for r in mapped:
        f = by_addr.get(r["address"])
        if f is None:
            problems.append(f"{r['address']} ({r['name']}): not a function of data/functions/")
        elif (f["name"], f["name_source"]) != (r["name"], r["name_source"]):
            problems.append(f"{r['address']}: data/functions/ has {f['name']} ({f['name_source']}), the map "
                            f"{r['name']} ({r['name_source']}); rename with tools/rename.py, never by hand")
        elif counts.get(r["name"], 0) > 1:
            problems.append(f"{r['address']} ({r['name']}): the name is not unique in data/functions/")
    for r in every:
        if r["name_source"] in names.SOURCES and r["address"] not in mapped_addr:
            problems.append(f"{r['address']} ({r['name']}): name_source {r['name_source']} without a row in "
                            "data/names.csv")
    if mapped:
        stale = {names.placeholder(int(r["address"], 16)): r for r in mapped}
        pat = re.compile(r"(?<![\w$])fn_[0-9a-f]{10}(?![\w$])")
        for p in tracked_files():
            t = (ROOT / p).read_text(encoding="utf-8")
            for is_code, piece in code_spans(t):
                if not is_code:
                    continue
                for ph in sorted({m.group(0) for m in pat.finditer(piece)} & stale.keys()):
                    problems.append(f"{p}: still uses {ph}, which the map names {stale[ph]['name']} "
                                    "(tools/rename.py rewrites every use)")
    return sorted(set(problems))


def fail(msg: str) -> int:
    print(f"rename: {msg}", file=sys.stderr)
    return 1


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("address", nargs="?", help="the function's address (0x7100219588)")
    ap.add_argument("name", nargs="?", help="the new qualified name, without parameters")
    ap.add_argument("--reason", default="", help="one line: what the name is based on (required)")
    ap.add_argument("--dry-run", action="store_true",
                    help="print what would change; write nothing (the compiler step writes and restores the files)")
    ap.add_argument("--record-only", action="store_true",
                    help="write the map and function list only (the code was renamed by hand)")
    ap.add_argument("--revert", action="store_true",
                    help="take the address's inferred name back: fn_<addr> and name_source unknown again, in the "
                         "map, the function list and the code (no name argument)")
    ap.add_argument("--by-hand", action="store_true",
                    help="from a readable name: write the occurrences found to be the function's and leave the "
                         "listed undecided ones for you to edit")
    ap.add_argument("--no-compile", action="store_true",
                    help="from a readable name: decide by the text alone (no syntax build, no object comparison)")
    ap.add_argument("--check", action="store_true", help="verify the map, its application and its completeness")
    ap.add_argument("--list", action="store_true", help="print the map")
    args = ap.parse_args()
    changed_paths.safe_console()
    if args.check:
        problems = check()
        for p in problems:
            print(f"NAMES  {p}")
        print(f"rename --check: {len(names.read())} names in data/names.csv, {len(problems)} problems")
        return 1 if problems else 0
    if args.list:
        for r in names.read():
            print(f"{r['address']}  {r['name']}  ({r['name_source']}: {r['reason']})")
        return 0
    if args.revert:
        if not args.address or args.name or args.record_only:
            ap.error("--revert takes an address and --reason, and no name")
    elif not (args.address and args.name):
        ap.error("an address and a name, or --revert and an address, or --check, or --list")
    try:
        address = int(args.address, 16)
    except ValueError:
        ap.error(f"{args.address}: not a hex address")
    if args.revert:
        return revert(address, args.reason, args.dry_run, not args.no_compile, args.by_hand)
    if args.record_only:
        return record_only(address, args.name, args.reason, args.dry_run)
    return rename(address, args.name, args.reason, args.dry_run, not args.no_compile, args.by_hand)


def record_only(address: int, new: str, reason: str, dry_run: bool) -> int:
    """The map's row and the function list's, for a rename whose code was changed by hand."""
    addr = f"{address:#x}"
    why = names.name_problem(new)
    if why:
        return fail(f"{new}: {why}")
    if not reason.strip():
        return fail("a name needs its reason (--reason)")
    rows = functions.by_file()
    every = [r for frows in rows.values() for r in frows]
    row = next((r for r in every if r["address"] == addr), None)
    if row is None or row["status"] == "L" or row["name_source"] in names.GENERATED_SOURCES:
        return fail(f"{addr}: not a function the map can name")
    if any(r["name"] == new and r["address"] != addr for r in every):
        return fail(f"{new} is taken")
    mapped = [r for r in names.read() if r["address"] != addr]
    mapped.append({"address": addr, "name": new, "name_source": "inferred", "reason": " ".join(reason.split())})
    print(f"{addr}: {row['name']} -> {new} (recorded only)")
    if dry_run:
        return 0
    names.write(mapped)
    for fname, frows in rows.items():
        if any(r["address"] == addr for r in frows):
            names.apply(frows, [m for m in mapped if m["address"] == addr])
            functions.write(fname, frows)
    return 0


if __name__ == "__main__":
    sys.exit(main())
