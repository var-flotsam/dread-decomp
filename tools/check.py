#!/usr/bin/env python3
"""Build every source in src/ with the project toolchain and check it against the original.

Function status codes follow zeldaret/botw (nx-decomp-tools); see docs/references.md:
  O  matching                 (byte-identical, relocated fields masked)
  m  non-matching (minor)     source annotated `// NON_MATCHING(minor): <reason>`
  M  non-matching (major)     source annotated `// NON_MATCHING(major): <reason>`, or
                              `// NON_MATCHING(functional): <reason>` (tier 3, with a current `behaves` verdict)
  W  work in progress         compiled, does not match, not annotated
  U  not decompiled           (set by tools/gen_functions_csv.py)
  L  library                  (set by tools/gen_functions_csv.py; --update never changes it)

An annotation applies to the next function definition after it (a line starting
at column 0 with `name(`). A compiled symbol maps to an original function by
`fn_<addr>` in its name, or by its demangled name when that name is unique in
data/functions/ (which carries the names data/names.csv gives, tools/rename.py). A function
that was O and that no source defines any more is a REGRESSION too: its definition is gone,
or has a name that maps to nothing.

Relocation targets: a function whose bytes match is O only if every relocation it
carries names the original's target too (asmdiff.check_relocs). A relocation's symbol
resolves to an original address when it is defined in the same object (through the
mapping above), when its demangled name is `fn_<addr>` or `g_unk_<addr>` (the older
`unk_<addr>` too; in any namespace: callee::, folded::, noret::) or a global's name in
data/global_names.csv (tools/rename_global.py), when it is a constructor or
destructor whose declaration names its address (Clang 9 ignores an asm label on one;
tools/dread/asm_labels.py reads the declaration), when that name is unique in data/functions/, when it is a
C runtime symbol the compiler names (__cxa_atexit, __dso_handle: tools/dread/runtime_symbols.py), when it is a
class's vtable that data/vtable_addresses.csv records (derived by agreement: tools/gen_vtable_addresses.py), when
it is an inline constructor's or destructor's out-of-line copy that data/special_copies.csv records and the
object's own copy matches the recorded function, relocations included (tools/dread/special_copies.py,
verified_copies), or when the last component of a qualified name is by itself a name unique in data/functions/;
the address plus the addend must equal what the original encodes
(BL/B offset, ADRP+lo12 address, or the GOT slot's RELATIVE relocation). Imports are
compared by name through the original's PLT stub or GOT slot. A GOT reference is read through a cell inside the
original's .got only (data/got_bounds.csv, asmdiff.Original.got_bounds): a pointer variable elsewhere that holds the
same address is a RELOC line, and so is a plain reference (adrp + add or a load, paired or not) to an address in
the GOT (kind `got-direct`; tools/name_check.py lists targets read through two cells, GOT-SLOTS). An object our object defines that a reference resolves to
must lie in the same part of the original (asmdiff.REGIONS): the segment map tells only the read-only segment from
the writable one (whose initialized part holds .data.rel.ro, .got, .init_array and .data alike) and its zero-filled
rest. The content of a string literal and of a constant-pool entry (a floating-point or vector constant, a switch's
lookup table) must equal the original's at the address its instructions encode, in its read-only segment (the same
bytes in the writable segment are another object), and so must a
switch's jump table in the function's own read-only section, with every entry inside the function
(kind `jumptable`; asmdiff.jump_table), and a switch's value lookup table in plain .rodata on the owner's three
conditions (kind `valuetable`; asmdiff.value_table: the compiler's private table for the function, the original's
bytes equal over every entry the compare allows, and nothing else of the original reaching it). A reference to a guard variable or a function-local static of an
inline function (weak in every unit that inlines it, so no name can carry its address) is verified across
the tree instead (tools/dread/inline_statics.py, kind `static`): the original's address is in writable data
(a guard in .bss), every matching function naming the symbol encodes the same address, it agrees with
data/inline_statics.csv (which --update keeps, and a run without it requires), at least two functions name
it, and no other symbol or named global of the tree stands for that address. A disagreement or an unrecorded
address prints `STATIC  <name>  <why>` and fails the run; a symbol failing the other conditions prints
`STATIC-UNVERIFIED` (the first few per reason) and stays unchecked. A reference to a static or guard of a
function that is not inline (local to that function's object; a getter's descriptor where another function of
its unit folds the getter's call into its result) is compared with what that function itself encodes for it in
the original, when the function maps to an address and matches with no wrong relocation (inline_statics.owned):
a different address is a RELOC line (kind `static`); the agreeing references, the function's own with them, count
as `static` once the conditions above other than the record and the guard's order hold (at least two functions,
writable data, no other symbol or named global there); otherwise they stay unchecked. When the function's own
references name two addresses for one of its statics, each of them is a RELOC line (kind `static`) and
`STATIC  <addr>  <name>: its own function names it at ...` fails the run. The initial value of a function-local
static or guard our object defines is compared with the original's object at the address a matching function
encodes for it, the static of an inline function and a function's own alike (static_values,
asmdiff.compare_static): the same kind of memory, the same bytes, each relocated field naming the same target; a
difference is a RELOC line of kind `static-value` on that function. One tag, one function: an address that a tag
(`<Tag>_fn_<addr>` in a scope or template argument, asmdiff.symbol_match) gives to two functions of the tree,
defined or referenced, or to a function and another definition there, prints `TAG  <addr>  <names>` and fails the
run (tag_conflicts; the identification samples are left out, as for DUPLICATE). Each run also writes what that rule
and the tree-wide checks below (the statics' agreement, instance calls, destructors) read of every source to
build/check/<version>/tag_index.json (write_tag_index), so that tools/trymatch.py can hold one object to the same
rules and to its ceiling without a pass over the tree (object_tag_findings, object_checks). A call or jump to a template
instance whose symbol resolves to no address (reloc_ceiling.is_template_call; the instance is usually defined in
another object, a generated one) is compared across the tree instead (owner, 2026-12-11: no ceiling class; issue
#1188): when every definition of that linker name in src/ maps to one address and matches with no wrong relocation
(instance_definitions; a definition whose own instance calls are wrong is left out, verify_instances), the
original's branch target must be that address (kind `instance`; another address is a RELOC line of that kind);
otherwise the call stays unchecked, of class template-call. A function-local static registered for destruction at
exit (owner, 2026-12-10: no ceiling class; issue #1174) is verified too (tools/dread/exit_registrations.py traces each
call to __cxa_atexit back to the destructor in x0 and the static in x1; exit_registrations_of, with_destructors,
with_registrations): when the call is checked, the destructor resolves to the original's (by its name, or else by its
own matched definition in the tree, as an instance is; another address is a RELOC line of kind `destructor`), and the
static and its guard pass the per-site checks of 2026-12-08 with one user as their only shortcoming, their references
count as checked (kind `registered`); otherwise they stay unchecked. Other section-relative references (wide strings, local data, a jump table whose dispatch is not decoded),
conditional branches and symbols that do not resolve are counted as unchecked, never as a mismatch, except a
call to a constructor or destructor that the object does not define and whose address nothing names (kind
`special`).
The unchecked count is a ratchet (data/reloc_ceiling.csv, tools/dread/reloc_ceiling.py): per function and kind,
a generated function's under its own `generated:<addr>` row, it may not rise above its ceiling. A rise prints
`UNCHECKED  <addr>  <name>  <kind> <n> > ceiling <c>: <use> <target>, ...` and fails the run: give each target a
name that resolves to its address. --update lowers a ceiling when its count falls and never raises one.
--raise-reloc-ceiling <addr> --reloc-class <class>[,...] --raise-why <text> does (the coordinator, never a worker;
owner, 2026-12-04 and 2026-12-08), only when every unchecked reference of the function falls in a class
data/reloc_classes.csv approves and --reloc-class names, and every per-site check it can make passes
(reloc_ceiling.classify); an own-table reference also needs --own-table-compared <evidence> (check.py cannot compare
a table with the original's): otherwise it prints `REFUSED  <addr>  <name>: <why>`, raises nothing for that function,
and fails the run. A raised row records the classes, any evidence, who (git's user.name), the date and the why in
its `reason` column. Every run then checks each row's reason against what classify finds for the function now:
`CEILING-REASON  <scope>  <kind>: <why>` fails a reason with an item it cannot read, an unapproved class, or other
classes or counts (--update rewrites the classes of a row whose references only fell). tools/ceiling_check.py prints
every raise in the policy job.
Each mismatch prints one
line, `RELOC  <addr>  <symbol> -> original <target>  +<offset>  <kind>  <source>`, and
the function is demoted from O to W (m/M when annotated), so a RELOC line on a
function that was O is also a REGRESSION. Generated sources are held to the same rule:
every generator verifies its candidates with asmdiff.diff_object(strict=True), so a RELOC
line in a generated file is a generator regression (fix the generator and regenerate, never
the output). REPORT_ONLY below can exempt top-level src/ directories temporarily; it is
empty. `--no-reloc` skips the check.

Caches (build/check/<version>/, next to each object): a source is recompiled only when its
compile command, the compiler's own bytes, or the content of any file in its dependency list (clang -MD: the
source and every header it includes, system headers too) or of the object itself differs from the last
build, or a file is added or taken away under a name one of those files looks up (#include, __has_include,
#pragma dependency), in a folder clang looks in for it (the dependency list names only the files clang opened,
not the lookups that found none, such as a header added beside the source under a name found in include/ until
then: include_key) (`<obj>.inputs.json`). An object whose
lookups cannot be recorded (include_key) is compiled every time. The key is the same in every worktree that has
the same files, since worktrees share build/ (a junction): clang runs in the repository's root, every path inside
the repository it is given or reports is written relative to that root (compile_command, key_path), so neither
the key nor the object names the worktree; a path outside the repository (the compiler, libc++'s headers) stays
absolute and exact.
DREAD_CHECK_CACHE=<folder> puts the caches (and the lock) in <folder>/<version>/ instead of build/check/
(tests and one-off measurements only: such a run shares nothing with the others). An object's diff is reused
only when the object's bytes, every input all objects' diffs read whole (diff_inputs: the code that runs before a
diff is made, which is all of this file but the verdicts and the report (POST_DIFF, and run() after diff_all), with
the tools/ modules that code calls and every module they import, and of a module it imports but never calls what
importing it runs, diff_source; the original module and its function sizes; the toolchain that reads and demangles
objects; the tables of data/ the resolution reads; the special members' declarations; --no-reloc) and every name the
object's own diff looked up in data/functions/, with what it found there (NameLookups: a lookup that found nothing
included), are the same as when it was computed. So a rename re-diffs only the objects that looked up the old or the
new name, and an edit of the verdicts or the report re-diffs nothing. The code in the key is the code this process
imported (tools/dread/loaded_code.py), not the files when the key is taken after the lock's wait, and a run that
imports a module of the key later with other bytes keeps none of its diffs (exit 1, "run it again"). What the key
leaves out is left out only while nothing in the key can reach it (code_plan: by a name, a decorator, a base class or
a way of reaching code by a string, DYNAMIC), and is watched while diffs are made: a start of it before diff_all
returns stops the run (LeftOutRan). The last DIFF_SLOTS diffs of an object are
kept (`<obj>.diff.json`, the newest, which tools/progress.py and others read; `<obj>.diff-1.json`, `<obj>.diff-2.json`,
the ones before it), so going back to a branch or an input reuses its diff, by renaming files. Objects still to diff
are diffed in a pool of --jobs processes (diff_all, DiffSetup), each of which loads the function list, the original
and the tables itself and refuses to work unless they give this run's key. Everything a verdict reads besides the
object's own diff
(statuses, annotations, the relocation ceiling, data/equivalence.csv, data/inline_statics.csv, the other
objects' diffs for the tree-wide checks) is read again by every run: statuses are always derived afresh from the
diff and the source's annotations. `--no-cache` rebuilds and rediffs everything (the nightly run does), refreshing
both caches and dropping the older diffs. A run in which every source compiled
then deletes the cached results of sources that exist in no worktree sharing the cache and not in origin/main
(tools/dread/check_orphans.py), and prints `orphans: <n> cached results pruned`.

One run at a time: a run holds build/check/<version>/check.lock (tools/dread/runlock.py) from start to end, since
two checkouts can share build/ (a junction or link) and two runs writing one cache corrupt it. Another run waits,
saying every 30 seconds who holds it, and exits with status 3 after --wait minutes (default 30). A lock whose
process is gone is taken over with a note. On Windows a run's compilers die with it (runlock.contain_children, a
kill-on-close job object), so a run that was killed leaves none writing into the cache that the next run took
over. Cache files are written to a temporary file and replaced, and the
replace is retried for a few seconds while another process has the file open (Windows).

Verified equivalence (tier 2 of CLAUDE.md's completion): data/equivalence.csv holds the verdicts of
tools/equiv_test.py, each with the digest of the code it judged. A `proved` row (tier 2, owner 2026-12-01: only a
proof grants it), a `tested` row (the emulator test alone) or a `behaves` row (tools/equiv_test.py --any-kind)
whose function is still defined in src/ with the row's status (m, or M for `behaves`) and rules, but whose code no
longer has that digest, prints `EQUIV-DEMOTE  <addr>  <why>`, and --update rewrites it as `stale`
(equiv_test.demote(); owner, 2026-12-15, the friction audit's package 13): tools/progress.py counts a row by its
verdict and rules, not its digest, so a warning alone would leave it counted. Neither line fails the check; the
self-hosted check compares the committed data/equivalence.csv with what --update writes, as it does data/functions/.
Judge the function again (tools/equiv_test.py --write <file>) to win the verdict back. Every other way a claim row
does not describe the tree (its function's status is another, it was judged under rules no longer current, a
current `behaves` row's function is not marked NON_MATCHING(functional)), and a function marked
NON_MATCHING(functional) without a `behaves` row, prints `EQUIV-STALE  <addr>  <why>` and does not fail the check
(owner, 2026-12-15, decision 7: the functional lines are reports): none counts as done, and of them only the
unmarked current `behaves` row counts in a figure, the functional one, its verdict being about today's code. A row
that still says `pass` (the verdict before RULES 6, tier 2 whether proved or only tested), and a claim row whose
digest is of an older format (equiv_test.DIGEST) and not of today's code, print `EQUIV  <addr>  <why>` and fail
the check: `tools/equiv_test.py --restamp --write` rewrites the second when its code is unchanged, which a demotion
would lose. A `fail`,
`inconclusive` or `stale` row of a function that is a byte match now, or that no source defines, prints
`EQUIV-PRUNE  <addr>  <why>` and does not fail the check (it claims nothing): tools/equiv_test.py --prune --write
takes such rows out without judging anything. A function marked NON_MATCHING(minor) with no row at all, or only a
`stale` one, prints `EQUIV-UNJUDGED  <addr>` (the first 10, then a count of them all) and does not fail the check:
the mark alone counts as tier 3 (tools/equiv_test.py --minor --unjudged --write judges them).
A function that matches (O) but still carries a `// NON_MATCHING(...)` note prints `NOTE-STALE  <addr>` and does
not fail the check: the note says something the source no longer is; take it out (a comment-only change).

Wrong addresses in functions that do not match (tools/ref_check.py): the relocation check above needs
matching bytes, so a non-matching function is compared as a set: what it calls and refers to against what
the original function calls and refers to. A global named after a GOT slot, and a call or a global the
original never has in a function whose difference is registers-only, print `REFS  <addr>  <what>`, as does such
a call or global in any function marked NON_MATCHING(minor) unless its note names it (the address or the import's
name): `minor` claims the same behaviour, and the difference has to be accounted for in words. A warning since
2026-12-15 (the friction audit's package 13), not a failure: a non-matching function counts as done only by a
`proved` verdict, whose proofs need each call and reference to name the original's target. Other differences of
the sets are for `python tools/ref_check.py` to list.

Usage:
  python tools/check.py --version 2.1.0            # report; exit 1 if an O function regressed or a function is defined in two files
  python tools/check.py --version 2.1.0 --update   # also write O/m/M/W into data/functions/, lower data/reloc_ceiling.csv,
                                                   # record data/inline_statics.csv
  python tools/check.py --version 2.1.0 --update --raise-reloc-ceiling 0x71... --reloc-class own-static --raise-why "..."
                                                   # the coordinator only: raise one function's ceiling, by class
  python tools/check.py --version 2.1.0 --no-reloc # bytes only, as before the relocation check
  python tools/check.py --version 2.1.0 --no-cache # rebuild and rediff every source
  python tools/check.py --compile-only             # compile every source, no dump needed (hosted CI)
  python tools/check.py --version 2.1.0 --wait 0   # exit 3 at once if another run holds the cache
"""

from __future__ import annotations

import argparse
import ast
import copy
import dataclasses
import functools
import hashlib
import json
import os
import re
import subprocess
import sys
import threading
import time
from collections import Counter
from pathlib import Path
from typing import NamedTuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
# First: the bytes of each tools/ module as this process imports it, which the diff key holds (diff_source), not the files
# as they are when the key is taken, after the lock's wait (review of #1278).
from dread import loaded_code  # noqa: E402
loaded_code.install()
import asmdiff  # noqa: E402
from dread import (asm_labels, capstone_pin, check_orphans, exit_registrations, functions, global_names,  # noqa: E402
                   import_graph, inline_statics, reloc_ceiling, runlock, runtime_symbols, special_copies,
                   vtable_addresses)
import buildcfg  # noqa: E402
import equiv_test  # noqa: E402
import hostenv  # noqa: E402
import ref_check  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
CXXFILT = hostenv.cxxfilt()
COMPILER = buildcfg.COMPILER  # project toolchain and flags: tools/buildcfg.py

ANNOTATION = re.compile(r"//\s*NON_MATCHING\((minor|major|functional)\)")
DEFINITION = re.compile(r"^[A-Za-z_][\w:<>,\*& ]*?\b([A-Za-z_][\w:]*)\s*\(")
# Top-level src/ directories whose relocation mismatches are reported but do not demote. Empty
# since 2026-10-24: the generators verify relocation targets themselves and the Phase 3 samples
# were corrected. Name a directory here only as a temporary measure while a generator is fixed.
REPORT_ONLY: tuple[str, ...] = ()
# Bump when the layout of <obj>.inputs.json changes (3: root-relative paths, the compiler's digest, the header lookups).
CACHE_VERSION = 3
# Part of every diff's key (diff_inputs) and of each cached diff (read_slot): bump it to drop every cached diff at
# once, as a change to the code that makes or judges one does already (diff_source). 1: the names an object looked
# up, the older diffs, the key without the verdicts and the report of this file. 2: the labels of the object's own
# generated source, which it read (asm_labels.Labels.take_outside).
DIFF_CACHE_VERSION = 2
DIFF_SLOTS = 3    # diffs kept per object: the newest in <obj>.diff.json, the ones before it in <obj>.diff-<k>.json
CACHE_ENV = "DREAD_CHECK_CACHE"   # the folder that holds the per-version caches instead of build/check (cache_dir)
DIFF_CHUNK = 256  # objects diffed per llvm-cxxfilt call (at most; diff_all makes them smaller to share a pool's work)
POOL_MIN = 256    # fewer objects to diff than this are diffed in this process: a pool's workers each load the function
#                   list, the original and the tables first (DiffSetup), several seconds
WINDOWS_POOL_MAX = 61   # the most processes ProcessPoolExecutor takes on Windows (pool_size)
HANDOFF = "diff-handoff.*.pickle"   # in cache_dir(version): a run's labels for its pool's workers (DiffSetup.handoff)
# The Phase 3 identification samples (under src/) overlap other sources by design: not counted as definitions,
# duplicates or tag conflicts (run(), tag_findings; tools/trymatch.py leaves them out the same way).
SAMPLE_DIRS = ("compiler_id", "flag_id", "atk_id")
TAG_INDEX = "tag_index.json"   # in cache_dir(version): write_tag_index, read_tag_index


def annotations(src: Path, functional: bool = False) -> dict[str, str]:
    """Map function name (last component of the qualified name) -> 'm' or 'M' (functional counts as M; with
    `functional`, only the NON_MATCHING(functional) ones, as 'F')."""
    out, pending = {}, None
    for line in src.read_text(encoding="utf-8").splitlines():
        a = ANNOTATION.search(line)
        if a:
            pending = {"minor": "m", "major": "M", "functional": "F" if functional else "M"}[a.group(1)]
            continue
        d = DEFINITION.match(line)
        if d and pending and not line.rstrip().endswith(";"):
            if not functional or pending == "F":
                out[d.group(1).split("::")[-1]] = pending
            pending = None
    return out


def minor_notes(src: Path) -> dict[str, str]:
    """Map function name (last component) -> the text of its NON_MATCHING(minor) note: the comment lines
    from the annotation down to the definition."""
    out: dict[str, str] = {}
    pending: list[str] | None = None
    for line in src.read_text(encoding="utf-8").splitlines():
        a = ANNOTATION.search(line)
        if a:
            pending = [line] if a.group(1) == "minor" else None
            continue
        if pending is not None and line.lstrip().startswith("//"):
            pending.append(line)
            continue
        d = DEFINITION.match(line)
        if d and pending is not None and not line.rstrip().endswith(";"):
            out[d.group(1).split("::")[-1]] = "\n".join(pending)
            pending = None
    return out


def load_csv() -> tuple[dict[str, dict], dict[str, list[dict]]]:
    files = functions.by_file()
    rows = {r["address"]: r for frows in files.values() for r in frows}
    return rows, files


# Demangling (one llvm-cxxfilt call per batch) and parameter stripping live in asmdiff, which the
# generators use through asmdiff.diff_object(strict=True); these are the same functions.
demangle = asmdiff.demangle
strip_params = asmdiff.strip_params


def cache_dir(version: str) -> Path:
    """build/check/<version>, or <DREAD_CHECK_CACHE>/<version> (a relative folder is under the repository)."""
    other = os.environ.get(CACHE_ENV)
    return ROOT / other / version if other else ROOT / "build" / "check" / version   # (ROOT / an absolute path: the path)


def object_path(version: str, src: Path) -> Path:
    return cache_dir(version) / src.relative_to(ROOT / "src").with_suffix(".o")


def sample_dirs() -> list[Path]:
    """The identification samples' directories (SAMPLE_DIRS), as tag_conflicts' `skip` takes them."""
    return [ROOT / "src" / d for d in SAMPLE_DIRS]


def repo_rel(path: Path) -> str:
    """A source as check.py names it in a line: relative to the repository, with forward slashes; a path outside the
    repository (a scratch file tools/trymatch.py builds) as given."""
    try:
        return path.relative_to(ROOT).as_posix()
    except ValueError:
        return path.as_posix()


def digest(path: Path) -> str | None:
    """sha256 of a file's content, None when it cannot be read."""
    try:
        return hashlib.sha256(path.read_bytes()).hexdigest()
    except OSError:
        return None


_input_digests: dict[str, str | None] = {}


def new_run() -> None:
    """Forget what this run has read of the compile inputs (input_digest, includes_of, search_path, found_by): the
    tests' next `run`."""
    for cache in (_input_digests, _input_includes, _search_paths, _is_file, _found):
        cache.clear()


def input_digest(path: str, scan: bool = True) -> str | None:
    """digest() of a compile input (a file's own path: input_file), computed once per run: sources, headers and the
    compiler do not change while check.py runs (objects do, and use digest()). With `scan` (not for the compiler),
    the same read gives includes_of."""
    if path not in _input_digests:
        try:
            data = Path(path).read_bytes()
        except OSError:
            _input_digests[path] = None
        else:
            if scan and path not in _input_includes:
                _input_includes[path] = scan_includes(data)
            _input_digests[path] = hashlib.sha256(data).hexdigest()
    return _input_digests[path]


def key_path(path: str, root: Path | None = None) -> str:
    """A path as the compile cache's key names it: inside the repository (`root`, default ROOT), relative to it with
    forward slashes, so that two worktrees with the same files give the same key; outside it, absolute and exact
    but for normalization (os.path.normpath). A relative path is relative to the root, where clang runs
    (compile_command). Lexical: orig/ and build/, links in a worktree, are inside it; a sibling folder whose name
    begins with the root's (dread-decomp-other beside dread-decomp) is not."""
    base = os.path.normpath(str(root or ROOT))
    full = os.path.normpath(os.path.join(base, path))
    head = os.path.normcase(base).rstrip(os.sep) + os.sep
    if os.path.normcase(full).startswith(head):
        return full[len(head):].replace(os.sep, "/")
    return full


def input_file(key: str, root: Path | None = None) -> str:
    """The file a key_path names."""
    return key if os.path.isabs(key) else os.path.join(str(root or ROOT), key)


def compile_command(src: Path, obj: Path, root: Path | None = None) -> list[str]:
    """buildcfg.cxx_command as check.py runs it, in the repository's root: every argument that is an absolute path
    inside the repository (the source, the object, the include folders under include/ and lib/) is written
    relative to the root (key_path), so that the command, the dependency list clang writes and the object (which
    holds a path only through __FILE__) are the same in every worktree. Every other argument stays as it is."""
    out = []
    for a in buildcfg.cxx_command(src, obj):
        k = key_path(a, root) if os.path.isabs(a) else a
        out.append(a if os.path.isabs(k) else k)
    return out


def compiler_digest(cmd: list[str], root: Path | None = None) -> str | None:
    """The digest of the compiler a command runs (its first word): the key's compiler identity besides its path."""
    return input_digest(input_file(cmd[0], root), scan=False)


