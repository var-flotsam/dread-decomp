#!/usr/bin/env python3
"""Build one source file with the project toolchain and diff it against the original.

The quick loop for hand-matching: compile a single .cpp (in src/ or a scratch file anywhere)
exactly as tools/check.py does (tools/buildcfg.py), then diff every function it defines that
maps to an original address. Symbols map the same way as in check.py: `fn_<addr>` in the
name, or a unique demangled name from data/functions/. Nothing in data/ is updated; run
check.py for that.

The object goes to build/trymatch/<version>/<name>.o (or under --obj-dir, so that parallel runs on
different sources keep their objects apart), never next to the source.

Relocation targets are checked as in check.py, by its own code for one object (check.diff_entries): a
function that matches byte-for-byte also has to name the original's callees, globals and GOT slots, and
the initial value of each function-local static or guard it names has to be the original's (kind
`static-value`), or it gets a `RELOC` line under its MATCH line and counts as not matching
(`--no-reloc` skips this).

One tag, one function, as in check.py (check.tag_conflicts, issue #1172): when an address that a tag
(`<Tag>_fn_<addr>`) gives to a function of this object, defined or called, is another function's in the
rest of the tree, or this object defines an address another source reaches through a tag, the function
gets a `TAG  <addr>  <names>` line and counts as not matching, since check.py would fail the run. The
rest of the tree is what the last check.py run recorded (build/check/<version>/tag_index.json), with
this source's own rows replaced by this build's: no pass over the tree. Without that file only this
object is compared, and a `TAGS` line says so; the same line says so when the file records that its run
did not compile every source (`complete` false). The file is shared by every worktree, so each `TAG` line
ends with where the index came from and how old it is. A share check.py records as known prints
`TAG-KNOWN` and does not count.

check.py's tree-wide checks of matching functions, by its own code for one object (check.object_checks,
issue #1255), with the same index standing for the rest of the tree: a call to a template instance or a
destructor registered at exit whose matched definition is at another address than the original's target
(a `RELOC` line of kind `instance` or `destructor`); a guard or function-local static that the functions
naming it disagree on (`STATIC  <name>  <reason>: <why>`, inline_statics.verify and verify_owned); and a
function's unchecked references above its row of data/reloc_ceiling.csv (`UNCHECKED ...`, the line check.py
prints), counted after the verified statics, instance calls, destructors and registered statics are taken
out. Each counts as not matching. A static's address data/inline_statics.csv does not record yet is judged
as `check.py --update` judges it and printed as `STATIC-NEW` (not a failure: the pull request commits the
row). An index written before these rows existed prints a `CHECKS` line: only this object was compared.
These checks run only when a function of the object matches byte for byte, since they judge matches alone and
read the whole tree's index (2026-12-15 audit, B40: about 70% of a call's time, on every attempt that did not
match). check.py's run stays the judge of a source before it is committed.

A function that differs gets a `KIND` line saying what to fix first (asmdiff.classify): calls, control
flow, operations, or registers only. Work on them in that order; only a registers-only difference is
worth a permuter or compiler-state experiments. A `SHAPE` line under it says how close the two are apart
from registers (asmdiff.structure): the share of opcodes in the same order, the frame sizes and the number of
stack slots each body uses. A low score with a high opcode share is a few extra or missing instructions,
not a different function; a slot count that differs is a spill or a local held in memory on one side.

Every compile has a time limit and a memory limit (tools/dread/limited.py; --compile-timeout, --compile-memory),
past which its process tree is stopped: a `LIMIT` line says which, and the run ends as a build failure. The time
limit is limited.COMPILE_TIMEOUT for a person's text and limited.MODEL_COMPILE_TIMEOUT with --model-output, which
tools/batch/lean/try.py passes for a worker's text.

--alias-probe builds a function that does not match a second time with strict aliasing and prints an `ALIAS` line
when it gets closer (alias_probe()), under the same limits. Off by default since 2026-12-15 (the audit's B32: a
second compile on every miss, and no draft has reached a match with the flag); --no-alias-probe is accepted and
changes nothing.

Usage:
  python tools/trymatch.py --version 2.1.0 src/flag_id/fn_7100227448.cpp
  python tools/trymatch.py --version 2.1.0 scratch.cpp -v              # side-by-side diff
  python tools/trymatch.py --version 2.1.0 scratch.cpp -- -fno-inline  # extra compiler flags
Exit status: 0 when every mapped function matches, 1 otherwise (2 on a build failure, a limit hit included).
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import asmdiff  # noqa: E402
import buildcfg  # noqa: E402
import check  # noqa: E402
from dread import limited  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("source", type=Path)
    ap.add_argument("-v", "--verbose", action="store_true", help="print side-by-side disassembly of mismatches")
    ap.add_argument("--no-reloc", action="store_true", help="skip the relocation target check")
    ap.add_argument("--obj-dir", type=Path, help="where the object goes (default build/trymatch/<version>/)")
    ap.add_argument("--alias-probe", action="store_true",
                    help="build the functions that do not match again with strict aliasing and say which get closer")
    ap.add_argument("--no-alias-probe", action="store_true", help="the default (kept for older command lines)")
    ap.add_argument("--model-output", action="store_true",
                    help="the text is a model's, not yet read: the shorter time limit "
                         f"(default {limited.MODEL_COMPILE_TIMEOUT:g} s; tools/dread/limited.py)")
    ap.add_argument("--compile-timeout", type=float, metavar="SECONDS",
                    help="seconds one compile may take before its process tree is killed (default "
                         f"{limited.COMPILE_TIMEOUT:g}, {limited.MODEL_COMPILE_TIMEOUT:g} with --model-output)")
    ap.add_argument("--compile-memory", type=int, default=limited.COMPILE_MEMORY, metavar="MIB",
                    help="MiB each process of one compile may take "
                         f"(default {limited.COMPILE_MEMORY}; 0: no limit; tools/dread/limited.py)")
    ap.add_argument("flags", nargs="*", help="extra compiler flags (after --)")
    args = ap.parse_args()
    limits = compile_limits(args)

    src = args.source.resolve()
    obj = (args.obj_dir or ROOT / "build" / "trymatch" / args.version) / (src.stem + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    r, why = limited.run_or_reason(buildcfg.cxx_command(src, obj, args.flags), *limits, text=True)
    if why:
        print(f"LIMIT  {why}")
        return 2
    if r.returncode != 0:
        print(r.stderr, end="")
        return 2
    if r.stderr:
        print(r.stderr, end="")

    rows, _ = check.load_csv()
    by_name = check.csv_by_name(rows)
    statics: dict[str, asmdiff.ObjStatic] = {}
    funcs = asmdiff.read_object(obj, statics)
    codes = {f.symbol: f.code for f in funcs}
    original = asmdiff.Original(args.version)

    source = src.resolve().relative_to(check.ROOT).as_posix() if src.resolve().is_relative_to(check.ROOT) else None
    diffed = check.diff_with_targets(funcs, original, by_name, source=source)
    results, names, full_names, _targets = diffed
    # check.py's own per-object checks (relocation targets, statics' addresses and initial values, tags), so that a
    # match check.py would refuse is not graded a match here (issue #1172).
    entries = check.diff_entries(src, funcs, full_names, original, by_name, args.no_reloc, statics, diffed)
    index = check.read_tag_index(args.version)
    tags, known_tags = check.object_tag_findings(src, entries, index, check.sample_dirs())
    origin = check.tag_index_origin(index) if index is not None else None
    # check.py's tree-wide checks of matching functions, run on this object with the index's rows of the rest
    # (issue #1255): instance calls, destructors, the statics' agreement and the UNCHECKED ceiling. Only when a
    # function matches byte for byte: they judge matches alone, and read the whole tree's index.
    tree = None if args.no_reloc or not any(r.bytes_match for r in results) else \
        check.object_checks(src, entries, index, check.sample_dirs(), original.region)
    mismatched = tagged = refused = 0
    for i, (res, e) in enumerate(zip(results, entries)):
        status = "MATCH" if res.matching else f"{res.score:5.1%}"
        print(f"{status:>6}  {res.address:#x}  {names.get(res.symbol, res.symbol)}  "
              f"orig {res.orig_size} B, ours {res.our_size} B, {len(res.diff_insns)} differing insns")
        if not res.bytes_match:
            print(f"  KIND   {asmdiff.classify(original.function(res.address), codes[res.symbol])}")
            print(f"  SHAPE  {asmdiff.structure(original.function(res.address), codes[res.symbol])}")
        if args.verbose and not res.matching:
            asmdiff.print_side_by_side(res, original, codes[res.symbol])
        wrong = [asmdiff.RelocMismatch(**m) for m in e["mismatches"]] + (tree.wrong.get(i, []) if tree else [])
        if res.matching and wrong:
            mismatched += 1
            for m in wrong:
                sym = check.strip_params(full_names.get(m.symbol, m.symbol))
                print(f"  RELOC  {asmdiff.format_mismatch(m, sym)}")
        mine = sorted({e["address"]} | {address for _name, address in e["tag_refs"]})
        for address in (a for a in mine if a in known_tags):
            print(f"  TAG-KNOWN  {address:#x}  {known_tags[address]}")
        shared = [a for a in mine if a in tags]
        for address in shared:
            print(f"  TAG    {address:#x}  " + "  ".join(f"{name} ({where})" for name, where in tags[address])
                  + (f"  [{origin}]" if origin else ""))
        if shared and res.matching and not wrong:
            tagged += 1
        if tree is not None:
            failing = [f"STATIC  {line}" for line in tree.statics.get(i, [])] + tree.unchecked.get(i, [])
            for line in failing:
                print(f"  {line}" + (f"  [{origin}]" if origin and line.startswith("STATIC") else ""))
            for line in tree.new.get(i, []):
                print(f"  STATIC-NEW  {line}: data/inline_statics.csv records it at check.py --update")
            if failing and res.matching and not wrong and not shared:
                refused += 1
    if tree is not None and not tree.compared:
        print("CHECKS  instance calls, destructors, statics and the UNCHECKED ceiling compared within this object only: "
              f"no tree rows in {check.TAG_INDEX} (run check.py --version {args.version})")
    if index is None:
        print(f"TAGS  compared within this object only: no {check.TAG_INDEX} from a check.py run of {args.version}")
    elif not index.get("complete"):
        print(f"TAGS  the tag index is incomplete ({origin}): a source failed to compile in that run, so a conflict "
              "with a function it left out is not seen here; check.py is the judge")
    if args.alias_probe and not args.no_alias_probe:
        alias_probe(src, obj, args.flags, results, original, by_name, source, names, limits)
    unmapped = len(funcs) - len(results)
    matched = sum(r.matching for r in results) - mismatched - tagged - refused
    print(f"{matched}/{len(results)} functions match" + (f" ({unmapped} not mapped to an address)" if unmapped else "")
          + (f"; {mismatched} with a wrong relocation target" if mismatched else "")
          + (f"; {tagged} sharing a tag's address with another function (TAG)" if tagged else "")
          + (f"; {refused} failing the tree's statics or the ceiling (STATIC, UNCHECKED)" if refused else ""))
    return 0 if results and matched == len(results) else 1


def compile_limits(args) -> tuple[float, int]:
    """(time limit, memory limit) of every compile of this run: --compile-timeout, else the model's or a person's
    default (--model-output); --compile-memory."""
    timeout = args.compile_timeout
    if timeout is None:
        timeout = limited.MODEL_COMPILE_TIMEOUT if args.model_output else limited.COMPILE_TIMEOUT
    return timeout, args.compile_memory


def alias_probe(src: Path, obj: Path, flags: list[str], results, original, by_name, source, names,
                limits: tuple[float, int] = (limited.COMPILE_TIMEOUT, limited.COMPILE_MEMORY)) -> None:
    """Build again with -fstrict-aliasing and say which non-matching functions get closer.

    The game was built without type-based alias analysis (buildcfg.CODEGEN). A large gain here means the
    original keeps a value in a register across a store our text makes it reload: look for the local the
    original read the value into, the helper that read it once, or a value stored twice in one statement. Only
    a unit listed in data/unit_flags.csv opens its sources with `// build-flags: strict-aliasing`.
    """
    misses = {r.symbol: r for r in results if not r.matching}
    cmd = buildcfg.cxx_command(src, obj, flags)
    if not misses or "-fstrict-aliasing" in cmd:
        return
    probe = obj.with_name(obj.stem + ".alias.o")
    r, why = limited.run_or_reason(buildcfg.cxx_command(src, probe, [*flags, "-fstrict-aliasing"]), *limits,
                                   text=True)
    if why:
        print(f"  ALIAS  not tried: {why}")
        return
    if r.returncode != 0:
        return
    again, _, _, _ = check.diff_with_targets(asmdiff.read_object(probe), original, by_name, source=source)
    for res in again:
        before = misses.get(res.symbol)
        if before is None:
            continue
        if res.bytes_match:
            print(f"  ALIAS  {names.get(res.symbol, res.symbol)} matches with strict aliasing")
        elif res.score >= before.score + 0.05:
            print(f"  ALIAS  {names.get(res.symbol, res.symbol)}: {before.score:.1%} -> {res.score:.1%} "
                  "with strict aliasing")


if __name__ == "__main__":
    sys.exit(main())