def run_compiler(args: list[str], **kw) -> subprocess.CompletedProcess:
    """subprocess.run in the repository's root, with the compiler (args[0], a key_path) named by its full path: a
    relative program path would be found from this process's folder on Windows, not from cwd."""
    return subprocess.run(args, executable=input_file(args[0]), cwd=ROOT, capture_output=True, text=True, **kw)


# Where a compile looked for a header and found none: the dependency list names only the files clang opened, so the
# key also holds where each lookup an input can make finds its file (include_key). The scan reads a file as clang's
# first steps leave it (logical_text, without_comments) and errs towards seeing too much: a directive anywhere in a
# line, in a comment it keeps or a disabled #if branch too, is recorded (that costs only a compile), and a lookup
# whose name it cannot read refuses the object (Includes.unknown). Trigraphs are not replaced: include_key refuses a
# command that can turn them on (unmodelled).
BOM = b"\xef\xbb\xbf"
SPLICE = re.compile(rb"\\[ \t\f\v]*\n")   # backslash-newline; clang allows spaces between, with a warning
COMMENT_START = re.compile(rb"/[/*]")
# Before a comment on its line, what may make clang read `//` or `/*` as text: a literal's or a header name's
# opening, or #error and #warning, whose message clang reads to the line's end as it is (without_comments).
TEXT_START = re.compile(rb"[\"'<]|\b(?:error|warning)\b")
RAW_STRING = re.compile(rb"(?<![\w$])(?:u8|u|U|L)?R\"")   # not after a letter, digit, _ or $: no identifier or
#                                                          number then has the R
NOT_PLAIN_IN_ANGLES = re.compile(rb"/[/*]|[\"'\\]")   # what a header name <...> must not hold to end at its first >
#                                                       as plain text does
GAP = rb"(?:[ \t\f\v\0]|/\*.*?\*/)*"      # whitespace (NUL is whitespace to clang) and block comments, which may span
#                                           lines
GAP_RE = re.compile(GAP, re.S)
DIRECTIVE = re.compile(rb"(?:#|%:)" + GAP + rb"(?:include_next|include|import)\b", re.S)   # `%:` is `#`
HAS_INCLUDE = re.compile(rb"\b__has_include(?:_next)?\b")
# `#if defined(__has_include)`, `#ifndef __has_include`, `#define __has_include(...) 0`: not a lookup.
NOT_A_LOOKUP = re.compile(rb"\b(?:defined" + GAP + rb"\(?|ifdef|ifndef|undef|define)" + GAP + rb"(?=__has_include)",
                          re.S)
DEPENDENCY = re.compile(rb"\bdependency" + GAP, re.S)   # #pragma GCC|clang dependency "file": a lookup too
DEFINE = re.compile(rb"define(?:[ \t\f\v\0\n]|/\*.*?\*/)+([A-Za-z_]\w*)", re.S)   # (a word: defines_in)
DIRECTIVE_REST = re.compile(rb"(?:[^\n/]|/(?![*/])|/\*.*?\*/)*", re.S)   # to the line's end or a // comment
BLOCK_COMMENT = re.compile(rb"/\*.*?\*/", re.S)
MACRO_NAME = re.compile(rb"[A-Za-z_]\w*")


def logical_text(data: bytes) -> bytes:
    """A file's content as clang's first steps leave it: a leading UTF-8 BOM dropped, CR LF and a lone CR made line
    ends, a backslash-newline joined away (inside a word too)."""
    if data.startswith(BOM):
        data = data[len(BOM):]
    return SPLICE.sub(b"", data.replace(b"\r\n", b"\n").replace(b"\r", b"\n"))


def without_comments(text: bytes) -> bytes:
    """logical_text with every comment that is certainly one made a space, so that what a comment says is not taken
    for a lookup. Certainly one: nothing before it on its line may make clang read it as text (text_before), and a
    `//` comment holds no `*/` (it may be inside a /* comment this kept, which then ends there); that line is
    otherwise kept to its end as it is, and from the first raw string (R"...", which spans lines) not in a removed
    comment on, the rest of the file is kept. A comment that is text to clang is never removed, so no directive is
    hidden; one kept costs at most a lookup recorded or an object refused."""
    out, pos = [], 0
    raw = RAW_STRING.search(text) if b'R"' in text else None
    while True:
        while raw and raw.start() < pos:   # one inside a comment this removed is not a raw string
            raw = RAW_STRING.search(text, pos)
        limit = raw.start() if raw else len(text)
        m = COMMENT_START.search(text, pos, limit)
        if not m:
            out.append(text[pos:])
            return b"".join(out)
        start, line_comment = m.start(), m.group() == b"//"
        end = text.find(b"\n", start)
        end = len(text) if end < 0 else end
        if text_before(text, max(text.rfind(b"\n", 0, start) + 1, pos), start, end) or \
                line_comment and text.find(b"*/", start, end) >= 0:
            if raw and raw.start() < end:   # in this line, which is kept: maybe a raw string
                out.append(text[pos:])
                return b"".join(out)
            out.append(text[pos:end])   # the line as it is
            pos = end
            continue
        out.append(text[pos:start] + b" ")
        close = end if line_comment else text.find(b"*/", start + 2)
        pos = len(text) if close < 0 else close if line_comment else close + 2


def text_before(text: bytes, begin: int, at: int, end: int) -> bool:
    """Whether text[begin:at], the code before a comment's start at `at` on its line (which ends at `end`), may make
    clang read that start as text (TEXT_START): a `<` counts unless a plain `<...>` (none of
    NOT_PLAIN_IN_ANGLES in it, closed before `at`) reads the same as a header name and as operators."""
    while True:
        m = TEXT_START.search(text, begin, at)
        if not m:
            return False
        if m.group() != b"<":
            return True
        close = text.find(b">", m.start() + 1, end)
        if close < 0 or close > at or NOT_PLAIN_IN_ANGLES.search(text, m.start() + 1, close):
            return True
        begin = close + 1


def header_name(text: bytes, at: int) -> tuple[str, str] | None:
    """The header name written at `at` ("x" or <x>), as (`"` or `<`, the name), lexed as clang lexes one: a backslash
    escapes the next character, and a line end before the close means there is none (None)."""
    kind = text[at:at + 1]
    close = {b'"': b'"', b"<": b">"}.get(kind)
    i = at + 1
    while close and i < len(text):
        c = text[i:i + 1]
        if c == close:
            return kind.decode(), text[at + 1:i].decode("utf-8", "surrogateescape")
        if c == b"\n":
            break
        i += 2 if c == b"\\" else 1
    return None


@dataclasses.dataclass(frozen=True)
class Includes:
    """The lookups one compile input can make, every one in the text (in a comment or a disabled #if branch too)."""
    names: tuple[tuple[str, str], ...]   # (`"` or `<`, the name as written): #include, #include_next, #import,
    #                                       __has_include, __has_include_next, #pragma dependency
    macros: tuple[str, ...]              # `#include NAME`: NAME, one identifier
    defines: frozenset[str]              # every identifier after the word `define`: the macros it may #define
    unknown: bool = False                # a lookup whose name the scan cannot read: an include of anything but a
    #                                       header name or one identifier, __has_include of anything but a header name


_input_includes: dict[str, Includes | None] = {}


def scan_includes(data: bytes) -> Includes:
    """The Includes of a file's content."""
    text = without_comments(logical_text(data))
    names, macros, unknown = [], [], False
    for m in DIRECTIVE.finditer(text):
        at = GAP_RE.match(text, m.end()).end()
        name = header_name(text, at)
        if name:
            names.append(name)
            continue
        rest = BLOCK_COMMENT.sub(b" ", DIRECTIVE_REST.match(text, at).group(0)).strip(b" \t\f\v\0")
        if MACRO_NAME.fullmatch(rest):
            macros.append(rest.decode())
        else:
            unknown = True
    not_lookups = {m.end() for m in NOT_A_LOOKUP.finditer(text)} if b"__has_include" in text else set()
    for m in HAS_INCLUDE.finditer(text) if b"__has_include" in text else ():   # (`in`: much faster than the search)
        if m.start() in not_lookups:
            continue
        at = GAP_RE.match(text, m.end()).end()
        name = header_name(text, GAP_RE.match(text, at + 1).end()) if text[at:at + 1] == b"(" else None
        if name:
            names.append(name)
        else:
            unknown = True
    for m in DEPENDENCY.finditer(text) if b"dependency" in text else ():
        at = m.end()
        if text[at:at + 2] == b'\\"':   # inside _Pragma("GCC dependency \"file\"")
            line_end = text.find(b"\n", at)
            end = text.find(b'\\"', at + 2, len(text) if line_end < 0 else line_end)
            if end > 0:
                names.append(('"', text[at + 2:end].decode("utf-8", "surrogateescape")))
        else:
            name = header_name(text, at)
            if name:
                names.append(name)   # (anything else is not a file name to clang: it looks nothing up)
    return Includes(tuple(names), tuple(macros), defines_in(text), unknown)


def defines_in(text: bytes) -> frozenset[str]:
    """Every identifier after the word `define` (DEFINE, which starts with the word itself so that the search is
    fast; a match after a letter, digit or _ is not the word, and the search goes on from the next byte)."""
    out, pos = set(), 0
    while m := DEFINE.search(text, pos):
        before = text[m.start() - 1:m.start()] if m.start() else b""
        if not (before.isalnum() or before == b"_"):
            out.add(m.group(1).decode())
        pos = m.start() + 1
    return frozenset(out)


def includes_of(path: str) -> Includes | None:
    """The Includes of a compile input (a file's own path), read once per run (input_digest's read, when it read
    it); None when it cannot be read."""
    if path not in _input_includes:
        try:
            _input_includes[path] = scan_includes(Path(path).read_bytes())
        except OSError:
            _input_includes[path] = None
    return _input_includes[path]


SearchPath = tuple[tuple[str, ...], tuple[str, ...]]
_search_paths: dict[tuple[str, ...], SearchPath | None] = {}
_search_lock = threading.Lock()   # compile_all's threads ask at once: one asks clang, the others wait for its answer


def search_path(cmd: list[str]) -> SearchPath | None:
    """The folders clang looks in for an included file under this command (compile_command), as key_path names them:
    (those for a quoted name only, then those for either name), from `clang -v`, asked once per run per command
    without its source and object. A quoted name is looked for in the including file's own folder first (not the
    whole include stack: no MSVC compatibility for this target). None when clang does not say, or a folder it
    names is not one."""
    args, it = [], iter(cmd)
    for a in it:
        if a in ("-c", "-o"):
            next(it, None)
        else:
            args.append(a)
    key = tuple(args)
    with _search_lock:
        if key not in _search_paths:
            _search_paths[key] = _ask_search_path(args)
    return _search_paths[key]


def _ask_search_path(args: list[str]) -> SearchPath | None:
    """search_path's question to clang."""
    r = run_compiler([*args, "-x", "c++", "-E", "-v", "-"], input="", encoding="utf-8", errors="replace")
    lists: dict[str, list[str]] = {}
    current = None
    for line in r.stderr.splitlines():
        if line.startswith("#include ") and line.endswith("search starts here:"):
            current = lists.setdefault(line.split()[1], [])
        elif line.startswith("End of search list."):
            quote = [key_path(d) for d in lists.get('"..."', [])]
            either = [key_path(d) for d in lists.get("<...>", [])]
            if r.returncode == 0 and "<...>" in lists and all(os.path.isdir(input_file(d)) for d in quote + either):
                return tuple(quote), tuple(either)
            return None
        elif current is not None and line.startswith(" "):
            current.append(line[1:])   # (a framework folder's " (framework directory)" is then not a folder)
    return None


_is_file: dict[tuple[str, str], str] = {}
_found: dict[tuple[SearchPath, str], tuple[str, Includes] | None] = {}


def file_in(folder: str, name: str) -> str:
    """The file `name` names in `folder` (key_paths), as a key_path; "" when there is none. Once per run."""
    if (folder, name) not in _is_file:
        c = key_path(os.path.join(folder, name))
        _is_file[folder, name] = c if os.path.isfile(input_file(c)) else ""
    return _is_file[folder, name]


def absolute(name: str) -> bool:
    """Whether clang takes an included name as an absolute path and looks nowhere else (LLVM's is_absolute): on
    Windows a drive or a UNC share and then a root (Python's os.path.isabs also counts `/x.h`, which clang looks for
    in every folder), elsewhere a leading `/`."""
    if os.name == "nt":
        drive, rest = os.path.splitdrive(name)
        return bool(drive) and rest[:1] in ("\\", "/")
    return name.startswith("/")


def plain(name: str) -> bool:
    """Whether an included name is relative with neither a drive nor a root (`/x.h`, `\\x.h`, `C:x.h` are not): one
    that joins onto a folder as clang joins it."""
    drive, rest = os.path.splitdrive(name)
    return not drive and rest[:1] not in (os.sep, os.altsep or os.sep)


def found_by(key: str, search: SearchPath) -> tuple[str, Includes] | None:
    """For each name an input (a key_path) can look up (includes_of), every file clang could take for it, in search
    order: the input's own folder (a quoted name), then the search path's folders (all of them for either kind of
    name: `#include_next <x.h>` in a header found in a quoted-only folder goes on from the next one); each a
    key_path, kept when it exists. More than the first is kept, so `#include_next` is covered too. An absolute name
    is looked for there only. With the input's Includes; None (the object is not kept) when it cannot be read, has a
    lookup the scan cannot name (Includes.unknown), or names a file with a drive or a root that is not absolute
    (`/x.h` on Windows). Computed once per run per input."""
    if (search, key) not in _found:
        includes = includes_of(input_file(key))
        if includes is None or includes.unknown:
            _found[search, key] = None
            return None
        here = os.path.dirname(key)
        lines = []
        for kind, name in includes.names:
            if absolute(name):
                folders = [""]
            elif plain(name):
                folders = [here, *search[0], *search[1]] if kind == '"' else [*search[0], *search[1]]
            else:
                _found[search, key] = None
                return None
            lines.append("\t".join([kind + name, *filter(None, (file_in(d, name) for d in folders))]))
        _found[search, key] = ("\n".join(lines), includes)
    return _found[search, key]


# Flags under which clang reads an input or looks a name up in ways the scan does not follow: a forced include,
# trigraphs (`??=include`; on too under a -std that is neither GNU nor C++17 or later), Microsoft's lookup rules and
# #pragma include_alias, a virtual file system, modules.
UNMODELLED = ("-include", "-imacros", "-trigraphs", "--trigraphs", "-ftrigraphs", "-fms-extensions",
              "-fms-compatibility", "-ivfsoverlay", "-fmodules")
NO_TRIGRAPHS_STD = re.compile(r"(?:gnu|c\+\+(?:17|1z|2a|20|2b|23|2c|26)$)")


def unmodelled(cmd: list[str]) -> bool:
    """Whether a compile command has a flag the header lookups' record does not follow (UNMODELLED)."""
    std = [a.split("=", 1)[1] for a in cmd if a.startswith(("-std=", "--std="))]
    return any(a.startswith(UNMODELLED) for a in cmd) or bool(std) and not NO_TRIGRAPHS_STD.match(std[-1])


def include_key(cmd: list[str], inputs) -> str | None:
    """The key's record of the header lookups (found_by) of every input (key_paths): its digest. A header added under
    a name an input includes, earlier in the search order than the file it found (a miss when the object was built:
    beside the source or an including header, or in an earlier -I folder), changes it, and so does one taken away.
    The digest names no worktree. None (the object is not kept) when the search path is unknown, the command has a
    flag the record does not follow (unmodelled), found_by has no record for an input, or an input has
    `#include NAME` where NAME is reserved (_...), is in any argument of the command (-DNAME, -D NAME=...), or may be
    defined by any input (the word `define` before it, in any spelling clang reads as one); otherwise that directive
    cannot take effect (an undefined NAME there fails the build), so it needs no record."""
    if unmodelled(cmd):
        return None
    search = search_path(cmd)
    if search is None:
        return None
    h = hashlib.sha256()
    found: list[Includes] = []
    for key in sorted(inputs):
        lookups = found_by(key, search)
        if lookups is None:
            return None
        found.append(lookups[1])
        h.update(f"{key}\n{lookups[0]}\n\n".encode("utf-8", "surrogateescape"))
    macros = {m for includes in found for m in includes.macros}
    if macros:
        defined = set().union(*(includes.defines for includes in found))
        if any(m.startswith("_") or m in defined or any(m in a for a in cmd) for m in macros):
            return None
    return h.hexdigest()


DEP_TOKEN = re.compile(r"(?:\\[ #]|\S)+")


def depfile_inputs(text: str) -> list[str]:
    """The prerequisites of a clang -MD depfile (one Make rule; backslash-newline continuations,
    `\\ ` and `\\#` escapes, `$$`), as clang wrote them: a relative one is relative to the folder clang ran in
    (key_path makes them keys). Windows paths keep their backslashes."""
    body = text.replace("\\\r\n", " ").replace("\\\n", " ")
    _, sep, deps = body.partition(": ")
    if not sep:
        return []
    return [re.sub(r"\\([ #])", r"\1", t).replace("$$", "$") for t in DEP_TOKEN.findall(deps)]


def inputs_path(obj: Path) -> Path:
    return obj.with_name(obj.name + ".inputs.json")


def up_to_date(obj: Path, cmd: list[str]) -> bool:
    """True when obj was built by cmd (compile_command) with the same compiler from inputs that are all unchanged
    and found where they were, with no new file under a name they include earlier in the search order
    (<obj>.inputs.json, whose paths are key_path's; include_key)."""
    try:
        m = json.loads(inputs_path(obj).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return False
    if m.get("cache") != CACHE_VERSION or m.get("cmd") != cmd or not m.get("inputs"):
        return False
    if m.get("compiler") is None or compiler_digest(cmd) != m["compiler"]:
        return False
    if m.get("object") is None or digest(obj) != m["object"]:
        return False
    if not all(d is not None and input_digest(input_file(p)) == d for p, d in m["inputs"].items()):
        return False
    return m.get("includes") is not None and include_key(cmd, m["inputs"]) == m["includes"]


def build(version: str, src: Path, cache: bool = True) -> Path | None:
    """Compile one source with the project toolchain. Returns the object, or None on failure.

    With cache, an object whose command and inputs are unchanged is not rebuilt (see the docstring).
    """
    return compile_source(version, src, cache)[0]


def compile_source(version: str, src: Path, cache: bool = True) -> tuple[Path | None, bool]:
    """build(), and whether the compiler ran (False: the cached object was taken)."""
    obj = object_path(version, src)
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = compile_command(src, obj)
    if cache and up_to_date(obj, cmd):
        return obj, False
    dep = obj.with_suffix(".d")
    inputs_path(obj).unlink(missing_ok=True)
    # -MD -MF only writes the dependency list; the object is the same as without them.
    r = run_compiler([*cmd, "-MD", "-MF", str(dep)])
    if r.returncode != 0:
        print(f"BUILD FAILED {repo_rel(src)}\n{r.stderr}")
        return None, True
    try:
        inputs = {k: input_digest(input_file(k)) for k in
                  (key_path(p) for p in depfile_inputs(dep.read_text(encoding="utf-8")))}
        dep.unlink()
    except OSError:
        inputs = {}
    compiler = compiler_digest(cmd)
    if inputs and compiler is not None and all(d is not None for d in inputs.values()):
        includes = include_key(cmd, inputs)
        if includes is not None:
            write_json(inputs_path(obj), {"cache": CACHE_VERSION, "cmd": cmd, "compiler": compiler,
                                          "object": digest(obj), "inputs": inputs, "includes": includes})
    return obj, True


def write_json(path: Path, data) -> None:
    """Write a cache file atomically, so an interrupted run never leaves a half-written one. A cache file that
    cannot be replaced (still in use after replace()'s retries) is left as it was, with a note: every cache
    file is checked against its inputs before it is used, so the next run only redoes that work."""
    tmp = path.with_name(path.name + f".{os.getpid()}.tmp")
    tmp.write_text(json.dumps(data), encoding="utf-8")
    try:
        replace(tmp, path)
    except PermissionError as e:
        print(f"cache: could not write {path.relative_to(ROOT) if path.is_relative_to(ROOT) else path} ({e}); "
              "the next run redoes it", flush=True)


def replace(src: Path, dst: Path, tries: int = 10, delay: float = 0.05) -> None:
    """os.replace, retried with a growing delay (about 5 s in all) on PermissionError: on Windows the
    replace fails while another process (a reader, a virus scanner) has dst open."""
    for i in range(tries):
        try:
            os.replace(src, dst)
            return
        except PermissionError:
            if i == tries - 1:
                src.unlink(missing_ok=True)
                raise
            time.sleep(delay * (i + 1))


def resolver(by_name: dict[str, list[int]], names: dict[str, str]):
    """Map an object symbol to an original address through a unique demangled CSV name."""
    def resolve(sym: str) -> int | None:
        hits = by_name.get(names.get(sym, sym), [])
        return hits[0] if len(hits) == 1 else None
    return resolve


def target_resolver(by_name: dict[str, list[int]], full_names: dict[str, str], defined: dict[str, int]):
    """Map a relocation's symbol to the original address it stands for, or None.

    asmdiff.target_resolver (in order: a function this object defines, the address its diff used;
    a demangled `fn_<addr>`/`g_unk_<addr>` name, asmdiff.TARGET_RE, or a global's name in
    data/global_names.csv, asmdiff.name_address) with these as the last resort: a name unique in
    data/functions/; a C runtime symbol the compiler names (__cxa_atexit, __dso_handle:
    tools/dread/runtime_symbols.py); a class's vtable that data/vtable_addresses.csv records
    (tools/gen_vtable_addresses.py); and a qualified name whose last component is, by itself, a name
    unique in data/functions/ (a function data/names.csv names at global scope that a source declares
    as a member, `UnkMenuStateMachine::CIngameMenu_EnterIconsHudState`). Each is then compared with
    the original's target, so a resolution to an address the original does not encode fails as a RELOC mismatch.
    That proves the address, not the name: a symbol that reaches the right address by a tag it shares with another
    function passes here, and is refused by the tree-wide rule instead (tag_conflicts, review of 2026-12-08, R2-14).
    """
    def unique(name: str) -> int | None:
        hits = by_name.get(name, [])
        if hits:
            return hits[0] if len(hits) == 1 else None
        hit = runtime_symbols.address(name)
        if hit is None:
            hit = vtable_addresses.address(name)
        if hit is not None:
            return hit
        if name.startswith((vtable_addresses.PREFIX, "guard variable for ")):
            return None
        tail = last_component(name)
        if tail is not None:
            hits = by_name.get(tail, [])
            return hits[0] if len(hits) == 1 else None
        return None
    return asmdiff.target_resolver(full_names, defined, unique)


def last_component(name: str) -> str | None:
    """The identifier after a qualified name's last `::` outside template arguments, or None when the name
    is not qualified or that part is not a plain identifier (an operator, a destructor, a template)."""
    depth = 0
    for i in range(len(name) - 1, 0, -1):
        depth += {">": 1, "<": -1}.get(name[i], 0)
        if depth == 0 and name[i - 1:i + 1] == "::":
            tail = name[i + 1:]
            return tail if re.fullmatch(r"[A-Za-z_]\w*", tail) else None
    return None


def sources() -> list[Path]:
    return sorted((ROOT / "src").rglob("*.cpp"))


def csv_by_name(rows: dict[str, dict]) -> dict[str, list[int]]:
    """CSV name -> addresses carrying it (a name is a resolver key only when it has one)."""
    by_name: dict[str, list[int]] = {}
    for r in rows.values():
        for name in [r["name"], *asmdiff.name_aliases(r["name"])]:
            by_name.setdefault(name, []).append(int(r["address"], 16))
    return by_name


_labels: asm_labels.Labels | None = None


def labels() -> asm_labels.Labels:
    """The special members' addresses the hand-written declarations name (tools/dread/asm_labels.py),
    read once per process."""
    global _labels
    if _labels is None:
        _labels = asm_labels.Labels(ROOT)
    return _labels


def with_labels(resolve, full_names: dict[str, str], source: str | None):
    """resolve, then for a constructor or destructor the address its declaration names: Clang 9 ignores
    an asm label on one, so the object has only the mangled name."""
    def resolve2(sym: str) -> int | None:
        hit = resolve(sym)
        if hit is None and (asm_labels.is_special(sym) or asm_labels.is_vtable(sym)):
            hit, _ = labels().lookup(sym, full_names.get(sym, sym), source)
        return hit
    return resolve2


def diff_with_targets(functions: list[asmdiff.ObjFunction], original: asmdiff.Original,
                      by_name: dict[str, list[int]], full_names: dict[str, str] | None = None,
                      source: str | None = None):
    """Diff an object's functions and build the resolver for their relocation targets.

    Returns (diffs, names, full_names, targets): names maps each function symbol to its
    qualified demangled name, full_names every symbol (functions and relocation targets) to
    its full demangled form, targets(symbol) a relocation's symbol to an original address or None.
    full_names may be given already demangled (check.py demangles many objects in one call).
    `source` (the object's source, a repository path) is where a constructor's or destructor's
    declaration is looked for first, before the headers (tools/dread/asm_labels.py).
    """
    if full_names is None:
        full_names = demangle(object_symbols(functions), strip=False)
    names = {f.symbol: full_names.get(f.symbol, f.symbol).split("(")[0] for f in functions}
    # A constructor or destructor defined under its mangled name maps through its declaration's label, unless
    # the object already maps that address (an fn_<addr> alias of it, or its other variant, C1/C2 or D1/D2).
    claimed = {a for f in functions if (a := asmdiff.symbol_address(f.symbol)) is not None}
    by_label = with_labels(resolver(by_name, names), full_names, source)

    def define(sym: str) -> int | None:
        hit = by_label(sym)
        if hit is not None and asm_labels.is_special(sym):
            if hit in claimed:
                return None
            claimed.add(hit)
        return hit
    diffs = asmdiff.diff_functions(functions, original, define)
    defined = {res.symbol: res.address for res in diffs}
    targets = with_labels(target_resolver(by_name, full_names, defined), full_names, source)
    copies = verified_copies(functions, original, special_copies.eligible(by_name), targets, set(defined))
    if copies:
        targets = with_labels(target_resolver(by_name, full_names, {**copies, **defined}), full_names, source)
    return diffs, names, full_names, targets


def verified_copies(functions: list[asmdiff.ObjFunction], original: asmdiff.Original, eligible: dict[str, int],
                    targets, mapped: set[str] = frozenset()) -> dict[str, int]:
    """symbol -> original address of each inline constructor's or destructor's out-of-line copy this object defines
    that may stand for a function of main (tools/dread/special_copies.py): `eligible` (special_copies.eligible:
    recorded, and the recorded function is matched under the recorded name) maps the symbol to the address; the
    object's own copy must match the original there byte for byte, and every relocation of the copy must be checked
    by `targets` (none unchecked, none wrong). A symbol the object maps already (`mapped`), one it does not define,
    and one whose copy fails any of these is left out, so its references stay unresolved."""
    out = {}
    for fn in functions:
        addr = eligible.get(fn.symbol)
        if addr is None or fn.symbol in mapped or addr not in original.sizes:
            continue
        res, = asmdiff.diff_functions([fn], original, lambda _sym, a=addr: a)
        if res.address != addr or not res.bytes_match:
            continue
        rep = asmdiff.check_relocs(res, original, targets)
        if rep.mismatches or sum(rep.unchecked.values()):
            continue
        out[fn.symbol] = addr
    return out


def special_mismatches(res: asmdiff.FunctionResult, original: asmdiff.Original, targets, full_names: dict[str, str],
                       source: str | None, defined: set[str] = frozenset()) -> list[asmdiff.RelocMismatch]:
    """A matching function's calls to a constructor or destructor that the object does not define and
    whose address nothing names (no declaration in reach says it, and it is not an import): their targets
    would go unchecked, so each is a mismatch of kind `special`. (One the object defines inline is checked
    when it maps to an address, like any other function of the object.)"""
    out = []
    orig = original.function(res.address)
    for off, r in sorted(res.relocs.items()):
        if r.section or r.type not in (asmdiff.CALL26, asmdiff.JUMP26) or not asm_labels.is_special(r.symbol):
            continue
        if r.symbol in defined:
            continue
        if targets(r.symbol) is not None:
            continue
        actual = asmdiff.branch_target(int.from_bytes(orig[off:off + 4], "little"), res.address + off)
        if original.plt_import(actual) is not None:
            continue
        _, why = labels().lookup(r.symbol, full_names.get(r.symbol, r.symbol), source)
        name = asmdiff.strip_params(full_names.get(r.symbol, r.symbol))
        out.append(asmdiff.RelocMismatch(off, "special", r.symbol, r.addend, None, actual,
                                         detail=f"{name}: {why}"))
    return out


def instance_calls(res: asmdiff.FunctionResult, rep: asmdiff.RelocReport, original: asmdiff.Original,
                   full_names: dict[str, str]) -> list[list]:
    """[offset, symbol, use, addend, the original's branch target, name] of each call or jump of a matching
    function (`rep`, its relocation report) that stayed unresolved and that names a template instance
    (reloc_ceiling.is_template_call): verified across the tree in run() against the instance's own definition
    (instance_definitions, with_instances). Still counted as unresolved here."""
    orig = original.function(res.address)
    left = Counter(rep.unresolved)
    out = []
    for off, r in sorted(res.relocs.items()):
        if r.section or r.type not in (asmdiff.CALL26, asmdiff.JUMP26):
            continue
        use = "call" if r.type == asmdiff.CALL26 else "jump"
        if not left[(r.symbol, use)]:
            continue
        actual = asmdiff.branch_target(int.from_bytes(orig[off:off + 4], "little"), res.address + off)
        if original.plt_import(actual) is not None:   # compared by name already (call26-plt), never unresolved
            continue
        name = strip_params(full_names.get(r.symbol, r.symbol))
        left[(r.symbol, use)] -= 1
        if reloc_ceiling.is_template_call(use, name):
            out.append([off, r.symbol, use, r.addend, actual, name])
    return out


def instance_definitions(entries: list[tuple[Path, dict]], skip: list[Path],
                         excluded: set[str] = frozenset()) -> dict[str, int]:
    """symbol -> original address of each function the tree defines that a call to that symbol from another object
    may be verified against (with_instances; owner, 2026-12-11: a call to a template instance is checked, not
    raised). Every definition of the symbol (diff entries over every source but those under `skip`, the
    identification samples) must map to one address and match with no wrong relocation, and the symbol is not in
    `excluded` (a definition whose own instance calls are wrong: verify_instances). A definition maps as every
    function check.py diffs does (diff_with_targets): through asmdiff.symbol_address (its own name or a scope that
    is exactly fn_<addr>, or a tag `<Tag>_fn_<addr>` in a scope or template argument; never an fn_<addr> inside
    template arguments, which is a pointer to that function), else a name unique in data/functions/ or the address
    a constructor's or destructor's declaration names. A definition that maps to nothing has no entry, and
    tools/one_definition.py holds the tree to one body per linker name. Two sources that define one symbol at one
    address are also a DUPLICATE, which fails the run on its own."""
    seen: dict[str, set[tuple[int, bool]]] = {}
    for src, e in entries:
        if any(d in src.parents for d in skip):
            continue
        seen.setdefault(e["symbol"], set()).add((e["address"], bool(e["matching"] and not e["mismatches"])))
    return {sym: next(iter(defs))[0] for sym, defs in seen.items()
            if sym not in excluded and len(defs) == 1 and next(iter(defs))[1]}


def with_instances(e: dict, instances: dict[str, int], checked: Counter, unchecked: Counter,
                   unresolved: list[list[str]]) -> list[asmdiff.RelocMismatch]:
    """Verify an entry's unresolved calls to template instances (its `calls`, instance_calls) against the
    instances' own definitions (`instances`, instance_definitions): the original's branch target must be the
    address the instance's matched definition has. One that is counts as checked (kind `instance`); one that is
    not is returned as a mismatch of kind `instance` (a RELOC line, the function demoted); one whose instance the
    tree does not define and match stays unresolved (unchecked, class template-call). `checked`, `unchecked` and
    `unresolved` (with_statics' results) are updated in place."""
    wrong = []
    for off, sym, use, addend, actual, name in e.get("calls", []):
        if sym not in instances or [use, name] not in unresolved:
            continue
        unresolved.remove([use, name])
        unchecked["unresolved"] -= 1
        expected = instances[sym] + addend
        if expected == actual:
            checked["instance"] += 1
        else:
            wrong.append(asmdiff.RelocMismatch(off, "instance", sym, addend, expected, actual,
                                               detail=f"{name}: its matched definition is at {instances[sym]:#x}, "
                                                      f"the original calls"))
    return wrong


def verify_instances(entries: list[tuple[Path, dict]], skip: list[Path]) -> dict[str, int]:
    """instance_definitions with every definition left out whose own calls to instances are wrong (with_instances
    returns a mismatch for it): such a function is not matched, so it stands for no call. Leaving one out can only
    turn other calls from wrong to unresolved, so the loop ends; a definition left out once stays out."""
    excluded: set[str] = set()
    while True:
        instances = instance_definitions(entries, skip, excluded)
        wrong = {e["symbol"] for _src, e in entries if e["matching"] and any(
            sym in instances and instances[sym] + addend != actual
            for _off, sym, _use, addend, actual, _name in e.get("calls", []) + e.get("dtors", []))}
        if wrong <= excluded:
            return instances
        excluded |= wrong


def exit_registrations_of(res: asmdiff.FunctionResult, rep: asmdiff.RelocReport, original: asmdiff.Original,
                          targets, full_names: dict[str, str]) -> tuple[list[list], list[list]]:
    """(registrations, destructors) of a matching function (`rep`, its relocation report) for with_registrations:
    each call to the exit-registration function (tools/dread/exit_registrations.py) as `[call offset, the call is
    checked, the static (x1) or None, the destructor (x0) or None, the destructor's offset, its state, why]`, the state
    `checked` (its name resolves and check_relocs compared this very pair, page and low half, and counted it checked),
    `wrong` (a mismatch at it already), `unresolved` (this very pair is one check_relocs left unresolved; verified
    across the tree in run(), with_destructors) or None (no destructor traced, or a pair check_relocs did not read as
    one reference: a page shared by two low halves pairs with the first only); and, once per relocation (two
    registrations may pass one load), for each unresolved destructor `[page offset, symbol, use, addend, the original's
    target, name]` as instance_calls records a call (None as the target when the original's GOT cell holds no
    address). The pairs and offsets are check_relocs' own (RelocReport.pairs, checked_at, unresolved_at)."""
    found = exit_registrations.registrations(original.function(res.address), res.address, res.relocs)
    if not found:
        return [], []
    orig = original.function(res.address)

    def insn(off: int) -> int:
        return int.from_bytes(orig[off:off + 4], "little")
    wrong_at = {m.offset for m in rep.mismatches}
    regs, dtors = [], []
    recorded: set[int] = set()   # destructor relocations already in `dtors` (one row per relocation)
    for reg in found:
        call_ok = reg.call not in wrong_at and (exit_registrations.REGISTER, "call") not in rep.unresolved
        static = reg.object.symbol if reg.object is not None and reg.object.addend == 0 \
            and exit_registrations.is_static(reg.object.symbol) else None
        why = reg.why
        if reg.object is not None and static is None:
            why = f"x1 names {reg.object.symbol}+{reg.object.addend:#x}, not a function-local static"
        d = reg.destructor
        dtor = state = off = None
        if d is not None and d.addend == 0 and exit_registrations.is_destructor(
                d.symbol, strip_params(full_names.get(d.symbol, d.symbol))):
            dtor, off = d.symbol, d.page
            # The traced page and low half must be the very pair check_relocs read as one reference (a page shared
            # by two low halves pairs with the first only; the other is counted `got-unpaired`, compared by nothing).
            compared = rep.pairs.get(d.page) == d.low
            if targets(d.symbol) is not None:
                state = ("wrong" if {d.page, d.low} & wrong_at else
                         "checked" if compared and d.page in rep.checked_at else None)
                if state is None:
                    why = (why + "; " if why else "") + f"destructor: +{d.page:#x}/+{d.low:#x} is not a pair " \
                                                        "check_relocs compared"
            elif not compared or d.page not in rep.unresolved_at:
                why = (why + "; " if why else "") + f"destructor: +{d.page:#x}/+{d.low:#x} is not a pair " \
                                                    "check_relocs left unresolved"
            elif d.page in recorded:   # another registration passes the same load: one row per relocation
                state = "unresolved"
            else:
                state = "unresolved"
                recorded.add(d.page)
                # the original's target of this one relocation (its page and low half, as check_relocs read them)
                page = asmdiff.adrp_target(insn(d.page), res.address + d.page)
                if d.use == "address":
                    actual = page + asmdiff.lo12_field(insn(d.low), exit_registrations.ADD_ABS_LO12_NC)
                else:
                    slot = page + asmdiff.lo12_field(insn(d.low), exit_registrations.LD64_GOT_LO12_NC)
                    actual = original.got_cell(slot)[0] if original.in_got(slot) else None
                dtors.append([d.page, d.symbol, d.use, d.addend, actual,
                              strip_params(full_names.get(d.symbol, d.symbol))])
        elif d is not None:
            why = (why + "; " if why else "") + f"x0 names {d.symbol}+{d.addend:#x}, not a destructor"
        regs.append([reg.call, call_ok, static, dtor, off, state, why])
    return regs, dtors


def with_destructors(e: dict, definitions: dict[str, int], checked: Counter, unchecked: Counter,
                     unresolved: list[list[str]]) -> tuple[list[asmdiff.RelocMismatch], set[int]]:
    """Verify an entry's unresolved destructor references that an exit registration passes (its `dtors`,
    exit_registrations_of) against the destructor's own matched definition (`definitions`, verify_instances: every
    definition of the linker name in src/ maps to one address and matches with no wrong relocation; the same mapping a
    call to a template instance is verified by). The original's target must be that address: one that is counts as
    checked (kind `destructor`) and its offset is returned; one that is not is a mismatch of kind `destructor` (a
    RELOC line, the function demoted); one with no such definition stays unresolved, and so does its registration's
    static. Each row is one relocation check_relocs counted as unresolved (exit_registrations_of keeps one row per
    page offset, and only a pair in RelocReport.unresolved_at), so taking one `[use, name]` out of `unresolved` for it
    takes out that relocation's count and no other's. (wrong, offsets verified); `checked`, `unchecked`, `unresolved`
    are updated in place."""
    wrong, verified = [], set()
    seen: set[int] = set()
    for off, sym, use, addend, actual, name in e.get("dtors", []):
        if off in seen or sym not in definitions or actual is None or [use, name] not in unresolved:
            continue
        seen.add(off)
        unresolved.remove([use, name])
        unchecked["unresolved"] -= 1
        expected = definitions[sym] + addend
        if expected == actual:
            checked["destructor"] += 1
            verified.add(off)
        else:
            wrong.append(asmdiff.RelocMismatch(off, "destructor", sym, addend, expected, actual,
                                               detail=f"{name}: its matched definition is at {definitions[sym]:#x}, "
                                                      f"the original registers"))
    return wrong, verified


def with_registrations(e: dict, verified_dtors: set[int], statics_ok: dict[str, int], owned_ok: dict[str, int],
                       reasons: dict[str, set[str]], addresses: dict[str, int], checked: Counter, unchecked: Counter,
                       unresolved: list[list[str]]) -> int:
    """Count as checked (kind `registered`) an entry's references to each function-local static it registers for
    destruction at exit, and to that static's guard (owner, 2026-12-10, issue #1174: not a ceiling class; check.py
    verifies them; tools/dread/exit_registrations.py). A registration (exit_registrations_of) verifies when its call is
    checked, its destructor is (by name, or by its definition: `verified_dtors`, with_destructors), and the static and
    its guard pass the per-site checks of 2026-12-08: each reference among the entry's `statics` (an inline function's)
    or `owned` (its own) is verified already (`statics_ok`, `owned_ok`) or left unverified for having one user and for
    nothing else (`reasons`: symbol or owned key -> every inline_statics reason against it, so the original's address
    is writable data, a guard's .bss, and no other symbol or named global of the tree is there), the static itself is
    among them, and for an inline function's guard the guard lies after its variable (`addresses`, inline_statics'
    recordable addresses). Anything else leaves the references unresolved. Returns the registrations verified;
    `checked`, `unchecked`, `unresolved` are updated in place."""
    done: set[str] = set()
    for _call, call_ok, static, dtor, off, state, _why in e.get("registrations", []):
        if not call_ok or static is None or dtor is None or static in done:
            continue
        if not (state == "checked" or (state == "unresolved" and off in verified_dtors)):
            continue
        guard = exit_registrations.guard_of(static)
        inline = [(sym, use, name) for sym, use, _w, name in e.get("statics", []) if sym in (static, guard)]
        own = [(key, use, name) for key, use, _w, name in e.get("owned", [])
               if key.partition("@")[0] in (static, guard)]
        if not any(sym == static for sym, _u, _n in inline) and not any(
                key.partition("@")[0] == static for key, _u, _n in own):
            continue
        single = {inline_statics.SINGLE}
        if any(sym not in statics_ok and reasons.get(sym) != single for sym, _u, _n in inline) or any(
                key not in owned_ok and reasons.get(key) != single for key, _u, _n in own):
            continue
        if any(sym == guard for sym, _u, _n in inline) and not (
                static in addresses and guard in addresses and addresses[guard] > addresses[static]):
            continue
        refs = [(sym in statics_ok, use, name) for sym, use, name in inline]
        refs += [(key in owned_ok, use, name) for key, use, name in own]
        for ok, use, name in refs:
            if not ok and [use, name] in unresolved:
                unresolved.remove([use, name])
                unchecked["unresolved"] -= 1
                checked["registered"] += 1
        done.add(static)
    return len(done)


def owned_statics(diffs: list[asmdiff.FunctionResult], reports: dict[int, asmdiff.RelocReport], defined: set[str],
                  full_names: dict[str, str], split: dict[int, list[list]] | None = None) -> dict[int, list[list]]:
    """The references the matching functions of one object (`reports`, by index in `diffs`) make to the statics
    and guards of a function of the object that is not inline (asmdiff.local_static, inline_statics.owned): each
    one whose original address agrees with what the static's own function encodes is returned under its
    function's index as `[key, use, address, name]` (inline_statics.owned_key; still unresolved here, verified
    across the tree in run()); each one that disagrees becomes a mismatch of kind `static` in its report, no
    longer unresolved. Statics whose address is not derivable are left as they are.

    A static whose own function names two addresses for it (OWNER_DISAGREES: the source merged two of the
    original's objects into one) is not left as it is: each of that function's references to it becomes a
    `static` mismatch in the function's report, so the function is not `O`, and `split`, when given, gets
    `[name, why]` under the function's index, a line that fails the run (run(); review of 2026-12-08, R2-15).

    An owner must have no wrong relocation of any kind, an owned static's included: a function that would itself
    gain a `static` mismatch (for another function's static, or for one of its own it names at two addresses) is
    no longer an owner, and the addresses are derived again without it, until no owner disagrees with another's
    (each round only removes owners, so it ends)."""
    matched = {diffs[i].symbol for i, rep in reports.items() if not rep.mismatches}
    sites = [inline_statics.Site(diffs[i].symbol, off, sym, use, where)
             for i, rep in reports.items() for off, sym, use, where in rep.owned]
    if not sites:
        return {}
    disagreeing: dict[str, tuple[str, list[int]]] = {}   # static -> (its function, the addresses it names)
    while True:
        derived, problems = inline_statics.owned(sites, defined, matched)
        for p in problems:
            if p.reason == inline_statics.OWNER_DISAGREES:
                owner = inline_statics.owner_symbol(p.symbol, defined)
                disagreeing[p.symbol] = (owner, sorted({s.address for s in sites
                                                        if s.symbol == p.symbol and s.function == owner}))
        owners = {owner for owner, _address in derived.values()}
        wrong = {s.function for s in sites if s.symbol in derived and s.address != derived[s.symbol][1]} & owners
        wrong |= {owner for owner, _addresses in disagreeing.values()} & matched
        if not wrong:
            break
        matched -= wrong
    address_of = {res.symbol: res.address for res in diffs}
    out: dict[int, list[list]] = {}
    for i, rep in reports.items():
        for off, sym, use, where in rep.owned:
            if sym in disagreeing and disagreeing[sym][0] == diffs[i].symbol:
                addresses = disagreeing[sym][1]
                name = strip_params(full_names.get(sym, sym))
                named = ", ".join(f"{a:#x}" for a in addresses)
                rep.unchecked["unresolved"] -= 1
                rep.unresolved.remove((sym, use))
                rep.mismatches.append(asmdiff.RelocMismatch(
                    off, "static", sym, diffs[i].relocs[off].addend, next(a for a in addresses if a != where),
                    where, detail=f"{name}: its own function names {named}; this reference"))
                if split is not None and [name, named] not in split.get(i, []):
                    split.setdefault(i, []).append([name, named])
                continue
            if sym not in derived:
                continue
            owner, address = derived[sym]
            name = strip_params(full_names.get(sym, sym))
            if where == address:
                out.setdefault(i, []).append([inline_statics.owned_key(sym, address_of[owner]), use, where, name])
                continue
            rep.unchecked["unresolved"] -= 1
            rep.unresolved.remove((sym, use))
            owner_name = strip_params(full_names.get(owner, owner))
            rep.mismatches.append(asmdiff.RelocMismatch(
                off, "static", sym, diffs[i].relocs[off].addend, address, where,
                detail=f"{name}: its function {owner_name} encodes {address:#x}; this reference"))
    return out


def object_symbols(functions: list[asmdiff.ObjFunction]) -> list[str]:
    """The symbols diff_with_targets demangles: every function and named relocation target."""
    symbols = {f.symbol for f in functions}
    symbols.update(r.symbol for f in functions for r in f.relocs.values() if not r.section)
    return sorted(symbols)


def reloc_line(addr: str, m: asmdiff.RelocMismatch, full_names: dict[str, str], src: Path) -> str:
    sym = strip_params(full_names.get(m.symbol, m.symbol))
    return f"RELOC  {addr}  {asmdiff.format_mismatch(m, sym)}  {repo_rel(src)}"


def static_values(diffs: list[asmdiff.FunctionResult], reports: dict[int, asmdiff.RelocReport],
                  statics: dict[str, asmdiff.ObjStatic], original: asmdiff.Original, resolve,
                  full_names: dict[str, str]) -> dict[int, list[int]]:
    """Compare the initial value of each function-local static and guard our object defines (`statics`,
    asmdiff.read_object) with the original's object at the address a matching function encodes for it (its
    references in RelocReport.statics and .owned; tools/dread/inline_statics.py verifies that address across
    functions): the same part of the module, the same bytes over our static's length (not the original object's
    size, which the binary does not record), each relocated field naming the same target (asmdiff.compare_static).
    A difference becomes a mismatch of kind `static-value` in the function's report, no longer unresolved, so the
    function is not `O` (review of 2026-12-08, R2-16: a static placed at the original's address was compared by
    address only, so `static u32 s = 7` stood for the original's `= 5`). A reference that is a mismatch already is
    left as it is. Returns, per function index, [statics compared, statics that differed] for check.py's summary."""
    counts: dict[int, list[int]] = {}
    for i, rep in reports.items():
        relocs = diffs[i].relocs
        taken = {m.offset for m in rep.mismatches}
        refs = [(off, sym, use, where) for off, sym, use, where in rep.owned]
        for sym, use, where in rep.statics:
            off = next((o for o, r in sorted(relocs.items()) if r.symbol == sym and o not in taken), None)
            if off is not None:
                refs.append((off, sym, use, where))
        seen: set[tuple[str, int]] = set()
        for off, sym, use, where in refs:
            if sym not in statics or off in taken or (sym, where) in seen:
                continue
            seen.add((sym, where))
            why = asmdiff.compare_static(statics[sym], original, where, resolve)
            tally = counts.setdefault(i, [0, 0])
            tally[0] += 1
            if why is None:
                continue
            tally[1] += 1
            if (sym, use) in rep.unresolved:
                rep.unresolved.remove((sym, use))
                rep.unchecked["unresolved"] -= 1
            taken.add(off)
            rep.mismatches.append(asmdiff.RelocMismatch(
                off, "static-value", sym, relocs[off].addend, None, where,
                detail=f"{strip_params(full_names.get(sym, sym))}: {why}"))
    return counts


def tag_names(res: asmdiff.FunctionResult, full_names: dict[str, str]) -> tuple[str | None, list[list]]:
    """(the function's full demangled name when its address comes from a tag, else None; [[full demangled name,
    address]] of each symbol its relocations name that reaches an address through a tag) for tag_conflicts. A tag
    here is also an identifier exactly fn_<addr> that is not the function's own last name (asmdiff.tagged_by_name).
    Left out of the references: a function-local static and a guard (`_ZZ`, `_ZGV`: objects), and every `_ZT`
    symbol, which is a class's tables (vtable, VTT, typeinfo and its name: objects) or a thunk (`_ZTh`, `_ZTv`,
    `_ZTc`: a function, whose mangled name holds the name of the function it adjusts for, so a tag in it names
    that function, not the thunk)."""
    hit = asmdiff.tagged_by_name(res.symbol, full_names.get(res.symbol, res.symbol))
    own = full_names.get(res.symbol, res.symbol) if hit is not None and hit[1] else None
    refs = []
    for sym in sorted({r.symbol for r in res.relocs.values() if not r.section}):
        if sym.startswith(("_ZZ", "_ZGV", "_ZT")):
            continue
        m = asmdiff.tagged_by_name(sym, full_names.get(sym, sym), reference=True)
        if m is not None and m[1]:
            refs.append([full_names.get(sym, sym), m[0]])
    return own, refs


# Addresses tag_conflicts finds that were recorded as known, with why: each is printed as `TAG-KNOWN` and does not
# fail the run, only while the names found are exactly these. Not a class of exemption: one row per address, each to
# be taken out when its source is fixed. The first run (2026-12-10) recorded one, 0x71000e872c (CVariable's unit
# called the descriptor constructor through a tag); its source names CVariable::refl_Description since #1172's
# follow-up, so none is left.
KNOWN_TAG_SHARES: dict[int, tuple[frozenset[str], str]] = {}


def known_tag_share(address: int, uses: list[tuple[str, str]]) -> str | None:
    """KNOWN_TAG_SHARES' reason when tag_conflicts' finding at `address` is exactly the one recorded, else None."""
    known = KNOWN_TAG_SHARES.get(address)
    return known[1] if known is not None and {name for name, _ in uses} == known[0] else None


def tag_conflicts(entries: list[tuple[Path, dict]], skip: list[Path]) -> dict[int, list[tuple[str, str]]]:
    """Addresses that a tag (`<Tag>_fn_<addr>`, asmdiff.symbol_match) gives to more than one function: address ->
    sorted [(name, source)]. Over every source but those under `skip` (the identification samples), the symbols
    that reach an address through a tag, defined (diff entries' `tag`) or named by a mapped function's relocations
    (`tag_refs`), and every other definition mapped to such an address, must be one function by their full
    demangled names (a constructor's or destructor's variants fold, being one name). Two names fail the run: a
    second member of a class named for its constructor reaches the constructor's address (review of 2026-12-08,
    R2-14). A tag no definition or reference shares is left as it is."""
    tagged: dict[int, set[tuple[str, str]]] = {}
    other: dict[int, set[tuple[str, str]]] = {}
    for src, e in entries:
        if any(d in src.parents for d in skip):
            continue
        rel = repo_rel(src)
        if e.get("tag"):
            tagged.setdefault(e["address"], set()).add((e["tag"], rel))
        else:
            other.setdefault(e["address"], set()).add((e.get("full") or e["name"], rel))
        for name, address in e.get("tag_refs", []):
            tagged.setdefault(address, set()).add((name, rel))
    out = {}
    for address, uses in tagged.items():
        everything = uses | other.get(address, set())
        if len({name for name, _ in everything}) > 1:
            out[address] = sorted(everything)
    return out


def tag_findings(entries: list[tuple[Path, dict]],
                 skip: list[Path]) -> tuple[dict[int, list[tuple[str, str]]], dict[int, str]]:
    """tag_conflicts' findings as they are reported: (address -> uses, for each that fails: a `TAG` line; address ->
    why, for each that KNOWN_TAG_SHARES records exactly as found: a `TAG-KNOWN` line, which does not fail). run()
    reports the tree's; tools/trymatch.py one object's (object_tag_findings), under the function involved."""
    failing: dict[int, list[tuple[str, str]]] = {}
    known: dict[int, str] = {}
    for address, uses in tag_conflicts(entries, skip).items():
        why = known_tag_share(address, uses)
        if why is None:
            failing[address] = uses
        else:
            known[address] = why
    return failing, known


def tag_index_rows(entries: list[tuple[Path, dict]]) -> list[list]:
    """What the tree-wide rules read of each diff entry, one row each: what tag_conflicts reads, [source (repo_rel),
    address, tag (its full name when a tag gives the address, else None), full name, tag references ([[full name,
    address], ...])], then what tree_verdicts reads (INDEX_CHECKS: object_checks), [symbol, matching (0 or 1),
    mismatched (1 when it has a wrong relocation), its unresolved calls to template instances, its destructors,
    its references to inline statics, its references to its object's own statics], each list as the entry has it
    and empty for a function that does not match."""
    return [[repo_rel(src), e["address"], e.get("tag"), e.get("full") or e["name"], e.get("tag_refs", []),
             e.get("symbol"), int(bool(e.get("matching"))), int(bool(e.get("mismatches"))),
             *(e.get(k, []) if e.get("matching") else [] for k in ("calls", "dtors", "statics", "owned"))]
            for src, e in entries]


INDEX_CHECKS = 12   # the length of a tag index row that carries what tree_verdicts reads (tag_index_rows)


def index_entry(row: list) -> dict:
    """A diff entry made of an index row (tag_index_rows), with what tag_conflicts and tree_verdicts read of it."""
    path, address, tag, full, refs = row[:5]
    e = {"address": address, "tag": tag, "full": full, "name": full, "tag_refs": refs}
    if len(row) >= INDEX_CHECKS:
        symbol, matching, mismatched, calls, dtors, statics, owned = row[5:INDEX_CHECKS]
        e.update(symbol=symbol, matching=bool(matching), mismatches=[None] if mismatched else [], calls=calls,
                 dtors=dtors, statics=statics, owned=owned)
    return e


def write_tag_index(version: str, entries: list[tuple[Path, dict]], complete: bool) -> None:
    """Write tag_index_rows of a run's entries to build/check/<version>/tag_index.json, for object_tag_findings and
    object_checks.
    `complete`: every source compiled (a failed compile leaves its definitions out of the rows). Not a cache: no run
    of check.py reads it, and nothing check.py reports depends on it. `source` (the checkout's folder name) and
    `written` (seconds since the epoch) say where it came from and how old it is: the build/ folder is shared by
    every worktree, so the run that wrote it may be another checkout's (tag_index_origin). On disk each row keeps
    the five columns tag_conflicts reads under `rows`, and the rest goes under `checks`, one item per row in the
    same order (read_tag_index joins them): a checkout whose trymatch.py predates `checks` reads `rows` as it
    always did, since the build/ folder is shared."""
    path = cache_dir(version) / TAG_INDEX
    path.parent.mkdir(parents=True, exist_ok=True)
    rows = tag_index_rows(entries)
    write_json(path, {"complete": complete, "source": ROOT.name, "written": int(time.time()),
                      "rows": [row[:5] for row in rows], "checks": [row[5:] for row in rows]})


def tag_index_origin(index: dict, now: float | None = None) -> str:
    """Where the tag index came from and how old it is, as `index from <checkout>, <age> old`."""
    source = index.get("source") if isinstance(index.get("source"), str) else "an unknown checkout"
    written = index.get("written")
    if not isinstance(written, (int, float)):
        return f"index from {source}, age unknown"
    seconds = max(0, int((time.time() if now is None else now) - written))
    age = (f"{seconds} s" if seconds < 120 else f"{seconds // 60} min" if seconds < 7200
           else f"{seconds // 3600} h" if seconds < 172800 else f"{seconds // 86400} d")
    return f"index from {source}, {age} old"


def read_tag_index(version: str) -> dict | None:
    """The last run's tag index (write_tag_index), or None when there is none or it cannot be read. Its `checks`
    are joined to its rows (tag_index_rows' whole rows) when there is one per row; otherwise the rows stay as the
    five columns, which object_checks reads as an index without them."""
    try:
        index = json.loads((cache_dir(version) / TAG_INDEX).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    if not isinstance(index, dict) or not isinstance(index.get("rows"), list):
        return None
    checks = index.pop("checks", None)
    if isinstance(checks, list) and len(checks) == len(index["rows"]):
        index["rows"] = [row + extra for row, extra in zip(index["rows"], checks)]
    return index


def object_tag_findings(src: Path, mine: list[dict], index: dict | None,
                        skip: list[Path]) -> tuple[dict[int, list[tuple[str, str]]], dict[int, str]]:
    """tag_findings for one object, without a pass over the tree (tools/trymatch.py): its diff entries (`mine`,
    diff_entries of `src`) with the rows of the other sources the last check.py run recorded (`index`,
    read_tag_index; None: this object alone). The index's rows of `src` itself are replaced by `mine`, and the rows
    of a source this checkout does not have are left out. Only rows at an address that one of `mine` defines or
    reaches through a tag are read, and only findings at such an address are returned: any other is the tree's own,
    which check.py reports, not this object's. The rule and its known shares are check.py's own (tag_conflicts,
    KNOWN_TAG_SHARES), so a finding here is one check.py makes once this object is in the tree, as far as the index
    is current."""
    touched = {e["address"] for e in mine} | {address for e in mine for _name, address in e.get("tag_refs", [])}
    entries = [(src, e) for e in mine] + other_entries(
        src, index, lambda row: row[1] in touched or any(a in touched for _name, a in row[4]))
    failing, known = tag_findings(entries, skip)
    return ({a: uses for a, uses in failing.items() if a in touched},
            {a: why for a, why in known.items() if a in touched})


def other_entries(src: Path, index: dict | None, keep) -> list[tuple[Path, dict]]:
    """(source, index_entry) of each index row that `keep(row)` accepts, of every source but `src` (its rows are
    the object's fresh entries' to replace) that this checkout has (a source deleted since the index was written
    defines nothing)."""
    rel = repo_rel(src)
    present: dict[str, bool] = {}
    out = []
    for row in (index or {}).get("rows", []):
        path = row[0]
        if path == rel or not keep(row):
            continue
        if path not in present:
            present[path] = (ROOT / path).is_file()
        if present[path]:
            out.append((ROOT / path, index_entry(row)))
    return out


@dataclasses.dataclass
class ObjectChecks:
    """object_checks' findings for one object: per index of its entries, the wrong instance calls and destructors
    (`wrong`, RELOC lines of kind instance or destructor), the failing STATIC lines of the statics it names
    (`statics`), the UNCHECKED lines of its scopes above their ceilings (`unchecked`), and the statics check.py
    --update would record for it (`new`, not a failure); `compared` False when the index carries no rows for
    tree_verdicts (none, or one written before INDEX_CHECKS), so only this object was compared with itself."""
    wrong: dict[int, list]
    statics: dict[int, list[str]]
    unchecked: dict[int, list[str]]
    new: dict[int, list[str]]
    compared: bool


def object_checks(src: Path, mine: list[dict], index: dict | None, skip: list[Path], region,
                  recorded: dict[str, int] | None = None, ceiling: dict | None = None,
                  named=None) -> ObjectChecks:
    """check.py's tree-wide checks of matching functions for one object, without a pass over the tree
    (tools/trymatch.py; issue #1255): its diff entries (`mine`, diff_entries of `src`) with the other sources' rows the
    last check.py run recorded (`index`, read_tag_index; their rows of `src` replaced by `mine`) go through run()'s
    own code: tree_verdicts (the guards' and inline-function statics' agreement, inline_statics.verify and
    verify_owned, and the template instances' and destructors' definitions, verify_instances) and judge_entry for each
    matching function of `mine` (its instance calls and destructors, with_instances and with_destructors; its
    registered statics, with_registrations), then its unchecked counts against data/reloc_ceiling.csv
    (reloc_ceiling.rises, `ceiling`, default the file). As in a run with --update (what a pull request commits), an
    address of a static that data/inline_statics.csv does not record yet is recorded, not failed: it is returned
    under `new`. `recorded` defaults to data/inline_statics.csv and `named` (a function) to
    inline_statics.named_addresses, with every address the source itself names when it lies outside src/. Only the
    findings of `mine` are returned: a STATIC problem of a symbol none of `mine` names is the tree's own."""
    rows = (index or {}).get("rows", [])
    compared = index is not None and all(len(r) >= INDEX_CHECKS for r in rows)
    used = {sym for e in mine for _o, sym, *_ in e.get("calls", []) + e.get("dtors", [])}
    if compared:
        used |= {sym for r in rows for _o, sym, *_ in r[8] + r[9]}
        others = other_entries(src, index, lambda r: any(r[8:INDEX_CHECKS]) or r[5] in used)
    else:
        others = []
    if named is None:
        def named():
            names = inline_statics.named_addresses()
            if not src.resolve().is_relative_to(ROOT / "src"):
                text = src.read_text(encoding="utf-8", errors="replace")
                names |= {int(m, 16) for m in inline_statics.ADDRESS_NAME.findall(text)}
            return names
    recorded = inline_statics.read() if recorded is None else recorded
    tree = tree_verdicts([(src, e) for e in mine] + others, recorded, region, named, True, skip)
    ceiling = reloc_ceiling.read() if ceiling is None else ceiling
    generated = src.resolve().is_relative_to(ROOT / "src") and \
        src.resolve().relative_to(ROOT / "src").parts[0] in asm_labels.GENERATED
    problems = {p.symbol: p for p in tree.statics_problems + tree.owned_problems if p.fails}
    out = ObjectChecks({}, {}, {}, {}, compared)
    current: Counter = Counter()   # (scope, kind) -> unchecked, summed over the scope's definitions as run() sums them
    targets: dict[str, list[str]] = {}
    notes: dict[str, list[str]] = {}
    first: dict[str, int] = {}   # scope -> the first of `mine` in it, which its UNCHECKED lines go under
    for i, e in enumerate(mine):
        if not e["matching"]:
            continue
        names = {sym: name for sym, _u, _w, name in e.get("statics", [])}
        names.update({key: name for key, _u, _w, name in e.get("owned", [])})
        failing = [f"{names[s]}  {problems[s].reason}: {problems[s].why}" for s in sorted(names) if s in problems]
        if failing:
            out.statics[i] = failing
        new = [f"{names[s]}  {tree.statics_recordable[s]:#x}" for s in sorted(names)
               if s in tree.statics_recordable and s not in recorded]
        if new:
            out.new[i] = new
        v = judge_entry(e, tree)
        if v.wrong:
            out.wrong[i] = v.wrong
        scope = reloc_ceiling.scope_of(e["address"], generated)
        first.setdefault(scope, i)
        for kind, n in v.unchecked.items():
            current[(scope, kind)] += n
        targets.setdefault(scope, []).extend(f"{use} {name}" for use, name in v.unresolved)
        notes.setdefault(scope, []).extend(f"+{off:#x} {why}" for off, why in e.get("notes", []))
    for scope, kind, n, limit in reloc_ceiling.rises(dict(current), ceiling):
        i = first[scope]
        out.unchecked.setdefault(i, []).append(
            unchecked_line(scope, kind, n, limit, mine[i]["name"], targets[scope], notes[scope]))
    return out


def diff_entries(src: Path, functions: list[asmdiff.ObjFunction], full_names: dict[str, str],
                 original: asmdiff.Original, by_name: dict[str, list[int]], no_reloc: bool,
                 statics: dict[str, asmdiff.ObjStatic] | None = None, diffed: tuple | None = None) -> list[dict]:
    """One object's diff as plain data (what <obj>.diff.json caches): per function its symbol,
    qualified name, address, score, whether it matches, and for a match its relocation report
    and RELOC lines. Statuses are not part of it (main derives them with the annotations).
    `statics`: the object's function-local statics and guards (asmdiff.read_object), whose initial
    values are compared (static_values). `diffed`: what diff_with_targets returned for these functions already
    (tools/trymatch.py prints from it too), so that they are not diffed twice; the entries, one per diff in its
    order, are the same."""
    source = src.resolve().relative_to(ROOT).as_posix() if src.resolve().is_relative_to(ROOT) else None
    diffs, names, full_names, targets = diffed or diff_with_targets(functions, original, by_name, full_names, source)
    defined = {f.symbol for f in functions}
    reports: dict[int, asmdiff.RelocReport] = {}   # index in diffs -> its report, for a matching function
    calls: dict[int, list[list]] = {}   # index in diffs -> its unresolved calls to template instances
    registered: dict[int, tuple[list[list], list[list]]] = {}   # index -> its exit registrations, their destructors
    for i, res in enumerate(diffs):
        if res.matching and not no_reloc:
            rep = asmdiff.check_relocs(res, original, targets)
            special = special_mismatches(res, original, targets, full_names, source, defined)
            if special:
                rep.unchecked["unresolved"] -= len(special)
                rep.mismatches.extend(special)
                for m in special:  # now a mismatch, no longer unresolved
                    rep.unresolved.remove(next(u for u in rep.unresolved if u[0] == m.symbol))
            reports[i] = rep
            calls[i] = instance_calls(res, rep, original, full_names)
            registered[i] = exit_registrations_of(res, rep, original, targets, full_names)
    split: dict[int, list[list]] = {}
    owned = owned_statics(diffs, reports, defined, full_names, split)
    values = static_values(diffs, reports, statics, original, targets, full_names) if statics else {}
    out = []
    for i, res in enumerate(diffs):
        tag, tag_refs = tag_names(res, full_names)
        e = {"symbol": res.symbol, "name": names.get(res.symbol, res.symbol), "address": res.address,
             "full": full_names.get(res.symbol, res.symbol), "tag": tag, "tag_refs": tag_refs,
             "static_values": values.get(i, [0, 0]),
             "matching": res.matching, "score": res.score, "checked": {}, "unchecked": {},
             "unresolved": [], "statics": [], "owned": [], "split": [], "calls": [], "registrations": [],
             "dtors": [], "mismatches": [], "reloc_lines": [], "notes": []}
        if i in reports:
            rep = reports[i]
            # The references to the statics of a matching function of this object (inline_statics.owned).
            e["owned"] = owned.get(i, [])
            # Its own statics it names at two addresses (owned_statics): a failing line in run().
            e["split"] = split.get(i, [])
            e["checked"], e["unchecked"] = dict(rep.checked), dict(rep.unchecked)
            # What each unresolved relocation names, for the ratchet's message (tools/dread/reloc_ceiling.py).
            e["unresolved"] = [[use, strip_params(full_names.get(sym, sym))] for sym, use in rep.unresolved]
            # The unresolved references to guards and inline-function statics, verified across the tree in run().
            e["statics"] = [[sym, use, where, strip_params(full_names.get(sym, sym))] for sym, use, where in rep.statics]
            # The unresolved calls to template instances, verified across the tree in run() (with_instances).
            e["calls"] = calls.get(i, [])
            # Its calls to the exit-registration function and the unresolved destructors they pass, verified with
            # the statics they register in run() (with_destructors, with_registrations).
            e["registrations"], e["dtors"] = registered.get(i, ([], []))
            # What a raise of its ceiling sorts (reloc_ceiling.classify): its unchecked section references, each
            # marked when it is the function's own read-only section, and whether it registers a destructor.
            own_rodata = ".rodata." + res.section[len(".text."):] if res.section.startswith(".text.") else None
            e["sections"] = [[sym, kind, sym == own_rodata] for sym, kind in rep.sections]
            # Why each section reference tried as a switch's value lookup table stayed unchecked (the UNCHECKED line).
            e["notes"] = [[off, why] for off, why in rep.notes]
            e["atexit"] = any(r.symbol == "__cxa_atexit" for r in res.relocs.values())
            e["mismatches"] = [dataclasses.asdict(m) for m in rep.mismatches]
            e["reloc_lines"] = [reloc_line(f"{res.address:#x}", m, full_names, src) for m in rep.mismatches]
        out.append(e)
    return out


# The modules whose code decides an object's diff entries (diff_entries and what it calls): asmdiff (the comparison
# and the original's image), asm_labels (the special members' addresses), runtime_symbols and vtable_addresses (the
# resolver's other tables, target_resolver), special_copies (recorded inline special members' copies,
# verified_copies), inline_statics (the statics of the object's own functions, owned_statics), reloc_ceiling
# (which unresolved calls are template-instance calls, reloc_ceiling.is_template_call), exit_registrations (the exit
# registrations and what they pass, exit_registrations_of), capstone_pin (the capstone version it decodes with).
# diff_inputs digests each with every tools/ module it imports, transitively, in its functions too (diff_code): a
# cached diff made by other code is not reused (issue #1173: the key had left out tools/recon/image.py,
# tools/dread/global_names.py and tools/dread/functions.py, which asmdiff loads).
DIFF_MODULES = (asmdiff, asm_labels, capstone_pin, exit_registrations, inline_statics, reloc_ceiling, runtime_symbols,
                special_copies, vtable_addresses)
# The top-level functions and classes of this file that run only after diff_all has returned, never on the way to a
# diff: the verdicts, the report, and the checks of one object tools/trymatch.py runs. Every other line of this file is
# in each diff's key (diff_source; comments, docstrings and layout aside), and so is what defining these runs (a
# decorator, a default value that is not a constant), so an edit of their bodies re-diffs nothing (friction audit
# A35) and an edit anywhere else re-diffs everything (review of #1278: a key made of the definitions a diff names had
# left out a statement that binds no name, and what run(), main() and compile_all run before diff_all). A function
# not listed here is in the key. The list is held to that (code_plan; tools/tests/test_diff_cache_key.py): no code in
# the key reaches one of them by a name, defining none of them can keep or call it (a decorator outside
# SAFE_DECORATORS, a base outside BUILTIN_BASES, a metaclass), no code in the key reaches code by a string (DYNAMIC),
# none of them reaches DIFF_WRITERS, and the key takes in any that breaks it; and while a run loads, compiles and diffs,
# a start of one of them stops it (dread/loaded_code.guard, run(), the pool's workers), whatever reached it.
POST_DIFF = frozenset({
    # the verdicts on each object's entries and the tree's (tree_verdicts, judge_entry and what they call)
    "annotations", "minor_notes", "instance_definitions", "with_instances", "verify_instances", "with_destructors",
    "with_registrations", "static_uses", "owned_uses", "with_statics", "TreeVerdicts", "tree_verdicts", "EntryVerdict",
    "judge_entry",
    # one tag, one function, and its index (which tools/trymatch.py's checks of one object read)
    "sample_dirs", "known_tag_share", "tag_conflicts", "tag_findings", "tag_index_rows", "index_entry",
    "write_tag_index", "tag_index_origin", "read_tag_index", "object_tag_findings", "other_entries", "ObjectChecks",
    "object_checks",
    # the report: statuses, wrong references, data/equivalence.csv, the relocation ceiling, statics, orphans
    "wrong_references", "stale_verdicts", "leftover_rows", "unjudged_minors", "status_report", "summary_counts",
    "library_clause", "stale_notes", "unchecked_ratchet", "unchecked_line", "scope_address", "raised_by", "compared_of",
    "raise_allowed", "report_statics", "report_owned", "prune_orphans"})
# run() is in the key up to its statement that calls diff_all, that one included; the rest of it is the report.
SPLIT = ("run", "diff_all")
# What makes, keeps or moves a cached diff, or names its files: code the key leaves out never reaches one.
DIFF_WRITERS = frozenset({"diff_all", "diff_chunk", "store_diff", "promote", "keep_as", "load_diffing", "DiffSetup",
                          "_pool_init", "_pool_diff", "slot_paths", "diff_path", "swap_path"})
# What reaches code by a string or through a namespace, not by its name (review of #1278: `import __main__`,
# `from sys import modules`, `builtins.globals()`, a frame's f_globals): code the key holds that uses one makes the key
# leave nothing out (_dynamic: these names, attributes and modules; an import of `sys` under another name or from it;
# an import of the module keyed itself, MAIN_NAMES included).
DYNAMIC = frozenset({"globals", "vars", "locals", "eval", "exec", "__import__", "importlib", "builtins", "__builtins__",
                     "inspect", "gc", "pkgutil", "pydoc", "runpy", "__loader__", "__spec__"})
DYNAMIC_ATTRIBUTES = frozenset({"modules", "_getframe", "_current_frames", "__globals__", "f_globals", "f_locals",
                                "f_back", "tb_frame", "gi_frame", "cr_frame", "ag_frame", "__subclasses__",
                                "get_objects", "get_referrers", "get_referents", "pythonapi", "py_object",
                                "__builtins__", "__loader__", "__spec__"})
DYNAMIC_MODULES = frozenset({"importlib", "builtins", "inspect", "gc", "pkgutil", "pydoc", "runpy"})
MAIN_NAMES = ("__main__", "__mp_main__")   # a script's module (and in a spawned worker): the module keyed, run as one
# Of DYNAMIC, what reaches only the namespace of the module that uses it or of an object it is handed: in another module
# than the one keyed, these reach none of its code but by a route that counts on its own (an import of it, sys.modules,
# a frame, the garbage collector's lists, a function's __globals__).
OWN_NAMESPACE = frozenset({"globals", "vars", "locals"})
# The top-level statements of other tools/ modules a key holds that use DYNAMIC on purpose, each reviewed and pinned
# (file -> its name, _label -> _pin of the code reviewed): an edit of one, or any other use, counts (source_key).
# dread/loaded_code finds a module's file through importlib's PathFinder and a left-out definition's code through
# sys.modules, and calls none of what it finds.
REVIEWED_DYNAMIC = {"dread/loaded_code.py": {"import importlib.machinery": "6ec2af25fd4393dd",
                                             "_Finder": "37ebe2723c2a0d11", "install": "7a7141a4834cd2bc",
                                             "left_codes": "5f5578f91869b9de"}}
# Decorators known neither to call nor to keep the function or class they decorate (each returns it, or a wrapper only
# what it decorates holds): (module, name), `builtins` for a name no import binds. Any other makes a definition stay in
# the key (_uncuttable): `@hook` that puts the function in a list a diff calls, or calls it when the module is loaded.
SAFE_DECORATORS = frozenset({("dataclasses", "dataclass"), ("functools", "cached_property"), ("functools", "lru_cache"),
                             ("functools", "cache"), ("contextlib", "contextmanager"), ("builtins", "property"),
                             ("builtins", "staticmethod"), ("builtins", "classmethod")})
# Bases whose subclasses' definition runs nothing of theirs (type's __new__, object's __init_subclass__): any other base
# or a keyword (a metaclass) makes a class stay in the key (a base's __init_subclass__ may keep it, Enum's metaclass
# calls its __init__).
BUILTIN_BASES = frozenset({"object", "Exception", "BaseException", "RuntimeError", "ValueError", "TypeError", "KeyError",
                           "LookupError", "OSError"})
DEFINITIONS = (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)


class NameLookups:
    """The function list's names (csv_by_name: name -> its addresses) as one object's diff reads them. Every name looked
    up is recorded with what it found (`seen`: the addresses, or None when no row carries the name), and the cached
    diff is reused only while every one of those lookups finds the same (lookups_hold): a rename re-diffs the objects
    that looked up the old name or the new one, and no other. Reading the table any other way (iterating it, its
    length, whether it is empty) would make the diff depend on every row, and is refused."""

    def __init__(self, table: dict[str, list[int]]):
        self._table = table
        self.seen: dict[str, list[int] | None] = {}

    def get(self, name: str, default=None):
        hits = self._table.get(name)
        self.seen[name] = None if hits is None else list(hits)
        return default if hits is None else hits

    def __getitem__(self, name: str) -> list[int]:
        hits = self.get(name)
        if hits is None:
            raise KeyError(name)
        return hits

    def __contains__(self, name: str) -> bool:
        return self.get(name) is not None

    def _whole(self, *_args, **_kwargs):
        raise TypeError("a diff looks names up one at a time (check.NameLookups): reading the whole function list "
                        "would make every object's cached diff depend on every row")

    __iter__ = __len__ = keys = values = items = _whole


def lookups_hold(seen: dict, table: dict[str, list[int]]) -> bool:
    """Whether every name an object's diff looked up (NameLookups.seen, as cached) finds the same addresses in `table`
    now, or still finds none."""
    return all(table.get(name) == hits for name, hits in seen.items())


def _bound_names(stmt: ast.stmt) -> list[str]:
    """The names a top-level statement binds: a def's or class's name, an import's, an assignment's targets, and for
    a compound statement (if, try, with, a loop) every name bound anywhere inside it."""
    if isinstance(stmt, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
        return [stmt.name]
    if isinstance(stmt, (ast.Import, ast.ImportFrom)):
        return [(a.asname or a.name).split(".")[0] for a in stmt.names]
    if isinstance(stmt, (ast.Assign, ast.AnnAssign, ast.AugAssign)):
        targets = stmt.targets if isinstance(stmt, ast.Assign) else [stmt.target]
        return [n.id for t in targets for n in ast.walk(t) if isinstance(n, ast.Name)]
    out = []
    for n in ast.walk(stmt):
        if isinstance(n, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)):
            out.append(n.name)
        elif isinstance(n, ast.Name) and isinstance(n.ctx, ast.Store):
            out.append(n.id)
        elif isinstance(n, ast.alias):
            out.append((n.asname or n.name).split(".")[0])
    return out


def _named(node: ast.AST, memo: dict | None = None) -> set[str]:
    """Every name a piece of code's text uses (a call, a default, a decorator, an annotation, a `global`): more than it
    runs, never less. `memo`: node -> its names, kept by the caller while it reads one tree."""
    if memo is not None and node in memo:
        return memo[node]
    out = set()
    for n in ast.walk(node):
        if isinstance(n, ast.Name):
            out.add(n.id)
        elif isinstance(n, (ast.Global, ast.Nonlocal)):
            out.update(n.names)
    if memo is not None:
        memo[node] = out
    return out


def _names_in(nodes: list[ast.AST], memo: dict | None = None) -> set[str]:
    return set().union(*(_named(n, memo) for n in nodes))


def _parse(text: str) -> ast.Module:
    """A module's syntax tree with its docstrings taken out (its own, each function's and each class's): a key holds
    code as ast.dump of this, so that no docstring, comment or layout is in it."""
    def strip(stmts: list[ast.stmt], documented: bool, one: bool) -> list[ast.stmt]:
        # (definitions are statements in statements' bodies: no expression needs walking)
        if documented and stmts and isinstance(stmts[0], ast.Expr) and isinstance(stmts[0].value, ast.Constant) and \
                isinstance(stmts[0].value.value, str):
            stmts = stmts[1:] or ([ast.Pass()] if one else [])
        for s in stmts:
            for field in ("body", "orelse", "finalbody"):
                inner = getattr(s, field, None)
                if isinstance(inner, list) and inner and isinstance(inner[0], ast.stmt):
                    setattr(s, field, strip(inner, field == "body" and isinstance(s, DEFINITIONS), True))
            for clause in (getattr(s, "handlers", None) or []) + (getattr(s, "cases", None) or []):
                clause.body = strip(clause.body, False, True)
        return stmts
    tree = ast.parse(text)
    tree.body = strip(tree.body, True, False)
    return tree


def _binds(body: list[ast.stmt]) -> dict[str, list[ast.stmt]]:
    """Name -> the top-level statements that bind it (_bound_names). A `from __future__` import binds none here: it
    directs the compiler (`annotations`, which it would bind, is this file's function)."""
    out: dict[str, list[ast.stmt]] = {}
    for stmt in body:
        if not (isinstance(stmt, ast.ImportFrom) and stmt.module == "__future__"):
            for name in _bound_names(stmt):
                out.setdefault(name, []).append(stmt)
    return out


def _reach(names: set[str], binds: dict[str, list[ast.stmt]], instead: dict[int, ast.AST] | None = None,
           memo: dict | None = None) -> set[str]:
    """`names` and every name the top-level statements binding them use (_named), transitively. `instead`: the id of a
    statement -> the part of it followed (run()'s statements up to diff_all, SPLIT)."""
    seen: set[str] = set()
    done: set[int] = set()
    todo = list(names)
    while todo:
        name = todo.pop()
        if name in seen:
            continue
        seen.add(name)
        for stmt in binds.get(name, ()):
            if id(stmt) not in done:
                done.add(id(stmt))
                todo.extend(_named((instead or {}).get(id(stmt), stmt), memo) - seen)
    return seen


def _constant(node: ast.AST) -> bool:
    """A constant, or an operator on constants (`-1`, `1 << 16`)."""
    if isinstance(node, ast.UnaryOp):
        return _constant(node.operand)
    if isinstance(node, ast.BinOp):
        return _constant(node.left) and _constant(node.right)
    return isinstance(node, ast.Constant)


def _pure(node: ast.AST) -> bool:
    """Whether evaluating an expression runs no one's code: a constant or a name, a tuple or list of those, a set of
    constants, a dict from constants to those."""
    if isinstance(node, (ast.Tuple, ast.List)):
        return all(_pure(e) for e in node.elts)
    if isinstance(node, ast.Set):
        return all(_constant(e) for e in node.elts)
    if isinstance(node, ast.Dict):
        return all(k is not None and _constant(k) for k in node.keys) and all(_pure(v) for v in node.values)
    return isinstance(node, ast.Name) or _constant(node)


def _postponed(tree: ast.Module) -> bool:
    """Whether a module postpones its annotations (`from __future__ import annotations`): a definition runs none."""
    return any(isinstance(s, ast.ImportFrom) and s.module == "__future__" and any(a.name == "annotations" for a in s.names)
               for s in tree.body)


def _quiet(stmt: ast.AST, postponed: bool) -> bool:
    """Whether a statement only binds names to pure values (_pure): an assignment to names, an annotated one whose
    annotation is postponed."""
    if isinstance(stmt, ast.Assign):
        return all(isinstance(t, ast.Name) for t in stmt.targets) and _pure(stmt.value)
    return isinstance(stmt, ast.AnnAssign) and isinstance(stmt.target, ast.Name) and postponed and \
        (stmt.value is None or _pure(stmt.value))


def _defining(stmt: ast.stmt, postponed: bool) -> list[ast.AST]:
    """What defining a function or class runs: its decorators; a function's default values that are not pure (_pure),
    and its annotations unless they are postponed; a class's bases and keywords and its body, with each definition in
    it taken the same way and each statement that only binds names to pure values (_quiet) left out."""
    out = list(stmt.decorator_list)
    if isinstance(stmt, ast.ClassDef):
        out += stmt.bases + stmt.keywords
        for s in stmt.body:
            if isinstance(s, DEFINITIONS):
                out += _defining(s, postponed)
            elif not (_quiet(s, postponed) or isinstance(s, ast.Pass)):
                out.append(s)
        return out
    a = stmt.args
    out += [d for d in a.defaults + a.kw_defaults if d is not None and not _pure(d)]
    if not postponed:
        out += [x.annotation for x in (*a.posonlyargs, *a.args, a.vararg, *a.kwonlyargs, a.kwarg)
                if x is not None and x.annotation is not None] + ([stmt.returns] if stmt.returns is not None else [])
    return out


def _safe_decorator(d: ast.expr, binds: dict[str, list[ast.stmt]], local: set[str], roots: list[Path]) -> bool:
    """Whether a decorator is one of SAFE_DECORATORS, called or not: `module.name` with `module` bound only by its own
    top-level `import module`, `name` bound only by `from module import name`, or a builtin's name nothing binds; the
    module one of the standard library (no tools/ module of that name). `local`: the names the class bodies around it
    bind."""
    f = d.func if isinstance(d, ast.Call) else d

    def stdlib(module: str) -> bool:
        return not import_graph.module_files(module, roots)
    if isinstance(f, ast.Attribute) and isinstance(f.value, ast.Name):
        module, found = f.value.id, binds.get(f.value.id, [])
        return (module, f.attr) in SAFE_DECORATORS and module not in local and len(found) == 1 and \
            isinstance(found[0], ast.Import) and any(a.name == module and not a.asname for a in found[0].names) and \
            stdlib(module)
    if not isinstance(f, ast.Name) or f.id in local:
        return False
    found = binds.get(f.id, [])
    if not found:
        return ("builtins", f.id) in SAFE_DECORATORS
    imp = found[0]
    return len(found) == 1 and isinstance(imp, ast.ImportFrom) and not imp.level and \
        (imp.module, f.id) in SAFE_DECORATORS and any(a.name == f.id and not a.asname for a in imp.names) and \
        stdlib(imp.module)


def _uncuttable(stmt: ast.stmt, binds: dict[str, list[ast.stmt]], roots: list[Path],
                local: frozenset[str] = frozenset()) -> str | None:
    """Why defining a function or class may keep or call it, so that a key cannot leave its body out though no code it
    holds names it (review of #1278: `@hook` putting a verdict in a list a diff calls, a decorator calling the function
    it decorates when the module is loaded); None when it cannot: every decorator a safe one (_safe_decorator), a class
    with no keyword (a metaclass) and no base outside BUILTIN_BASES (whose __init_subclass__ may keep it), whose body
    runs none of its members when it is defined (a statement or a default that names one), and the same of every
    definition in a class's body."""
    for d in stmt.decorator_list:
        if not _safe_decorator(d, binds, local, roots):
            return f"its decorator {ast.unparse(d)}"
    if isinstance(stmt, ast.ClassDef):
        if stmt.keywords:
            return f"its keyword {ast.unparse(stmt.keywords[0])}"
        for b in stmt.bases:
            if not (isinstance(b, ast.Name) and b.id in BUILTIN_BASES and b.id not in binds and b.id not in local):
                return f"its base {ast.unparse(b)}"
        inner = local | frozenset(_binds(stmt.body))
        members = {s.name for s in stmt.body if isinstance(s, DEFINITIONS)}
        for s in stmt.body:
            why = _uncuttable(s, binds, roots, inner) if isinstance(s, DEFINITIONS) else None
            if why:
                return f"{s.name}: {why}"
            # (what the class's body runs when it is defined: its statements, its members' defaults)
            runs = [s] if not isinstance(s, DEFINITIONS) else \
                [*s.args.defaults, *(d for d in s.args.kw_defaults if d is not None)] if not isinstance(s, ast.ClassDef) \
                else []
            named = sorted({n.id for r in runs for n in ast.walk(r) if isinstance(n, ast.Name)} & members)
            if named:
                return f"its body runs {', '.join(named)} when it is defined"
    return None


def _dynamic(nodes: list[ast.AST]) -> set[str]:
    """The ways of reaching code by a string or through a namespace that `nodes` use, each as a short text: a name of
    DYNAMIC, an attribute of DYNAMIC_ATTRIBUTES, an import of DYNAMIC_MODULES, `sys` imported under another name or
    from."""
    found: set[str] = set()
    for node in nodes:
        for n in ast.walk(node):
            if isinstance(n, ast.Name) and n.id in DYNAMIC:
                found.add(n.id)
            elif isinstance(n, ast.Attribute) and n.attr in DYNAMIC_ATTRIBUTES:
                found.add(f"{n.value.id if isinstance(n.value, ast.Name) else '(...)'}.{n.attr}")
            elif isinstance(n, ast.Import):
                for a in n.names:
                    if a.name.split(".")[0] in DYNAMIC_MODULES:
                        found.add(f"import {a.name}")
                    elif a.name == "sys" and a.asname:
                        found.add(f"import sys as {a.asname}")
            elif isinstance(n, ast.ImportFrom) and (n.module or "").split(".")[0] in DYNAMIC_MODULES | {"sys"}:
                found.add(f"from {n.module} import {', '.join(a.name for a in n.names)}")
    return found


def _label(stmt: ast.stmt) -> str:
    """A top-level statement's name in REVIEWED_DYNAMIC: a definition's name, else its first line."""
    return stmt.name if isinstance(stmt, DEFINITIONS) else ast.unparse(stmt).split("\n")[0]


def _pin(stmt: ast.stmt) -> str:
    """The pin of a statement's code in REVIEWED_DYNAMIC: of its tree as _parse makes it (no docstring, comment or
    layout), from any tree of it."""
    return hashlib.sha256(ast.dump(_parse(ast.unparse(stmt)).body[0]).encode()).hexdigest()[:16]


def _unreviewed(nodes: list[ast.AST], reviewed: dict[str, str]) -> list[tuple[str, set[str], str]]:
    """Of the top-level statements of `nodes` (a module's tree or statements of one), held in a key of another module,
    those that use DYNAMIC but OWN_NAMESPACE and are not the code `reviewed` pins (_label -> _pin): (its _label, what it
    uses, its _pin)."""
    out = []
    for node in nodes:
        for stmt in node.body if isinstance(node, ast.Module) else [node]:
            found = _dynamic([stmt]) - OWN_NAMESPACE
            if found and reviewed.get(_label(stmt)) != _pin(stmt):
                out.append((_label(stmt), found, _pin(stmt)))
    return out


def _imports_own(imp: ast.Import | ast.ImportFrom, own: str) -> bool:
    """Whether an import statement imports the module `own` (by its name, as a package's submodule, relatively) or a
    script's module (MAIN_NAMES: `own`, when it runs as one)."""
    names = {own, *MAIN_NAMES}
    if isinstance(imp, ast.Import):
        return any(a.name.split(".")[-1] in names or a.name.split(".")[0] in MAIN_NAMES for a in imp.names)
    module = (imp.module or "").split(".")
    return module[-1] in names or module[0] in MAIN_NAMES or any(a.name in names for a in imp.names)


def _split(stmt: ast.stmt, name: str, memo: dict | None = None) -> tuple[ast.stmt, list[ast.stmt]] | None:
    """(a function with its statements up to the last one that names `name`, that one included; the ones after it), or
    None when none names it."""
    last = max((i for i, s in enumerate(stmt.body) if name in _named(s, memo)), default=None)
    if last is None:
        return None
    head = copy.copy(stmt)
    head.body = stmt.body[:last + 1]
    return head, stmt.body[last + 1:]


def keyed_code(tree: ast.Module, cut: frozenset[str] = frozenset(), split: tuple[str, str] | None = None,
               memo: dict | None = None) -> tuple[list[ast.AST], list[ast.AST]]:
    """(the code of a module (_parse) a key holds, the code it leaves out): every top-level statement, but of a
    definition named in `cut` only what defining it runs (_defining), and of the function split[0] its statements up to
    the last one that names split[1], that one included (_split)."""
    postponed = _postponed(tree)
    kept: list[ast.AST] = []
    rest: list[ast.AST] = []
    for stmt in tree.body:
        parts = _split(stmt, split[1], memo) if split is not None and \
            isinstance(stmt, (ast.FunctionDef, ast.AsyncFunctionDef)) and stmt.name == split[0] else None
        if isinstance(stmt, DEFINITIONS) and stmt.name in cut:
            kept += _defining(stmt, postponed)
            rest.append(stmt)
        elif parts is not None:
            kept.append(parts[0])
            rest += parts[1]
        else:
            kept.append(stmt)
    return kept, rest


def _main_block(stmt: ast.stmt) -> bool:
    """Whether a statement is `if __name__ == "__main__":` with no else (which importing a module never runs)."""
    t = stmt.test if isinstance(stmt, ast.If) and not stmt.orelse else None
    return isinstance(t, ast.Compare) and isinstance(t.left, ast.Name) and t.left.id == "__name__" and \
        [type(o) for o in t.ops] == [ast.Eq] and isinstance(t.comparators[0], ast.Constant) and \
        t.comparators[0].value == "__main__"


def import_time(tree: ast.Module, memo: dict | None = None, roots: list[Path] = ()) -> tuple[list[ast.AST], set[str]]:
    """(What importing a module (_parse) runs, as a key holds it, for a module that code in the key imports but never
    calls; the top-level definitions it leaves out the bodies of): its top-level statements but an
    `if __name__ == "__main__":` block, with each definition taken only as far as defining it runs (_defining) and each
    statement that only binds names to pure values (_quiet) left out, unless what it binds is named by what is held,
    transitively, or defining it may keep or call it (_uncuttable; `roots`, where its imports are looked for): then it
    is held whole."""
    postponed = _postponed(tree)
    body = [s for s in tree.body if not _main_block(s)]
    binds = _binds(body)
    whole = {id(s) for s in body if isinstance(s, DEFINITIONS) and _uncuttable(s, binds, list(roots)) is not None}
    runs: list[ast.AST] = []
    for s in body:
        if isinstance(s, DEFINITIONS) and id(s) not in whole:
            runs += _defining(s, postponed)
        elif not _quiet(s, postponed):
            runs.append(s)
    reached = _reach(_names_in(runs, memo), binds, memo=memo)
    kept: list[ast.AST] = []
    left: set[str] = set()
    for s in body:
        if (isinstance(s, DEFINITIONS) or _quiet(s, postponed)) and \
                (id(s) in whole or any(n in reached for n in _bound_names(s))):
            kept.append(s)
        elif isinstance(s, DEFINITIONS):
            kept += _defining(s, postponed)
            left.add(s.name)
        elif not _quiet(s, postponed):
            kept.append(s)
    return kept, left


def _imported(imp: ast.Import | ast.ImportFrom, roots: list[Path]) -> list[tuple[str, str, set[Path]]]:
    """(the name it binds, the module it names, the tools/ files that importing it runs: dread/import_graph's
    resolution, a package's __init__ and a submodule too) for each name an import statement imports."""
    def files(module: str) -> set[Path]:
        parts = module.split(".")
        return {p.resolve() for k in range(1, len(parts) + 1)
                for p in import_graph.module_files(".".join(parts[:k]), roots)} if roots else set()
    if isinstance(imp, ast.Import):
        return [(a.asname or a.name.split(".")[0], a.name, files(a.name)) for a in imp.names]
    if not imp.module or imp.level:
        return []
    return [(a.asname or a.name, imp.module, files(imp.module) | files(f"{imp.module}.{a.name}")) for a in imp.names]


def _imports_in(nodes: list[ast.AST]) -> list[tuple[ast.Import | ast.ImportFrom, bool]]:
    """Every import statement in `nodes`, at any depth, with whether it is one of them (a top-level import)."""
    return [(imp, imp is node) for node in nodes for imp in ast.walk(node) if isinstance(imp, (ast.Import, ast.ImportFrom))]


def _modules(nodes: list[ast.AST], roots: list[Path], memo: dict | None = None) -> tuple[set[Path], set[Path]]:
    """(the tools/ modules code a key holds may call: the ones it imports below its top level (in a function) and the
    ones whose name a top-level import binds and it uses; the ones it imports at its top level and never uses, whose
    import alone it runs)."""
    names = _names_in(nodes, memo)
    used: set[Path] = set()
    loaded: set[Path] = set()
    for imp, top in _imports_in(nodes):
        for bound, _module, found in _imported(imp, roots):
            (used if not top or bound in names else loaded).update(found)
    return used, loaded - used


EVERYTHING = "*"


def takes_from(modules: list[list[ast.AST]], own: str) -> set[str]:
    """The names the code of `modules` (each a module's code) takes from the module `own`, spelled any way _imports_own
    takes (a package's submodule, relatively, a script's module): `X` of `own.X` after an `import own [as y]` or
    `from package import own [as y]` in the same module (y.X), and of `from own import X`; and EVERYTHING when one of
    them uses the module otherwise (`from own import *`, `import package.own` without a name of its own, or the name the
    import binds read but as `y.X` or in a test of it: passed on, getattr), so that what it takes is not known."""
    out: set[str] = set()
    names = {own, *MAIN_NAMES}
    for nodes in modules:
        aliases: set[str] = set()
        for imp, _top in _imports_in(nodes):
            if isinstance(imp, ast.Import):
                for a in imp.names:
                    if _imports_own(ast.Import(names=[a]), own):
                        if a.asname or "." not in a.name:
                            aliases.add(a.asname or a.name)
                        else:
                            out.add(EVERYTHING)
            elif _imports_own(ast.ImportFrom(module=imp.module, names=[], level=imp.level), own):
                out |= {EVERYTHING if a.name == "*" else a.name for a in imp.names}
            else:
                aliases |= {a.asname or a.name for a in imp.names if a.name in names}
        if aliases:
            known: set[int] = set()   # (the reads that pass nothing on: y.X, `y is None`, `if y`, `not y`)
            reads: list[ast.Name] = []
            for node in nodes:
                for n in ast.walk(node):
                    if isinstance(n, ast.Attribute) and isinstance(n.value, ast.Name) and n.value.id in aliases:
                        out.add(n.attr)
                        known.add(id(n.value))
                    elif isinstance(n, ast.Compare) and all(isinstance(o, (ast.Is, ast.IsNot)) for o in n.ops):
                        known.update(id(e) for e in (n.left, *n.comparators))
                    elif isinstance(n, (ast.If, ast.While, ast.IfExp, ast.Assert)):
                        known.add(id(n.test))
                    elif isinstance(n, ast.UnaryOp) and isinstance(n.op, ast.Not):
                        known.add(id(n.operand))
                    elif isinstance(n, ast.Name) and n.id in aliases and isinstance(n.ctx, ast.Load):
                        reads.append(n)
            if any(id(n) not in known for n in reads):
                out.add(EVERYTHING)
    return out


def code_plan(tree: ast.Module, own: str, cut: frozenset[str] = POST_DIFF, split: tuple[str, str] | None = SPLIT,
              memo: dict | None = None, writers: frozenset[str] = DIFF_WRITERS, roots: list[Path] = ()
              ) -> tuple[frozenset[str], tuple[str, str] | None, list[str]]:
    """The cut and the split (keyed_code) a key of a module's code (_parse; `own`, the module's name; `roots`, where its
    imports are looked for) can take, and why it takes less than asked, one line each
    (tools/tests/test_diff_cache_key.py shows them): a name of `cut` that is not one top-level definition, whose
    definition may keep or call it (_uncuttable: a decorator, a base, a metaclass), or that code the key holds reaches,
    stays in the key, with what it reaches; a split whose function is not one that names its call is not made; and
    nothing is left out when the code left out reaches `writers` (what makes, keeps or moves what is keyed), or code
    held or left out reaches code by a string or through a namespace (_dynamic), or code held imports this very module
    (_imports_own). Fails closed: a way of reaching code this cannot follow leaves nothing out."""
    problems: list[str] = []
    binds = _binds(tree.body)

    def one(name: str, kinds) -> ast.stmt | None:
        found = binds.get(name, [])
        return found[0] if len(found) == 1 and isinstance(found[0], kinds) else None
    problems += [f"{n}: in POST_DIFF, but not one top-level function or class" for n in sorted(cut)
                 if one(n, DEFINITIONS) is None]
    cut = frozenset(n for n in cut if one(n, DEFINITIONS) is not None)
    keeps = {n: why for n in sorted(cut) if (why := _uncuttable(one(n, DEFINITIONS), binds, list(roots)))}
    problems += [f"{n}: in POST_DIFF, but defining it may keep or call it ({why}), so it is held" for n, why in keeps.items()]
    cut -= keeps.keys()
    instead: dict[int, ast.AST] = {}
    if split is not None:
        fn = one(split[0], (ast.FunctionDef, ast.AsyncFunctionDef))
        parts = _split(fn, split[1], memo) if fn is not None and split[0] not in cut else None
        if parts is None:
            problems.append(f"{split[0]}: not one top-level function that calls {split[1]}, so not split")
            split = None
        else:
            instead[id(fn)] = parts[0]
    kept, _ = keyed_code(tree, cut, split, memo)
    held = cut & _reach(_names_in(kept, memo), binds, instead, memo)
    problems += [f"{n}: in POST_DIFF, but code in the key reaches it" for n in sorted(held)]
    cut -= held
    kept, rest = keyed_code(tree, cut, split, memo)
    writers = writers & _reach(_names_in(rest, memo), binds, memo=memo)
    dynamic = sorted(_dynamic(kept))
    dynamic_rest = sorted(_dynamic(rest))
    own_import = any(_imports_own(imp, own) for imp, _top in _imports_in(kept))
    if writers:
        problems.append(f"code the key leaves out reaches {', '.join(sorted(writers))}, so nothing is left out")
    if dynamic:
        problems.append(f"code in the key uses {', '.join(dynamic)}, so nothing is left out")
    if dynamic_rest:
        problems.append(f"code the key leaves out uses {', '.join(dynamic_rest)}, so nothing is left out")
    if own_import:
        problems.append(f"code in the key imports {own}, so nothing is left out")
    if writers or dynamic or dynamic_rest or own_import:
        return frozenset(), None, problems
    return cut, split, problems


class CodeKey(NamedTuple):
    """source_key's result."""
    sha: str                        # sha256 of the code held
    files: list[Path]               # the tools/ modules held whole (whose bytes the caller digests)
    problems: list[str]             # why the key holds more than asked
    away: dict[Path, set[str]]      # for each module of `apart`, the names the code held takes from it
    left: dict[Path, tuple[frozenset[str], frozenset[str]]]   # what it leaves out (dread/loaded_code.guard watches it)


def source_key(text: str, path: Path, tools: Path, starts=(), cut: frozenset[str] = POST_DIFF,
               split: tuple[str, str] | None = SPLIT, apart=(), writers: frozenset[str] = DIFF_WRITERS,
               reviewed: dict[str, dict[str, str]] = REVIEWED_DYNAMIC) -> CodeKey:
    """The key of a module's code (its text `text`, at `path` below `tools`: this file's) and of what it imports:
    (sha256 of the code keyed_code holds as code_plan lets it, with what importing each tools/ module it imports but
    never calls runs (import_time); the tools/ modules held whole: those its code in the key calls (_modules), with
    `starts`, and every tools/ module they import, transitively, in their functions too, but this file and the modules
    of `apart`; why the key holds more than `cut` and `split` ask: code_plan's lines, and a module the key holds (or of
    `apart`) that takes a function of `cut` or the split one from this one, or that reaches code by a string or through
    a namespace (_dynamic, but OWN_NAMESPACE and the statements `reviewed` pins), which makes the key leave nothing out;
    for each module of `apart`, the names the code the key holds takes from it (takes_from), for the caller to key that
    module by; what it leaves out: path -> (the definitions whose bodies it leaves out, the function whose rest it
    leaves out), of this file and of each module imported and never called). Every module's text is the one this
    process imported (dread/loaded_code.text), or the file's when it has not imported it."""
    this, tools = path.resolve(), tools.resolve()
    skip = {this} | {Path(a).resolve() for a in apart}
    tree = _parse(text)
    own = path.stem
    memo: dict = {}
    roots = [tools, *sorted(import_graph.path_roots(path, tree))]
    cut, split, problems = code_plan(tree, own, cut, split, memo, writers, roots)
    kept, _ = keyed_code(tree, cut, split, memo)
    used, loaded = _modules(kept, roots, memo)
    used |= {Path(s).resolve() for s in starts}
    parts: dict[Path, list[ast.AST]] = {}
    parts_left: dict[Path, set[str]] = {}
    todo = sorted(loaded)
    while todo:
        m = todo.pop()
        if m in parts or m in used or m in skip:
            continue
        mtree = _parse(loaded_code.text(m))
        mroots = roots + sorted(import_graph.path_roots(m, mtree) - set(roots))
        parts[m], parts_left[m] = import_time(mtree, memo, mroots)
        mused, mloaded = _modules(parts[m], mroots, memo)
        used |= mused
        todo += sorted(mloaded)
    trees: dict[Path, ast.AST] = {}
    whole = import_graph.closure(*sorted(used), tools=tools, skip=skip, trees=trees, read=loaded_code.text)
    parts = {m: p for m, p in parts.items() if m not in whole}
    texts = {p: loaded_code.text(p) for p in trees}

    def takers(module: str, mine: list[ast.AST]) -> set[str]:
        """What the code the key holds takes from `module` (takes_from): `mine` (of the module keyed), the modules held
        whole (a module whose text never names `module` or a script's module takes nothing from it) and what importing
        the others runs."""
        naming = re.compile(rf"\b(?:{'|'.join(re.escape(n) for n in (module, *MAIN_NAMES))})\b")
        return takes_from([mine] + [[t] for p, t in trees.items() if naming.search(texts[p])] + list(parts.values()),
                          module)

    def name(p: Path) -> str:
        return p.relative_to(tools).as_posix() if p.is_relative_to(tools) else str(p)
    left = cut | ({split[0]} if split is not None else set())
    if left:
        taken = takers(own, [])
        taken = left if EVERYTHING in taken else left & taken
        lines = [f"{', '.join(sorted(taken))}: left out of the key, but another module the key holds takes it from "
                 f"{own}"] if taken else []
        held = [(p, [trees[p]]) for p in sorted(trees)] + sorted(parts.items()) + \
            [(a, [_parse(loaded_code.text(a))]) for a in sorted(skip - {this})]
        for p, nodes in held:
            for label, found, pin in _unreviewed(nodes, reviewed.get(name(p), {})):
                lines.append(f"{name(p)}: {label} uses {', '.join(sorted(found))} (not reviewed; its pin: {pin}), so "
                             f"nothing is left out of {own}")
        if lines:
            more = source_key(text, path, tools, starts, frozenset(), None, apart, writers, reviewed)
            return more._replace(problems=problems + lines + more.problems)
    code = [[ast.dump(n) for n in kept],
            [[m.relative_to(tools).as_posix(), [ast.dump(n) for n in p]] for m, p in sorted(parts.items())]]
    away = {a: takers(a.stem, kept) for a in sorted(skip - {this})}
    left_out = {this: (frozenset(cut), frozenset({split[0]} if split is not None else ()))}
    left_out.update((m, (frozenset(parts_left[m]), frozenset())) for m in sorted(parts) if parts_left[m])
    return CodeKey(hashlib.sha256(json.dumps(code).encode()).hexdigest(), sorted(whole), problems, away, left_out)


_diff_source: CodeKey | None = None


def code_key() -> CodeKey:
    """source_key of this file's code (as this process imported it: dread/loaded_code), once per process."""
    global _diff_source
    if _diff_source is None:
        this = Path(__file__).resolve()
        _diff_source = source_key(loaded_code.text(this), this, this.parent, [Path(m.__file__) for m in DIFF_MODULES])
    return _diff_source


def diff_source() -> tuple[str, list[Path]]:
    """(the key of this file's code and of what it imports, source_key: every line of it but the bodies of POST_DIFF
    and the rest of run(); the tools/ modules the key holds whole, DIFF_MODULES among them), once per process."""
    k = code_key()
    return k.sha, k.files


def left_out() -> dict[Path, tuple[frozenset[str], frozenset[str]]]:
    """What diff_source's key leaves out (source_key), which dread/loaded_code.guard watches while diffs are made."""
    return code_key().left


def diff_code() -> list[Path]:
    """The tools/ modules whose files the key holds whole (diff_source): DIFF_MODULES, the ones this file's code in the
    key calls (a function's import included), and every tools/ module they import, transitively, in their functions
    too, this file aside (its code is digested apart, diff_source); sorted by path below tools/."""
    tools = Path(__file__).resolve().parent
    return sorted(diff_source()[1], key=lambda p: p.relative_to(tools).as_posix())


def key_for(names: set[str], left: dict | None = None) -> list:
    """The key of this file's code for another tool that calls `names` of it (tools/name_check.py, takes_from), with
    the digest of each tools/ module that key holds whole: diff_source's, but with what `names` reach of POST_DIFF and
    run() held too (all of it for EVERYTHING), as this process imported it (dread/loaded_code). `left`, when given, gets
    what that key leaves out (source_key), for dread/loaded_code.guard."""
    this = Path(__file__).resolve()
    text = loaded_code.text(this)
    reached = POST_DIFF | {SPLIT[0]} if EVERYTHING in names else _reach(set(names), _binds(_parse(text).body))
    k = source_key(text, this, this.parent, [Path(m.__file__) for m in DIFF_MODULES], POST_DIFF - reached,
                   None if SPLIT[0] in reached else SPLIT)
    if left is not None:
        left.update(k.left)
    return [k.sha, [[p.relative_to(this.parent).as_posix(), loaded_code.digest(p)]
                    for p in sorted(k.files, key=lambda p: p.relative_to(this.parent).as_posix())]]


def toolchain() -> list:
    """What reads, decodes and demangles an object besides the code of tools/: the toolchain pins
    (data/toolchains.json), llvm-cxxfilt (its path and its bytes), the pyelftools that parses the object, the capstone
    that decodes it and the Python that runs them."""
    import elftools
    try:
        import capstone
    except ImportError:
        capstone = None
    cxxfilt = asmdiff.cxxfilt()
    return [digest(ROOT / "data" / "toolchains.json"), cxxfilt, digest(Path(cxxfilt)),
            getattr(elftools, "__version__", None), getattr(capstone, "__version__", None), list(sys.version_info[:3])]


def diff_inputs(version: str, rows: dict[str, dict], no_reloc: bool) -> str:
    """Digest of everything every object's diff reads whole, besides the object itself and the names it looks up in
    data/functions/ (those are each object's own: NameLookups, kept with its diff)."""
    tools = Path(__file__).resolve().parent
    parts = [DIFF_CACHE_VERSION, diff_source()[0],
             # the code that compares (DIFF_MODULES, what this file's diff code names, and what they load), as this
             # process imported it
             [[p.relative_to(tools).as_posix(), loaded_code.digest(p)] for p in diff_code()],
             # the original, and where its functions begin and end
             digest(ROOT / "orig" / version / "exefs" / "main"),
             digest(ROOT / "build" / "recon" / version / "main_eh_functions.json"),
             toolchain(), no_reloc, labels().digest(),
             # the resolver's tables (target_resolver): a change to one of them changes what is compared (of the
             # vtables, the classes and addresses it reads: a count that moves alone, gen_vtable_addresses --write,
             # re-diffs nothing)
             vtable_addresses.digest(), digest(ROOT / "data" / "global_names.csv"),
             # recorded inline special members' copies, with their functions' statuses (verified_copies)
             special_copies.digest_rows(status_of=lambda a: rows.get(f"{a:#x}", {}).get("status")),
             # the bounds a GOT reference is held to (asmdiff.Original.got_bounds)
             digest(asmdiff.GOT_BOUNDS)]
    return hashlib.sha256(json.dumps(parts).encode()).hexdigest()


def names_digest(rows: dict[str, dict]) -> str:
    """sha256 of every (address, name) of data/functions/: what all objects' diffs may look up (DiffSetup)."""
    return hashlib.sha256("\n".join(f"{a},{r['name']}" for a, r in sorted(rows.items())).encode()).hexdigest()


def preload(original) -> None:
    """Load now what a diff reads lazily (the special members' declarations, the vtable and global name tables, the
    recorded special copies with their statuses, the GOT's bounds), so that the digests diff_inputs takes afterwards
    describe what the diffs read, not a later state of the files."""
    labels()
    vtable_addresses.address(vtable_addresses.PREFIX)
    global_names.mapped()
    special_copies.rows()
    special_copies.status(0)
    if hasattr(original, "got_bounds"):
        original.got_bounds()


def diff_path(obj: Path) -> Path:
    return obj.with_name(obj.name + ".diff.json")


def slot_paths(obj: Path) -> list[Path]:
    """Where an object's last DIFF_SLOTS diffs are kept, newest first, one file each: <obj>.diff.json (the newest, which
    tools/progress.py and the others read), then <obj>.diff-1.json, <obj>.diff-2.json, ..."""
    return [diff_path(obj)] + [obj.with_name(f"{obj.name}.diff-{k}.json") for k in range(1, DIFF_SLOTS)]


def swap_path(obj: Path) -> Path:
    """Where promote() puts an older diff aside for a moment (a sibling tools/dread/check_orphans.py prunes too)."""
    return obj.with_name(obj.name + ".diff-swap.json")


def read_slot(path: Path) -> dict | None:
    """The cached diff a slot file holds when it is of this layout (DIFF_CACHE_VERSION; an older check.py's file, a
    file cut short or none at all: None)."""
    try:
        s = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    ok = isinstance(s, dict) and s.get("cache") == DIFF_CACHE_VERSION and isinstance(s.get("object"), str) and \
        isinstance(s.get("inputs"), str) and isinstance(s.get("names"), dict) and \
        isinstance(s.get("labels"), dict) and isinstance(s.get("entries"), list)
    return s if ok else None


def slot_holds(slot: dict | None, obj_digest: str | None, inputs: str, by_name: dict[str, list[int]]) -> bool:
    """Whether a cached diff's key holds now: the object's bytes and `inputs` (diff_inputs) the same as when it was
    diffed, every name it looked up finding the same (lookups_hold), and every file outside the labels' scanned set
    whose declarations it read (its own generated source: asm_labels.Labels.take_outside) declaring the same."""
    return slot is not None and obj_digest is not None and slot["object"] == obj_digest and \
        slot["inputs"] == inputs and lookups_hold(slot["names"], by_name) and labels().holds(slot["labels"])


def keep_as(src: Path, dst: Path) -> None:
    """dst becomes another name for src's content (a hard link, a copy where links are refused), replacing it; a later
    write_json of src replaces src's name only, so dst keeps what src held."""
    dst.unlink(missing_ok=True)
    try:
        os.link(src, dst)
    except OSError:
        import shutil
        shutil.copyfile(src, dst)


def promote(obj: Path, k: int, slot: dict) -> None:
    """Make an object's older diff in slot k (`slot`, as read) its newest, and move the ones that were newer back a
    slot each (the order stays the order of use: the diff a run used last is dropped last). Renames and a link, so
    that no file is written again (a run that goes back to an earlier state promotes every object's diff), with
    <obj>.diff.json in place throughout (tools/progress.py may read it meanwhile). When a step fails, the newest is
    written whole: it must be the diff this run used."""
    paths, swap = slot_paths(obj), swap_path(obj)
    try:
        replace(paths[k], swap)
        for j in range(k - 1, 0, -1):
            if paths[j].exists():
                replace(paths[j], paths[j + 1])
        if paths[0].exists():
            keep_as(paths[0], paths[1])
        replace(swap, paths[0])
    except OSError:
        swap.unlink(missing_ok=True)
        write_json(paths[0], slot)


def store_diff(obj: Path, obj_digest: str | None, inputs: str, seen: dict, read: dict, entries: list[dict],
               keep_older: bool) -> None:
    """Cache a new diff of an object (its bytes' digest, `inputs`, the names it looked up, the labels it read outside
    the scanned files, its entries) as its newest, the ones before it moved back a slot by renames and a link (the
    oldest dropped), or all dropped when not `keep_older` (--no-cache). An object that could not be read (no digest)
    is not cached."""
    if obj_digest is None:
        return
    paths = slot_paths(obj)
    try:
        if keep_older:
            for k in range(len(paths) - 1, 1, -1):
                if paths[k - 1].exists():
                    replace(paths[k - 1], paths[k])
            if len(paths) > 1 and paths[0].exists():
                keep_as(paths[0], paths[1])
        else:
            for p in paths[1:]:
                p.unlink(missing_ok=True)
    except OSError:
        pass   # an older diff not kept costs a later run time only
    write_json(paths[0], {"cache": DIFF_CACHE_VERSION, "object": obj_digest, "inputs": inputs, "names": seen,
                          "labels": read, "entries": entries})


@dataclasses.dataclass(frozen=True)
class Diffing:
    """What every object's diff is made with, and the key that describes it: the original, the function list's names
    (csv_by_name), --no-reloc, and `inputs` (diff_inputs over the same). Made by load_diffing only, and handed whole
    from there to diff_chunk, so that no diff is made with anything its key does not describe."""
    original: asmdiff.Original
    by_name: dict[str, list[int]]
    no_reloc: bool
    inputs: str


def load_diffing(version: str, rows: dict[str, dict], no_reloc: bool) -> Diffing:
    """Load what every object's diff reads (the original, and what preload loads) and digest it with the rest
    (diff_inputs), together: the key then describes what this process diffs with (run(), and each worker of diff_all's
    pool: DiffSetup). CodeChanged when the code that key describes is not the code this process runs (verify_code)."""
    original = asmdiff.Original(version)
    preload(original)
    diffing = Diffing(original, csv_by_name(rows), no_reloc, diff_inputs(version, rows, no_reloc))
    verify_code()
    return diffing


def diff_chunk(chunk: list[tuple[Path, Path, str | None]], diffing: Diffing, keep_older: bool) -> list[list[dict]]:
    """For each (source, object, the object's digest) of a chunk, in order: its diff_entries, cached with the names it
    looked up (NameLookups.seen) and the labels it read outside the scanned files (asm_labels.Labels.take_outside;
    store_diff). One llvm-cxxfilt call for all their symbols (an object's entries read its own symbols' names only, so
    they do not depend on the chunk). Runs in this process or in a worker of diff_all's pool. Before each is kept,
    CodeChanged when this process has since imported a tools/ module the key read with other bytes (a module a function
    imports at its first call: verify_code)."""
    loaded = []
    for src, obj, d in chunk:
        statics: dict[str, asmdiff.ObjStatic] = {}
        loaded.append((src, obj, d, statics, asmdiff.read_object(obj, statics)))
    full_names = demangle(sorted({s for *_, fns in loaded for s in object_symbols(fns)}), strip=False)
    out = []
    for src, obj, d, statics, fns in loaded:
        names = NameLookups(diffing.by_name)
        labels().take_outside()   # (what an earlier diff of this process read is not this one's)
        entries = diff_entries(src, fns, full_names, diffing.original, names, diffing.no_reloc, statics)
        verify_code()
        store_diff(obj, d, diffing.inputs, names.seen, labels().take_outside(), entries, keep_older)
        out.append(entries)
    return out


class InputsChanged(RuntimeError):
    """A worker of diff_all's pool loaded other inputs than the run's key describes: a file changed during the run
    (diff_all then diffs in its own process, whose inputs are the key's)."""


class CodeChanged(InputsChanged):
    """This process imported a tools/ module with other bytes than its key of the code read (dread/loaded_code.verify):
    a module a function imports at its first call, changed after the key was taken, or one module file imported twice.
    A worker that raises it leaves the rest to the run's process; the run's process stops, its diffs not kept (main)."""


def verify_code() -> None:
    """CodeChanged unless the code this process runs is the code its keys read (dread/loaded_code.verify)."""
    try:
        loaded_code.verify()
    except loaded_code.Changed as e:
        raise CodeChanged(str(e)) from None


@dataclasses.dataclass(frozen=True)
class DiffSetup:
    """How a worker of diff_all's pool gets what diff_chunk reads (picklable). The special members' declarations, the
    slowest to read, come from the run, through a file (`handoff`: diff_all writes the run's labels() there, since an
    initializer's arguments larger than a pipe's buffer hold up the start of every worker on Windows); the function
    list, the original and the other tables it loads itself (load_diffing; the original is too large to send), and it
    refuses to work (InputsChanged) unless they give the run's key (`inputs`, diff_inputs) and the run's names
    (`names`, names_digest), so that no diff made from a file changed during the run is cached under the run's key."""
    version: str
    no_reloc: bool
    inputs: str
    names: str
    handoff: str | None = None

    def prepare(self) -> Diffing:
        global _labels
        if self.handoff is not None:
            import pickle
            _labels = pickle.loads(Path(self.handoff).read_bytes())
        rows, _ = load_csv()
        diffing = load_diffing(self.version, rows, self.no_reloc)
        if diffing.inputs != self.inputs or names_digest(rows) != self.names:
            raise InputsChanged("a file the diff reads (data/functions/, a table of data/, the code of tools/ or the "
                                "dump) changed after check.py began")
        return diffing


_pool_state: Diffing | BaseException | None = None   # in a worker of diff_all's pool: DiffSetup.prepare's result


def _pool_init(setup) -> None:
    global _pool_state
    try:
        with loaded_code.guard(left_out()):   # (as in run(): nothing the key leaves out may start)
            _pool_state = setup.prepare()
    except InputsChanged as e:
        _pool_state = e
    except BaseException as e:   # (SystemExit too: returned to the run with each chunk, never a silent worker death)
        _pool_state = RuntimeError(f"a diff worker could not load what it diffs with: {e!r}")


def _pool_diff(chunk: list[tuple[Path, Path, str | None]], keep_older: bool) -> list[list[dict]]:
    if isinstance(_pool_state, BaseException):
        raise _pool_state
    with loaded_code.guard(left_out()):
        return diff_chunk(chunk, _pool_state, keep_older)


def pool_size(jobs: int, pending: int, setup: DiffSetup | None) -> int:
    """How many processes diff_all diffs `pending` objects in: up to `jobs`, at most one per processor and at most
    WINDOWS_POOL_MAX on Windows (ProcessPoolExecutor refuses more there, before any diff); 1, this process alone,
    without a `setup` or with fewer than POOL_MIN to diff."""
    if setup is None or pending < POOL_MIN:
        return 1
    limit = WINDOWS_POOL_MAX if sys.platform == "win32" else jobs
    return max(1, min(jobs, os.cpu_count() or 1, limit))


def shares(pending: list[tuple[Path, Path, str | None]], workers: int) -> list[list[tuple[Path, Path, str | None]]]:
    """The objects to diff as a pool's chunks, largest objects first, each chunk about a (workers * 8)th of their
    bytes (at most DIFF_CHUNK objects, at least one): the work of a diff grows with the object, and a large one left
    for last would keep the run waiting on one worker."""
    def size(obj: Path) -> int:
        try:
            return obj.stat().st_size
        except OSError:
            return 0
    sized = sorted(((size(item[1]), n, item) for n, item in enumerate(pending)), reverse=True)
    target = max(1, sum(s for s, _, _ in sized) // (workers * 8))
    chunks, chunk, held = [], [], 0
    for s, _, item in sized:
        chunk.append(item)
        held += s
        if held >= target or len(chunk) >= DIFF_CHUNK:
            chunks.append(chunk)
            chunk, held = [], 0
    if chunk:
        chunks.append(chunk)
    return chunks


def diff_all(pairs: list[tuple[Path, Path]], diffing: Diffing, cache: bool, jobs: int = 1,
             setup: DiffSetup | None = None) -> tuple[dict[Path, list[dict]], int]:
    """diff_entries for every (source, object), made with `diffing` (load_diffing). The first of an object's cached
    diffs whose key holds (slot_holds: its bytes, diffing.inputs, the names it looked up, the labels it read) is reused,
    and becomes its newest (promote); the rest are diffed in chunks (diff_chunk), in a pool of processes (pool_size)
    when `setup` (DiffSetup) says how a worker loads what it diffs with and at least POOL_MIN are left, else in this
    process (and in this process also when the pool's workers loaded other inputs than `setup` describes:
    InputsChanged), and each new diff becomes its object's newest, the older ones kept up to DIFF_SLOTS. Without
    `cache` (--no-cache) nothing is reused and the older diffs are dropped. Returns (source -> entries, number
    reused)."""
    out: dict[Path, list[dict]] = {}
    pending, promoted = [], []
    for src, obj in pairs:
        d = digest(obj)
        if cache and d is not None:
            for k, path in enumerate(slot_paths(obj)):
                slot = read_slot(path)
                if slot_holds(slot, d, diffing.inputs, diffing.by_name):
                    out[src] = slot["entries"]
                    if k:
                        promoted.append((obj, k, slot))
                    break
            if src in out:
                continue
        pending.append((src, obj, d))
    reused = len(out)
    if promoted:   # renames, each waiting on the file system more than on this process: in threads
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max(1, jobs)) as pool:
            list(pool.map(lambda p: promote(*p), promoted))
    if not pending:
        return out, reused
    workers = pool_size(jobs, len(pending), setup)
    chunks = shares(pending, workers) if workers > 1 else \
        [pending[i:i + DIFF_CHUNK] for i in range(0, len(pending), DIFF_CHUNK)]
    done = 0   # chunks diffed
    if workers > 1:
        from concurrent.futures import ProcessPoolExecutor
        if setup.handoff is not None:
            import pickle
            Path(setup.handoff).parent.mkdir(parents=True, exist_ok=True)
            Path(setup.handoff).write_bytes(pickle.dumps(labels()))
        try:
            with ProcessPoolExecutor(min(workers, len(chunks)), initializer=_pool_init, initargs=(setup,)) as pool:
                for part in pool.map(functools.partial(_pool_diff, keep_older=cache), chunks):
                    out.update((src, entries) for (src, _obj, _d), entries in zip(chunks[done], part))
                    done += 1
        except InputsChanged as e:
            # This process's inputs are those of the key (run() loaded and digested them together): it diffs the rest.
            print(f"note: {e}; the rest are diffed in this process, with what it loaded at the start", file=sys.stderr)
        finally:
            if setup.handoff is not None:
                Path(setup.handoff).unlink(missing_ok=True)
    for chunk in chunks[done:]:
        part = diff_chunk(chunk, diffing, cache)
        out.update((src, entries) for (src, _obj, _d), entries in zip(chunk, part))
    return out, reused


def compile_all(version: str, srcs: list[Path], jobs: int, cache: bool) -> tuple[list[Path | None], int]:
    """(the object of each source, None where it failed; how many the compiler ran for, the rest from the cache)."""
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(jobs) as pool:
        built = list(pool.map(lambda s: compile_source(version, s, cache), srcs))
    return [obj for obj, _ in built], sum(1 for _, ran in built if ran)


def compile_only(version: str, jobs: int, cache: bool = True) -> int:
    """Build every source and report failures; nothing is read from orig/ or written to data/."""
    srcs = sources()
    objects, ran = compile_all(version, srcs, jobs, cache)
    failed = sum(1 for o in objects if o is None)
    print(f"{len(srcs)} sources compiled, {failed} failed ({ran} by the compiler, {len(srcs) - ran} from the cache)")
    return 1 if failed else 0


def wrong_references(original: asmdiff.Original, by_name: dict[str, list[int]],
                     where: dict[str, list[tuple[Path, str]]], addresses: set[str],
                     skip: set[str] = frozenset(), notes: dict[str, str] | None = None) -> list[tuple[str, str, str]]:
    """[(address, function, finding)] for the failing findings of tools/ref_check.py in the non-matching
    functions at `addresses` (`skip`: functions that match in bytes and were demoted for a RELOC line, which
    says the same thing already). `notes` maps the address of a NON_MATCHING(minor) function to its note:
    there a callee or global the original does not have fails unless the note names it."""
    notes = notes or {}
    objects = sorted({obj for a in addresses - skip for obj, _ in where.get(a, [])})
    if not objects:
        return []
    rodata, got = ref_check.ranges(original)
    out = []
    for obj in objects:
        for row in ref_check.object_findings(obj, original, by_name, rodata, got):
            if row["address"] in addresses:
                out += [(row["address"], row["function"], f["text"])
                        for f in ref_check.failing(row, notes.get(row["address"]))]
    return sorted(set(out))


def stale_verdicts(table: dict[int, dict], statuses: dict[str, str], where: dict[str, list[tuple[Path, str]]],
                   digest_of=None, functional: set[str] | frozenset[str] = frozenset(),
                   warned: list[tuple[str, str]] | None = None,
                   demote: dict[int, dict] | None = None) -> list[tuple[str, str]]:
    """[(address, why)] for the rows of data/equivalence.csv that still say `pass` (retired with RULES 6), and for a
    claim row whose digest is of an older format that no longer matches (--restamp's to decide): the verdict
    problems that fail the check. A `proved`, `tested` or `behaves` row whose function has the row's status
    and rules but whose code changed goes to `demote` (address -> the row), which --update rewrites `stale`; every
    other way such a row no longer describes the tree, and a function marked NON_MATCHING(functional) (`functional`,
    addresses) without a `behaves` row, goes to `warned` as (address, why) (the module's docstring). `statuses` maps
    an address to its status in src/, `where` to the (object, symbol) pairs defining it; `digest_of(object, symbol)`
    returns equiv_test.digests of that function, the digests a current row may carry (today's format only; the
    objects are read by default)."""
    objects: dict[Path, dict[str, tuple[str, ...]]] = {}

    def read(obj: Path, symbol: str) -> tuple[str, ...] | None:
        if obj not in objects:
            objects[obj] = {f.symbol: equiv_test.digests_of(f) for f in asmdiff.read_object(obj)}
        return objects[obj].get(symbol)

    digest_of = digest_of or read
    warned = [] if warned is None else warned
    demote = {} if demote is None else demote
    out = []
    for a in sorted(table):
        row = table[a]
        verdict = row["verdict"]
        addr = f"{a:#x}"
        if verdict == "pass":
            out.append((addr, "a `pass` verdict, retired with rules 6 (owner, 2026-12-01: only a proof grants tier "
                              "2): judge the function again (tools/equiv_test.py --write <file>)"))
            continue
        if verdict not in (equiv_test.PROVED, equiv_test.BEHAVES, equiv_test.TESTED):
            continue
        status = statuses.get(addr)
        want = "M" if verdict == equiv_test.BEHAVES else "m"
        if status != want:   # (no figure counts it: a proved or tested row counts for an m, a behaves row for an M)
            warned.append((addr, "no function of src/ is defined at it" if status is None else
                           f"its status is {status}, not {want}: the verdict belongs to other code"))
            continue
        if not equiv_test.rules_current(row):   # (no figure counts it: equiv_test.addresses_with() reads the rules)
            warned.append((addr, f"judged under rules {row['rules']}, the test is at {equiv_test.RULES}"))
            continue
        digests = [digest_of(obj, symbol) for obj, symbol in where.get(addr, [])]
        if not any(d is not None and equiv_test.current(row, d, verdict) for d in digests):
            if not row["digest"].startswith(f"{equiv_test.DIGEST}:"):
                # (an older format's digest may still be of this code: --restamp decides, never a demotion)
                out.append((addr, f"its digest is not in today's format ({equiv_test.DIGEST}): `tools/equiv_test.py "
                                  "--restamp --write` rewrites it when its code is unchanged"))
                continue
            demote[a] = row
            continue
        if verdict == equiv_test.BEHAVES and addr not in functional:   # (current: the functional figure counts it)
            warned.append((addr, "a current `behaves` verdict, but the function is not marked "
                                 "NON_MATCHING(functional): mark it"))
    for addr in sorted(functional):
        row = table.get(int(addr, 16))
        if statuses.get(addr) == "M" and (row is None or row["verdict"] != equiv_test.BEHAVES):
            warned.append((addr, "marked NON_MATCHING(functional) without a `behaves` verdict "
                                 "(tools/equiv_test.py --any-kind --write <file>)"))
    return out


def leftover_rows(table: dict[int, dict], statuses: dict[str, str]) -> list[tuple[str, str]]:
    """[(address, why)] for the rows of data/equivalence.csv that stale_verdicts() says nothing of (any verdict but
    proved, behaves, tested and pass: `fail`, `inconclusive`, `stale`) and whose function is a byte match now or is
    defined by no source (equiv_test.prunable). A row of such a function claims nothing, so this is a warning."""
    kept = {a: r for a, r in table.items() if r["verdict"] not in ("pass", equiv_test.PROVED, equiv_test.BEHAVES,
                                                                   equiv_test.TESTED)}
    return [(f"{a:#x}", why) for a, why in equiv_test.prunable(kept, statuses)]


UNJUDGED_SHOWN = 10   # EQUIV-UNJUDGED lines printed before the count; there are hundreds of older minors


def unjudged_minors(table: dict[int, dict], statuses: dict[str, str]) -> list[str]:
    """The addresses of the functions of src/ marked NON_MATCHING(minor) (status m) that have no row in
    data/equivalence.csv, or only a `stale` one: a minor mark no test or proof backs today. A warning, not a failure
    (the module's docstring): older minors were never judged."""
    return sorted((a for a, s in statuses.items() if s == "m" and table.get(int(a, 16), {}).get("verdict") in
                   (None, equiv_test.STALE)), key=lambda a: int(a, 16))


def status_report(results: dict, rows: dict, reloc_lines: dict, show_all: bool = False) -> tuple[list[str], int]:
    """The status lines (each function's relocation lines first) and the number of regressions (O before, not O
    now). One line per function that does not match, every one with show_all (--all): the matching ones made a
    97,809-line, 6.9 MB log a run (the CI cuts, 2026-12-14). A REGRESSION line is never left out, nor a relocation
    line, and a count says how many matching functions were."""
    out, regressions, hidden = [], 0, 0
    for addr, (status, name, score) in sorted(results.items()):
        flag = ""
        if rows.get(addr, {}).get("status") == "O" and status != "O":
            flag = "  REGRESSION (was O)"
            regressions += 1
        out += reloc_lines.get(addr, [])
        if status == "O" and not show_all:
            hidden += 1
            continue
        out.append(f"{status}  {addr}  {score:6.1%}  {name}{flag}")
    if hidden:
        out.append(f"({hidden} matching functions not listed; --all lists every function)")
    return out, regressions


def summary_counts(results: dict, rows: dict) -> tuple[dict[str, int], dict[str, int]]:
    """The summary line's O/m/M/W counts, as tools/progress.py counts them: a function whose row of
    data/functions/ has status L (library; `--update` never rewrites it) is left out and counted apart. An
    address with no row counts. Returns (counted, library), each keyed by status letter."""
    counted = dict.fromkeys("OmMW", 0)
    library = dict.fromkeys("OmMW", 0)
    for addr, v in results.items():
        into = library if rows.get(addr, {}).get("status") == "L" else counted
        if v[0] in into:
            into[v[0]] += 1
    return counted, library


def library_clause(library: dict[str, int]) -> str:
    """The text appended to the summary line for the library rows left out of it ('' when there are none)."""
    shown = [f"{k} {n}" for k, n in library.items() if n]
    return f" (library rows, not counted: {', '.join(shown)})" if shown else ""


def stale_notes(statuses: dict[str, str], marked: dict[str, tuple[str, str]]) -> list[tuple[str, str, str]]:
    """(address, kind, file) of each function that matches (O) yet still carries a `// NON_MATCHING(<kind>)` note
    (`marked`: address -> (kind, file of the definition)): a note the match made stale, which the source then
    states wrongly. A warning, not a failure (the module's docstring): taking the comment out changes no code."""
    return sorted(((a, kind, f) for a, (kind, f) in marked.items() if statuses.get(a) == "O"),
                  key=lambda r: int(r[0], 16))


def unchecked_ratchet(unchecked: Counter, unresolved_of: dict[str, list[str]], results: dict[str, tuple],
                      args: argparse.Namespace, failed: bool,
                      classes_of: dict[str, tuple[Counter, list[str]]] | None = None,
                      notes_of: dict[str, list[str]] | None = None) -> list[tuple[str, str, int, int]]:
    """Compare the unchecked relocations with data/reloc_ceiling.csv (tools/dread/reloc_ceiling.py): print the
    counts, one `UNCHECKED` line per scope and kind above its ceiling, and with --update write the lowered ceiling,
    raised only for the --raise-reloc-ceiling scopes whose references all fall in approved classes that
    --reloc-class names and pass their per-site checks (`classes_of`, scope -> (class -> count, problems):
    reloc_ceiling.classify); a scope that does not prints `REFUSED` and keeps its rise. Each raised row records its
    reason. A `section` line adds why each reference tried as a value lookup table stayed unchecked (`notes_of`,
    scope -> `+offset why`). Returns the rises that fail the run."""
    rows = reloc_ceiling.read_rows()
    committed = {k: n for k, (n, _r) in rows.items()}
    reasons = {k: r for k, (_n, r) in rows.items() if r}
    current = dict(unchecked)
    classes_of = classes_of or {}
    raise_scopes, refused = raise_allowed(current, committed, classes_of, args)
    for scope, why in refused:
        print(f"REFUSED  {scope}  {results.get(scope_address(scope), (None, '?'))[1]}: its ceiling is not raised: "
              + "; ".join(why))
    ceiling = committed
    if args.update and not failed:
        ceiling = reloc_ceiling.lowered(current, committed, raise_scopes)
        reasons = {k: r for k, r in reasons.items() if k in ceiling}
        for key, n in ceiling.items():
            scope = key[0]
            # raised: lowered() raises only raise_scopes (a split of the pooled row only moves its counts)
            if n > committed.get(key, 0) and (scope in raise_scopes or scope == reloc_ceiling.GENERATED):
                found = (sum((classes_of.get(s, (Counter(),))[0] for s, _k in current
                              if reloc_ceiling.is_generated(s) and s in raise_scopes), Counter())
                         if scope == reloc_ceiling.GENERATED else classes_of.get(scope, (Counter(),))[0])
                reasons[key] = reloc_ceiling.raise_reason(found, raised_by(args), time.strftime("%Y-%m-%d"),
                                                          getattr(args, "raise_why", None) or "", compared_of(args))
        # a row whose references fell keeps its reason with the classes it has left (never one it gains)
        for key, reason in list(reasons.items()):
            named, _p = reloc_ceiling.parse_reason(reason)
            if key[0] in classes_of and named is not None:
                found = classes_of[key[0]][0]
                if +found != named and all(n <= named.get(c, 0) for c, n in found.items()) and +found:
                    reasons[key] = reloc_ceiling.with_classes(reason, found)
        if ceiling != committed or reasons != {k: r for k, (_n, r) in rows.items() if r}:
            # each row --update changes, so a run whose committed file then differs says which (addresses only)
            for key in sorted(set(ceiling) | set(committed), key=reloc_ceiling._order):
                if ceiling.get(key, 0) != committed.get(key, 0):
                    print(f"CEILING  {key[0]}  {key[1]} {committed.get(key, 0)} -> {ceiling.get(key, 0)}")
            reloc_ceiling.write(ceiling, reasons=reasons)
    elif args.update:
        print("unchecked relocations: a source failed to compile, so data/reloc_ceiling.csv is left as it was")
    # every row's reason against what the references are now (classify) and data/reloc_classes.csv
    reason_failures = []
    if not failed:
        table = reloc_ceiling.read_classes()
        for key in sorted(ceiling, key=reloc_ceiling._order):
            reason = reasons.get(key, "")
            if not reason or key[0] not in classes_of:
                continue
            for why in reloc_ceiling.reason_problems(reason, classes_of[key[0]][0], table):
                print(f"CEILING-REASON  {key[0]}  {key[1]}: {why}")
                reason_failures.append((key[0], f"reason of {key[1]}", 0, 0))
        if reason_failures:
            print(f"{len(reason_failures)} reason(s) of data/reloc_ceiling.csv do not hold: a raised row's classes "
                  "must be what check.py finds for the function now, each approved; raise it again "
                  "(--raise-reloc-ceiling) or give its targets names")

    def total(counts: dict, generated: bool) -> Counter:
        c = Counter()
        for (scope, kind), n in counts.items():
            if reloc_ceiling.is_generated(scope) == generated:
                c[kind] += n
        return c

    def kinds(c: Counter) -> str:
        return f"{sum(c.values())} (" + (", ".join(f"{k} {v}" for k, v in sorted(c.items(), key=lambda kv: -kv[1]))
                                         or "none") + ")"
    print(f"unchecked relocations: hand-written {kinds(total(current, False))}, generated {kinds(total(current, True))}; "
          f"ceiling (data/reloc_ceiling.csv): hand-written {sum(total(ceiling, False).values())}, "
          f"generated {sum(total(ceiling, True).values())}")
    rises = reloc_ceiling.rises(current, ceiling)
    for scope, kind, n, limit in rises:
        name = None if scope == reloc_ceiling.GENERATED else results.get(scope_address(scope), (None, '?'))[1]
        print(unchecked_line(scope, kind, n, limit, name, unresolved_of.get(scope, []), (notes_of or {}).get(scope)))
    if rises:
        print(f"{len(rises)} counts of unchecked relocations rose above data/reloc_ceiling.csv: those targets are "
              "never compared with the original's, so a wrong callee or global there would pass. Give each target a "
              "name that resolves to its address: fn_<addr>/g_unk_<addr>, a function name unique in data/functions/ "
              "(tools/rename.py), a global in data/global_names.csv (tools/rename_global.py), or a declaration "
              "under include/ that names its address. A target that cannot carry an address and that check.py does "
              "not verify itself is allowed only by the coordinator raising that one function's ceiling, and only "
              "for the classes data/reloc_classes.csv approves (the owner's standing approvals of 2026-12-04 and "
              "2026-12-08), with each reference's evidence in the pull request. The classes of each function's "
              "unchecked references, what a person must compare for a class check.py cannot, and the command only "
              "when every class is approved and checked by check.py:")
        table = reloc_ceiling.read_classes()
        for scope in sorted({s for s, _k, _n, _c in rises if not reloc_ceiling.is_generated(s)},
                            key=lambda s: int(s, 16)):
            found, problems = classes_of.get(scope, (Counter(), []))
            listed = ", ".join(f"{c} {n}" for c, n in sorted(found.items())) or "not sorted"
            why = reloc_ceiling.refusals(found, problems, set(found), table)
            if why or not found:
                print(f"  {scope}: {listed}; not allowed: " + ("; ".join(why) or "no classes known"))
            else:
                print(f"  {scope}: {listed}: python tools/check.py --version {args.version} --update "
                      f"--raise-reloc-ceiling {scope} --reloc-class {','.join(sorted(found))} --raise-why \"<why>\"")
    lower = reloc_ceiling.falls(current, ceiling)
    if lower:
        print(f"{len(lower)} ceilings of data/reloc_ceiling.csv are above their counts: `check.py --update` lowers "
              "them; commit the file")
    elif args.update and ceiling != committed:
        print("data/reloc_ceiling.csv written")
    return rises + reason_failures


def unchecked_line(scope: str, kind: str, n: int, limit: int, name: str | None, targets: list[str],
                   notes: list[str] | None) -> str:
    """The `UNCHECKED` line of a count above its ceiling (unchecked_ratchet; tools/trymatch.py through
    object_checks): `name` the function's (None for the pooled generated row), `targets` the `use name` of each
    unresolved reference, `notes` why each section reference tried as a value lookup table stayed unchecked."""
    if reloc_ceiling.is_generated(scope):
        shown = "" if name is None else f"  {name}"
        return (f"UNCHECKED  {scope}{shown}  {kind} {n} > ceiling {limit}: a generator now emits references "
                "check.py cannot compare (fix the generator)")
    what = ""
    if kind == "unresolved":
        what = ": " + ", ".join(targets[:8]) + (f" and {len(targets) - 8} more" if len(targets) > 8 else "")
    elif kind == "section" and notes:
        what = ": " + "; ".join(notes[:4])
    return f"UNCHECKED  {scope}  {name}  {kind} {n} > ceiling {limit}{what}"


def scope_address(scope: str) -> str:
    """The function address of a ceiling scope (`0x71...` or `generated:0x71...`), the key of run()'s results."""
    return scope[len(reloc_ceiling.GENERATED_PREFIX):] if scope.startswith(reloc_ceiling.GENERATED_PREFIX) else scope


def raised_by(args: argparse.Namespace) -> str:
    """Who raises a ceiling: --raised-by, else git's user.name in this checkout."""
    given = (getattr(args, "raised_by", None) or "").strip()
    if given:
        return given
    try:
        return subprocess.run(["git", "config", "user.name"], cwd=ROOT, capture_output=True, text=True,
                              check=False).stdout.strip() or "unknown"
    except OSError:
        return "unknown"


def compared_of(args: argparse.Namespace) -> dict[str, str]:
    """The coordinator's evidence for the classes check.py cannot compare (reloc_ceiling.COMPARED): class -> text."""
    text = (getattr(args, "own_table_compared", None) or "").strip()
    return {reloc_ceiling.OWN_TABLE: text} if text else {}


def raise_allowed(current: dict, committed: dict, classes_of: dict[str, tuple[Counter, list[str]]],
                  args: argparse.Namespace) -> tuple[set[str], list[tuple[str, list[str]]]]:
    """(scopes whose ceiling --raise-reloc-ceiling may raise, [(scope, why refused)]). The scopes asked for (`all`:
    every scope; `generated`: every generated function's) that have a count above their ceiling are each sorted
    (classes_of) and judged (reloc_ceiling.refusals) against data/reloc_classes.csv and --reloc-class. While the
    file pools generated sources, the pool is raised only when no generated scope is refused."""
    asked = set(getattr(args, "raise_reloc_ceiling", None) or ())
    if not asked:
        return set(), []
    rising = {s for s, _k, _n, _c in reloc_ceiling.rises(current, committed)}
    if reloc_ceiling.GENERATED in rising:   # the pooled row rose: its functions are judged one by one
        rising |= {s for s, _k in current if reloc_ceiling.is_generated(s)}
    targets = {s for s in rising if s != reloc_ceiling.GENERATED and (
        "all" in asked or s in asked or (reloc_ceiling.GENERATED in asked and reloc_ceiling.is_generated(s)))}
    table = reloc_ceiling.read_classes()
    named = set(getattr(args, "reloc_class", None) or ())
    allowed, refused = set(), []
    for scope in sorted(targets):
        found, problems = classes_of.get(scope, (Counter(), []))
        why = reloc_ceiling.refusals(found, problems, named, table, compared_of(args))
        if not found:
            why = why or ["its references were not sorted (no matching definition in this run)"]
        if why:
            refused.append((scope, why))
        else:
            allowed.add(scope)
    if any(s == reloc_ceiling.GENERATED for s, _k in committed) and any(
            reloc_ceiling.is_generated(s) for s, _w in refused):
        allowed = {s for s in allowed if not reloc_ceiling.is_generated(s)}
    return allowed, refused


def static_uses(entries) -> list[inline_statics.Use]:
    """Every reference to a guard or an inline-function static that the matching functions among `entries` (diff
    entries, diff_entries) make, for inline_statics.verify."""
    return [inline_statics.Use(f"{e['address']:#x}", sym, use, where)
            for e in entries if e["matching"] for sym, use, where, _name in e.get("statics", [])]


def owned_uses(entries) -> list[inline_statics.Use]:
    """Every reference to a static of a matching function of the same object that agrees with that function's
    (diff_entries, owned_statics), keyed by inline_statics.owned_key, for inline_statics.verify_owned."""
    return [inline_statics.Use(f"{e['address']:#x}", key, use, where)
            for e in entries if e["matching"] for key, use, where, _name in e.get("owned", [])]


def with_statics(e: dict, verified: dict[str, int],
                 owned: dict[str, int] | None = None) -> tuple[Counter, Counter, list[list[str]]]:
    """An entry's (checked, unchecked, unresolved) once its references to verified guards and statics
    (dread/inline_statics.py: `verified` the inline ones, `owned` those of a function of the same object, by key)
    count as checked (kind `static`) instead of unresolved."""
    checked, unchecked, unresolved = Counter(e["checked"]), Counter(e["unchecked"]), list(e["unresolved"])
    refs = [(sym in verified, use, name) for sym, use, _where, name in e.get("statics", [])]
    refs += [(key in (owned or {}), use, name) for key, use, _where, name in e.get("owned", [])]
    for ok, use, name in refs:
        if ok and [use, name] in unresolved:
            unresolved.remove([use, name])
            unchecked["unresolved"] -= 1
            checked["static"] += 1
    return checked, +unchecked, unresolved


@dataclasses.dataclass
class TreeVerdicts:
    """What run() verifies across the tree before it judges each matching function (tree_verdicts): the guards' and
    inline-function statics' references (inline_statics.verify), the statics of matched functions (verify_owned)
    and the template instances' and destructors' matched definitions (verify_instances)."""
    statics_uses: list
    owned_found: list
    statics_ok: dict
    statics_recordable: dict
    statics_problems: list
    owned_ok: dict
    owned_problems: list
    instances: dict

    @functools.cached_property
    def static_reason(self) -> dict[str, str]:
        """Why each unverified inline static is (classify)."""
        return {p.symbol: p.reason for p in self.statics_problems}

    @functools.cached_property
    def owned_reason(self) -> dict[str, str]:
        return {p.symbol: p.reason for p in self.owned_problems}

    @functools.cached_property
    def static_reasons(self) -> dict[str, set[str]]:
        """Every reason against each (with_registrations: a registered static passes when one user is its only
        problem)."""
        out: dict[str, set[str]] = {}
        for p in self.statics_problems + self.owned_problems:
            out.setdefault(p.symbol, set()).add(p.reason)
        return out


def tree_verdicts(entries: list[tuple[Path, dict]], recorded: dict[str, int], region, named, update: bool,
                  skip: list[Path]) -> TreeVerdicts:
    """TreeVerdicts of `entries` (every source's diff entries; run() gives the whole tree's, object_checks one
    object's with the index's rows of the rest). `named`: a function giving inline_statics.named_addresses, called
    only when some static is referenced. `skip`: the identification samples, left out of the instances."""
    statics_uses = static_uses(e for _src, e in entries)
    owned_found = owned_uses(e for _src, e in entries)
    names = named() if statics_uses or owned_found else frozenset()
    # A matched function's own static at the same address is another symbol there too (as verify_owned counts the
    # inline ones for the own statics).
    statics_ok, recordable, problems = inline_statics.verify(statics_uses, recorded, region, names, update=update,
                                                             others=owned_found)
    owned_ok, owned_problems = inline_statics.verify_owned(owned_found, region, names, statics_uses)
    return TreeVerdicts(statics_uses, owned_found, statics_ok, recordable, problems, owned_ok, owned_problems,
                        verify_instances(entries, skip))


@dataclasses.dataclass
class EntryVerdict:
    """One matching function judged against the tree's verdicts (judge_entry): its checked and unchecked counts and
    unresolved references once the verified ones count as checked, its wrong instance calls and destructors, the
    registrations verified, and what a raise of its ceiling would sort (reloc_ceiling.classify)."""
    checked: Counter
    unchecked: Counter
    unresolved: list
    wrong: list
    instance_wrong: int
    destructor_wrong: int
    registrations: int
    classes: Counter
    problems: list


def judge_entry(e: dict, tree: TreeVerdicts) -> EntryVerdict:
    """A matching entry's references to verified statics, template instances, destructors and registered statics
    counted as checked (with_statics, with_instances, with_destructors, with_registrations), the wrong ones returned
    as mismatches, and the classes of what stays unchecked (reloc_ceiling.classify): run()'s judgement of one function,
    which tools/trymatch.py makes of one object (object_checks)."""
    checked, unchecked, unresolved = with_statics(e, tree.statics_ok, tree.owned_ok)
    wrong = with_instances(e, tree.instances, checked, unchecked, unresolved)
    instance_wrong = len(wrong)
    # Statics registered for destruction at exit (owner, 2026-12-10; issue #1174): checked, not raised.
    dtor_wrong, dtors_ok = with_destructors(e, tree.instances, checked, unchecked, unresolved)
    wrong += dtor_wrong
    registrations = with_registrations(e, dtors_ok, tree.statics_ok, tree.owned_ok, tree.static_reasons,
                                       tree.statics_recordable, checked, unchecked, unresolved)
    unchecked = +unchecked
    found, problems = Counter(), []
    if unchecked:   # what a raise of this scope's ceiling would allow (reloc_ceiling.classify)
        static_reason, owned_reason = tree.static_reason, tree.owned_reason
        found, problems = reloc_ceiling.classify(
            unchecked, unresolved,
            [(s, u, n, static_reason.get(s, "")) for s, u, _w, n in e.get("statics", []) if s not in tree.statics_ok],
            [(k, u, n, owned_reason.get(k, "")) for k, u, _w, n in e.get("owned", []) if k not in tree.owned_ok],
            {k for k, *_ in e.get("owned", [])}, e.get("sections", []), e.get("atexit", False))
    return EntryVerdict(checked, unchecked, unresolved, wrong, instance_wrong, len(dtor_wrong), registrations,
                        found, problems)


STATIC_UNVERIFIED_SHOWN = 10   # STATIC-UNVERIFIED lines printed per reason before the count


def report_statics(problems: list[inline_statics.Problem], verified: dict[str, int], recordable: dict[str, int],
                   uses: list[inline_statics.Use], recorded: dict[str, int], entries, args: argparse.Namespace,
                   failed: bool) -> int:
    """Print the guards' and inline-function statics' verification (dread/inline_statics.py): a `STATIC` line per
    disagreement or unrecorded address (they fail the run), `STATIC-UNVERIFIED` notes for the symbols left
    unverified otherwise (the first few of each reason, then counts), and a count of what was verified. With
    --update (and every source compiled) write data/inline_statics.csv. Returns the number of failing problems."""
    names = {sym: name for e in entries for sym, _use, _where, name in e.get("statics", [])}
    refs = Counter(u.symbol for u in uses)
    failing = [p for p in problems if p.fails]
    for p in failing:
        print(f"STATIC  {names.get(p.symbol, p.symbol)}  {p.reason}: {p.why}")
    by_reason: dict[str, list[inline_statics.Problem]] = {}
    for p in problems:
        if not p.fails:
            by_reason.setdefault(p.reason, []).append(p)
    for reason, ps in sorted(by_reason.items()):
        for p in ps[:STATIC_UNVERIFIED_SHOWN]:
            print(f"STATIC-UNVERIFIED  {names.get(p.symbol, p.symbol)}  {reason}: {p.why}")
    n = sum(refs[s] for s in verified)
    print(f"guards and inline-function statics: {n} references to {len(verified)} objects verified; not verified: "
          + (", ".join(f"{reason} {sum(refs[p.symbol] for p in ps)} references to {len(ps)} objects"
                       for reason, ps in sorted(by_reason.items())) or "none")
          + f"; data/inline_statics.csv records {len(recorded)}")
    if failing:
        print(f"{len(failing)} guards or inline-function statics failed: one named with two addresses (the source "
              "names one object where the original has two: give the helpers distinct names) or with an address "
              "other than data/inline_statics.csv's, or an address the file does not record yet (check.py --update "
              "records it; commit the file)")
    if args.update and not failed:
        after = inline_statics.recorded_after(recordable, {u.symbol for u in uses}, recorded)
        if after != recorded:
            inline_statics.write(after)
            print("data/inline_statics.csv written")
    return len(failing)


def report_owned(problems: list[inline_statics.Problem], verified: dict[str, int], uses: list[inline_statics.Use],
                 entries) -> None:
    """Print the verification of the statics of matched functions (inline_statics.owned, verify_owned): the
    references checked against the address their function encodes, and those left unchecked by reason, with the
    first few of each as `STATIC-UNVERIFIED` notes. None fails the run (a reference that disagrees with its
    function is a RELOC line, kind `static`)."""
    names = {key: name for e in entries for key, _use, _where, name in e.get("owned", [])}
    refs = Counter(u.symbol for u in uses)
    by_reason: dict[str, list[inline_statics.Problem]] = {}
    for p in problems:
        by_reason.setdefault(p.reason, []).append(p)
    for reason, ps in sorted(by_reason.items()):
        for p in ps[:STATIC_UNVERIFIED_SHOWN]:
            print(f"STATIC-UNVERIFIED  {names.get(p.symbol, p.symbol)}  {reason}: {p.why}")
    print(f"statics of matched functions: {sum(refs[s] for s in verified)} references to {len(verified)} objects "
          "verified against their function's; not verified: "
          + (", ".join(f"{reason} {sum(refs[p.symbol] for p in ps)} references to {len(ps)} objects"
                       for reason, ps in sorted(by_reason.items())) or "none"))


def raise_scopes(text: str) -> list[str]:
    """--raise-reloc-ceiling's value: comma-separated function addresses (`generated:<addr>` for a generated
    function's), `generated` (every generated function's) or `all`."""
    out = []
    for s in filter(None, (s.strip() for s in text.split(","))):
        if s in ("all", reloc_ceiling.GENERATED):
            out.append(s)
            continue
        prefix = reloc_ceiling.GENERATED_PREFIX if s.startswith(reloc_ceiling.GENERATED_PREFIX) else ""
        try:
            out.append(f"{prefix}{int(s[len(prefix):], 16):#x}")
        except ValueError:
            raise argparse.ArgumentTypeError(f"{s!r} is not a function address, `generated:<addr>`, `generated` "
                                             "or `all`")
    return out


def reloc_classes_arg(text: str) -> list[str]:
    """--reloc-class's value: comma-separated classes of tools/dread/reloc_ceiling.py."""
    out = [c.strip() for c in text.split(",") if c.strip()]
    bad = [c for c in out if c not in reloc_ceiling.CLASSES]
    if bad:
        raise argparse.ArgumentTypeError(f"{', '.join(bad)}: not a class ({', '.join(reloc_ceiling.CLASSES)})")
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", help="dump version to diff against (required unless --compile-only)")
    ap.add_argument("--update", action="store_true", help="write statuses into data/functions/")
    ap.add_argument("-j", "--jobs", type=int, default=8,
                    help="parallel compiles, and processes that diff (at most one per processor; diff_all)")
    ap.add_argument("--all", action="store_true",
                    help="list every function's status line; by default only those that do not match (O lines left out)")
    ap.add_argument("--no-reloc", action="store_true", help="skip the relocation target check")
    ap.add_argument("--compile-only", action="store_true",
                    help="only compile every source with the project toolchain; needs no dump (hosted CI)")
    ap.add_argument("--no-cache", action="store_true",
                    help="rebuild and rediff every source, ignoring (and refreshing) the caches")
    ap.add_argument("--wait", type=float, default=30, metavar="MINUTES",
                    help="how long to wait for another run that holds build/check/<version>/ (default 30)")
    ap.add_argument("--raise-reloc-ceiling", type=raise_scopes, metavar="SCOPE[,SCOPE...]",
                    help="with --update, --reloc-class and --raise-why (the coordinator only): set these scopes' rows "
                         "of data/reloc_ceiling.csv to their counts even when that raises them (function addresses, "
                         "`generated:<addr>`, `generated`, or `all`), each only when every unchecked reference falls "
                         "in a class data/reloc_classes.csv approves and --reloc-class names")
    ap.add_argument("--reloc-class", type=reloc_classes_arg, metavar="CLASS[,CLASS...]",
                    help="with --raise-reloc-ceiling: the classes of the references the raise allows "
                         f"({', '.join(reloc_ceiling.CLASSES)}; tools/dread/reloc_ceiling.py)")
    ap.add_argument("--raise-why", metavar="TEXT",
                    help="with --raise-reloc-ceiling: why, written into each raised row's reason (the pull request, "
                         "the evidence)")
    ap.add_argument("--raised-by", metavar="NAME", help="with --raise-reloc-ceiling: who (default: git's user.name)")
    ap.add_argument("--own-table-compared", metavar="EVIDENCE",
                    help="with --raise-reloc-ceiling and --reloc-class own-table: what the coordinator compared (each "
                         "jump table target against the original's), written into the reason; an own-table raise is "
                         "refused without it")
    args = ap.parse_args()
    if not args.compile_only and not args.version:
        ap.error("--version is required unless --compile-only")
    if args.raise_reloc_ceiling and not args.update:
        ap.error("--raise-reloc-ceiling needs --update")
    if args.raise_reloc_ceiling and not (args.reloc_class and (args.raise_why or "").strip()):
        ap.error("--raise-reloc-ceiling needs --reloc-class (the classes it allows) and --raise-why (the reason)")
    if (args.reloc_class or args.raise_why or args.raised_by or args.own_table_compared) and not args.raise_reloc_ceiling:
        ap.error("--reloc-class, --raise-why, --raised-by and --own-table-compared go with --raise-reloc-ceiling")
    if ";" in (args.own_table_compared or "") or ";" in (args.raised_by or ""):
        ap.error("--own-table-compared and --raised-by may not contain `;` (it separates the reason's parts)")
    runlock.contain_children()   # the compilers die with this run (Windows), before a takeover of its lock
    try:
        with runlock.RunLock(cache_dir(args.version or "compile-only"), "check.py", wait=max(0.0, args.wait) * 60,
                             worktree=ROOT):
            return run(args)
    except runlock.Busy as e:
        print(e, flush=True)
        return runlock.EXIT_BUSY
    except CodeChanged as e:
        print(f"check.py: {e}; no diff made since is kept: run it again", flush=True)
        return 1


def prune_orphans(version: str) -> int:
    """Delete the cached results whose source exists in no checkout that shares the cache (dread/check_orphans.py);
    prints how many. Returns the number pruned (0 when git cannot tell which sources exist)."""
    alive = check_orphans.liveness(ROOT)
    if alive is None:
        print("orphans: not pruned (git could not list the worktrees or read origin/main)")
        return 0
    n = check_orphans.prune(cache_dir(version), check_orphans.orphans(cache_dir(version), alive))
    print(f"orphans: {n} cached results pruned (their source is in no worktree and not in origin/main)")
    return n


def handoff_path(version: str) -> str:
    """Where this run hands its labels to its pool's workers (DiffSetup.handoff), after deleting any other run's: one
    run at a time holds cache_dir(version) (main's lock), so a handoff file there is one a run killed before its end
    left behind."""
    folder = cache_dir(version)
    for stale in folder.glob(HANDOFF):
        stale.unlink(missing_ok=True)
    return str(folder / HANDOFF.replace("*", str(os.getpid())))


def run(args: argparse.Namespace) -> int:
    """The run itself, under the lock."""
    cache = not args.no_cache
    if args.compile_only:
        return compile_only(args.version or "compile-only", args.jobs, cache)

    rows, files = load_csv()
    # Until diff_all returns, a start of code the key leaves out (the verdicts and the report below, what a module
    # imported and never called defines) stops the run (LeftOutRan), whatever reached it: no diff is made with it.
    with loaded_code.guard(left_out()):
        # What every object's diff reads, loaded and digested now, together, before the compiler runs for minutes: the
        # key then describes what this process diffs with (load_diffing), and a pool's worker that loads anything else
        # is refused (DiffSetup). It goes to diff_all as it is; the verdicts below read its original and names.
        diffing = load_diffing(args.version, rows, args.no_reloc)
        setup = DiffSetup(args.version, diffing.no_reloc, diffing.inputs, names_digest(rows), handoff_path(args.version))
        srcs = sources()
        objects, compiled = compile_all(args.version, srcs, args.jobs, cache)
        failed = any(o is None for o in objects)
        pairs = [(src, obj) for src, obj in zip(srcs, objects) if obj is not None]
        entries, reused = diff_all(pairs, diffing, cache, args.jobs, setup)
    original, by_name = diffing.original, diffing.by_name

    results = {}  # address -> (status, symbol, score)
    defined_in: dict[str, set[Path]] = {}  # address -> source files that define it
    reloc_lines: dict[str, list[str]] = {}  # address -> RELOC lines, from every file defining it
    report_only_addrs: set[str] = set()  # addresses whose mismatches are in REPORT_ONLY directories
    demoted: set[str] = set()  # addresses a mismatch demoted
    split_statics: list[tuple[str, str, str]] = []  # (function, static, addresses): one static named at two (owned_statics)
    report = asmdiff.RelocReport()
    unchecked: Counter = Counter()  # (scope, kind) -> unchecked relocations (tools/dread/reloc_ceiling.py)
    unresolved_of: dict[str, list[str]] = {}  # hand-written function's address -> `use name` of each unresolved one
    notes_of: dict[str, list[str]] = {}  # hand-written function's address -> why each value table stayed unchecked
    # The Phase 3 identification samples overlap other sources by design: not counted as definitions or duplicates.
    samples = sample_dirs()
    every = [(src, e) for src, _ in pairs for e in entries[src]]
    # What the tree-wide rules read of every source, for tools/trymatch.py (object_tag_findings, object_checks);
    # nothing here reads it.
    write_tag_index(args.version, every, not failed)
    # Verified across every matching function at once: guards and inline-function statics (dread/inline_statics.py),
    # the statics of matched functions against what their function encodes (inline_statics.owned), and calls to
    # template instances against the instance's own matched definition (owner, 2026-12-11).
    statics_recorded = inline_statics.read()
    tree = tree_verdicts([] if args.no_reloc else every, statics_recorded, original.region,
                         inline_statics.named_addresses, args.update and not failed, samples)
    statics_ok, statics_problems = tree.statics_ok, tree.statics_problems
    owned_ok, owned_problems = tree.owned_ok, tree.owned_problems
    statics_uses, owned_found, instances = tree.statics_uses, tree.owned_found, tree.instances
    instance_wrong = 0
    destructor_wrong = registrations_verified = 0
    classes_of: dict[str, tuple[Counter, list[str]]] = {}   # scope -> (class -> count, per-site problems)
    where: dict[str, list[tuple[Path, str]]] = {}  # address -> (object, symbol) of every definition
    note_of: dict[str, str] = {}  # address of a NON_MATCHING(minor) function -> its note
    functional: set[str] = set()  # addresses of NON_MATCHING(functional) functions
    noted: dict[str, tuple[str, str]] = {}  # address of a function with a NON_MATCHING note -> (kind, file)
    for src, obj in pairs:
        notes = annotations(src)
        marked = annotations(src, functional=True) if "functional)" in src.read_text(encoding="utf-8") else {}
        texts = minor_notes(src) if "m" in notes.values() else {}
        report_only = src.relative_to(ROOT / "src").parts[0] in REPORT_ONLY
        generated = src.relative_to(ROOT / "src").parts[0] in asm_labels.GENERATED
        for e in entries[src]:
            short = e["name"].split("::")[-1]
            status = "O" if e["matching"] else notes.get(short, "W")
            addr = f"{e['address']:#x}"
            if e["matching"] and not args.no_reloc:
                v = judge_entry(e, tree)
                instance_wrong += v.instance_wrong
                destructor_wrong += v.destructor_wrong
                registrations_verified += v.registrations
                mismatches_e = [asmdiff.RelocMismatch(**m) for m in e["mismatches"]] + v.wrong
                lines_e = e["reloc_lines"] + [reloc_line(addr, m, {}, src) for m in v.wrong]
                report.merge(asmdiff.RelocReport(v.checked, v.unchecked, mismatches_e))
                scope = reloc_ceiling.scope_of(e["address"], generated)
                for kind, n in v.unchecked.items():
                    unchecked[(scope, kind)] += n
                if not generated and v.unresolved:
                    unresolved_of.setdefault(scope, []).extend(f"{use} {name}" for use, name in v.unresolved)
                if not generated and e.get("notes"):
                    notes_of.setdefault(scope, []).extend(f"+{off:#x} {why}" for off, why in e["notes"])
                if v.unchecked:
                    mine = classes_of.setdefault(scope, (Counter(), []))
                    mine[0].update(v.classes)
                    mine[1].extend(v.problems)
                if mismatches_e:
                    if report_only:
                        report_only_addrs.add(addr)
                    else:
                        status = notes.get(short, "W")
                        demoted.add(addr)
                        split_statics.extend((addr, name, named) for name, named in e.get("split", []))
                    reloc_lines.setdefault(addr, []).extend(lines_e)
            results[addr] = (status, e["name"], e["score"])
            if status == "m" and short in texts:
                note_of[addr] = texts[short]
            if status == "M" and short in marked:
                functional.add(addr)
            if short in notes and status == "O":   # this file's own definition matches (not another file's)
                kind = "minor" if notes[short] == "m" else "functional" if short in marked else "major"
                noted[addr] = (kind, src.relative_to(ROOT).as_posix())
            defined_in.setdefault(addr, set()).add(src)
            where.setdefault(addr, []).append((obj, e["symbol"]))
    print(f"cache: {compiled} of {len(srcs)} sources compiled, {len(srcs) - compiled} reused; "
          f"{len(pairs) - reused} of {len(pairs)} objects diffed, {reused} reused")

    lines, regressions = status_report(results, rows, reloc_lines, args.all)
    for line in lines:
        print(line)
    # An O function no source defines any more is lost too, not only one that stopped matching: most often a
    # name the sources give it that data/functions/ does not carry (a rename outside tools/rename.py), so its
    # definition maps to no address. Not counted when a compile failed (its functions are missing then).
    if not failed:
        for addr, row in sorted(rows.items()):
            if row.get("status") == "O" and addr not in results:
                print(f"U  {addr}  {'':>6}  {row['name']}  REGRESSION (was O, no source defines it: a name "
                      "check.py cannot resolve? tools/rename.py)")
                regressions += 1
    counts, library = summary_counts(results, rows)
    print(f"{len(results)} functions in src/: " + ", ".join(f"{k} {v}" for k, v in counts.items())
          + library_clause(library))
    if not args.no_reloc:
        def kinds(c):
            return ", ".join(f"{k} {v}" for k, v in sorted(c.items(), key=lambda kv: -kv[1]))
        print(f"relocations: {sum(report.checked.values())} checked ({kinds(report.checked)}), "
              f"{len(report.mismatches)} mismatched in {len(reloc_lines)} functions"
              f" ({len(report_only_addrs - demoted)} in generated or sample files, reported only), "
              f"{sum(report.unchecked.values())} unchecked ({kinds(report.unchecked)})")
        compared = [e.get("static_values", [0, 0]) for src, _ in pairs for e in entries[src]]
        print(f"static values: {sum(c for c, _ in compared)} initial values of statics and guards compared with the "
              f"original's, {sum(d for _, d in compared)} differed (static_values)")
        calls_all = [c for src, _ in pairs for e in entries[src] if e["matching"] for c in e.get("calls", [])]
        verified_calls = sum(1 for c in calls_all if c[1] in instances)
        print(f"template-instance calls: {verified_calls} of {len(calls_all)} compared with their instance's matched "
              f"definition, {instance_wrong} wrong; the other "
              f"{len(calls_all) - verified_calls} stay unchecked (class template-call)")
        regs_all = [r for src, _ in pairs for e in entries[src] if e["matching"] for r in e.get("registrations", [])]
        traced = sum(1 for r in regs_all if r[2] is not None and r[3] is not None)
        dtors_all = [d for src, _ in pairs for e in entries[src] if e["matching"] for d in e.get("dtors", [])]
        print(f"exit registrations: {len(regs_all)} in matching functions, {traced} traced to a static and a "
              f"destructor, {registrations_verified} verified (their statics' and guards' references checked, kind "
              f"registered); {len(dtors_all)} destructors with no name that resolves, "
              f"{sum(1 for d in dtors_all if d[1] in instances)} compared with their matched definition, "
              f"{destructor_wrong} wrong")
    static_failures = 0 if args.no_reloc else report_statics(
        statics_problems, statics_ok, tree.statics_recordable, statics_uses, statics_recorded,
        [e for src, _ in pairs for e in entries[src]], args, failed)
    if not args.no_reloc:
        report_owned(owned_problems, owned_ok, owned_found, [e for src, _ in pairs for e in entries[src]])
        # A function that names one of its own statics at two addresses merged two of the original's objects
        # into one: a difference in behaviour, which fails the run as the same contradiction does for an inline
        # function's static (review of 2026-12-08, R2-15). Its references are `static` RELOC lines above.
        for addr, name, named in sorted(split_statics):
            print(f"STATIC  {addr}  {name}: its own function names it at {named}; the original has one object "
                  "at each, so the source needs two")
        static_failures += len(split_statics)
    rises = [] if args.no_reloc else unchecked_ratchet(unchecked, unresolved_of, results, args, failed, classes_of,
                                                               notes_of)
    # Parallel workstreams can each define the same function (e.g. a clone and a lifted copy).
    # The Phase 3 identification samples overlap other sources by design and are not counted (`samples`, above).
    duplicates = {}
    for a, fs in defined_in.items():
        fs = {f for f in fs if not any(d in f.parents for d in samples)}
        if len(fs) > 1:
            duplicates[a] = fs
    for addr, fs in sorted(duplicates.items()):
        print(f"DUPLICATE  {addr}  " + "  ".join(str(f.relative_to(ROOT).as_posix()) for f in sorted(fs)))
    if duplicates:
        print(f"{len(duplicates)} functions defined in more than one file; rerun the generators (verify.py --regen)")
    # One tag, one function (review of 2026-12-08, R2-14): an address a tag gives to two functions is ambiguous.
    tags, known_tags = tag_findings([(src, e) for src, _ in pairs for e in entries[src]], samples)
    for address in sorted(tags.keys() | known_tags.keys()):
        if address in known_tags:
            print(f"TAG-KNOWN  {address:#x}  {known_tags[address]}")
            continue
        print(f"TAG  {address:#x}  " + "  ".join(f"{name} ({src})" for name, src in tags[address]))
    if tags:
        print(f"{len(tags)} addresses reached through a tag (<Tag>_fn_<addr>) by more than one function: give each "
              "function its own fn_<addr> name, or the tag to one of them only")

    refs = wrong_references(original, by_name, where, {a for a, v in results.items() if v[0] != "O"}, demoted,
                            note_of)
    for addr, name, text in refs:   # a warning since 2026-12-15 (the module's docstring)
        print(f"REFS  {addr}  {name}: {text}")
    if refs:
        print(f"{len(refs)} wrong addresses in non-matching functions (a warning: `python tools/ref_check.py "
              f"--version {args.version} <file>` shows each function's whole comparison)")

    warned: list[tuple[str, str]] = []
    to_demote: dict[int, dict] = {}
    stale = stale_verdicts(equiv_test.read_table(), {a: v[0] for a, v in results.items()}, where,
                           functional=functional, warned=warned, demote=to_demote)
    for addr, why in warned:   # a warning: nothing done rests on such a row (the module's docstring)
        print(f"EQUIV-STALE  {addr}  {why}")
    if warned:
        print(f"{len(warned)} rows of data/equivalence.csv or NON_MATCHING(functional) marks do not describe the tree "
              "(a warning: none counts as done; judge the function again, mark it, or take the row out)")
    if to_demote and not failed:   # (a failed compile leaves objects out: nothing is demoted on it)
        done = equiv_test.demote(to_demote) if args.update else []
        for a in sorted(to_demote):
            print(f"EQUIV-DEMOTE  {a:#x}  its code changed since it was judged `{to_demote[a]['verdict']}`: "
                  + ("written `stale`" if a in done else "left as it is (judged again meanwhile)" if args.update
                     else "--update writes it `stale`"))
        print(f"{len(to_demote)} rows of data/equivalence.csv judged other code "
              + (f"({len(done)} written `stale`, which no figure counts; commit data/equivalence.csv)" if args.update
                 else "(a warning: --update writes them `stale`, which no figure counts)")
              + f"; `python tools/equiv_test.py --version {args.version} --write <file>` judges one again")
    for addr, why in stale:
        print(f"EQUIV  {addr}  {why}")
    if stale:
        print(f"{len(stale)} rows of data/equivalence.csv still say `pass` or carry an older digest format: restamp "
              "or judge those functions again "
              "(tools/equiv_test.py --write <file>) or take the rows out (--prune --write does, for the functions "
              "that match now)")
    if not failed:   # a failed compile leaves functions out of `results`: they would all look undefined
        left = leftover_rows(equiv_test.read_table(), {a: v[0] for a, v in results.items()})
        for addr, why in left:   # a warning: a `fail` or `inconclusive` row of such a function claims nothing
            print(f"EQUIV-PRUNE  {addr}  {why}")
        if left:
            print(f"{len(left)} rows of data/equivalence.csv belong to functions that are not non-matching "
                  "functions of src/ any more (a warning: they claim nothing; `python tools/equiv_test.py "
                  f"--version {args.version} --prune --write` takes them out)")
        unjudged = unjudged_minors(equiv_test.read_table(), {a: v[0] for a, v in results.items()})
        for addr in unjudged[:UNJUDGED_SHOWN]:   # a warning: a minor mark no verdict backs (the module's docstring)
            print(f"EQUIV-UNJUDGED  {addr}  marked NON_MATCHING(minor) with no current row in data/equivalence.csv")
        if unjudged:
            more = f", the first {UNJUDGED_SHOWN} listed above" if len(unjudged) > UNJUDGED_SHOWN else ""
            print(f"{len(unjudged)} functions marked NON_MATCHING(minor) have no row in data/equivalence.csv, or a "
                  f"`stale` one{more} "
                  "(a warning: tier 3 until judged; `python tools/equiv_test.py "
                  f"--version {args.version} --minor --unjudged --write` judges them)")
    stale_marks = stale_notes({a: v[0] for a, v in results.items()}, noted)
    for addr, kind, path in stale_marks:   # a warning: a note the match made stale (the module's docstring)
        print(f"NOTE-STALE  {addr}  matches, but {path} still marks it NON_MATCHING({kind})")
    if stale_marks:
        print(f"{len(stale_marks)} functions that match still carry a NON_MATCHING note (a warning: take the note "
              "out; a comment-only change)")

    if args.update:
        for name, frows in files.items():
            changed = False
            for r in frows:
                # Library functions keep L (excluded from progress) even when they match.
                if r["address"] in results and r["status"] != "L" and r["status"] != results[r["address"]][0]:
                    r["status"] = results[r["address"]][0]
                    changed = True
                elif r["address"] not in results and r["status"] in ("O", "m", "M", "W") and not failed:
                    r["status"] = "U"  # nothing in src/ defines it any more
                    changed = True
            if changed:
                functions.write(name, frows)
        print("statuses written to data/functions/")
    if not failed:   # a full run: every source compiled, so the cache's other results are known orphans or not
        prune_orphans(args.version)
    return 1 if failed or regressions or duplicates or tags or stale or rises or static_failures else 0


if __name__ == "__main__":
    sys.exit(main())
