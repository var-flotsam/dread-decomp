#!/usr/bin/env python3
"""Build one source file with the project toolchain and diff it against the original.

The quick loop for hand-matching: compile a single .cpp (in src/ or a scratch file anywhere)
exactly as tools/check.py does (tools/buildcfg.py), then diff every function it defines that
maps to an original address. Symbols map the same way as in check.py: `fn_<addr>` in the
name, or a unique demangled name from data/functions/. Nothing in data/ is updated; run
check.py for that.

The object goes to build/trymatch/<version>/<name>.o (or under --obj-dir, so that parallel runs on
different sources keep their objects apart), never next to the source.

Relocation targets are checked as in check.py: a function that matches byte-for-byte also
has to name the original's callees, globals and GOT slots, or it gets a `RELOC` line under
its MATCH line and counts as not matching (`--no-reloc` skips this).

A function that differs gets a `KIND` line saying what to fix first (asmdiff.classify): calls, control
flow, operations, or registers only. Work on them in that order; only a registers-only difference is
worth a permuter or compiler-state experiments. A `SHAPE` line under it says how close the two are apart
from registers (asmdiff.structure): the share of opcodes in the same order, the frame sizes and the number of
stack slots each body uses. A low score with a high opcode share is a few extra or missing instructions,
not a different function; a slot count that differs is a spill or a local held in memory on one side.

Every compile has a time limit and a memory limit (tools/dread/limited.py; --compile-timeout, --compile-memory),
past which its process tree is stopped: a `LIMIT` line says which, and the run ends as a build failure. The time
limit is limited.COMPILE_TIMEOUT for a person's text and limited.MODEL_COMPILE_TIMEOUT with --model-output, which
tools/batch/lean/try.py passes for a worker's text. The strict-aliasing probe compiles under the same limits.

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
    ap.add_argument("--no-alias-probe", action="store_true",
                    help="skip the second build with strict aliasing for functions that do not match")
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
    funcs = asmdiff.read_object(obj)
    codes = {f.symbol: f.code for f in funcs}
    original = asmdiff.Original(args.version)

    source = src.resolve().relative_to(check.ROOT).as_posix() if src.resolve().is_relative_to(check.ROOT) else None
    results, names, full_names, targets = check.diff_with_targets(funcs, original, by_name, source=source)
    defined = {f.symbol for f in funcs}
    mismatched = 0
    for res in results:
        status = "MATCH" if res.matching else f"{res.score:5.1%}"
        print(f"{status:>6}  {res.address:#x}  {names.get(res.symbol, res.symbol)}  "
              f"orig {res.orig_size} B, ours {res.our_size} B, {len(res.diff_insns)} differing insns")
        if not res.bytes_match:
            print(f"  KIND   {asmdiff.classify(original.function(res.address), codes[res.symbol])}")
            print(f"  SHAPE  {asmdiff.structure(original.function(res.address), codes[res.symbol])}")
        if args.verbose and not res.matching:
            asmdiff.print_side_by_side(res, original, codes[res.symbol])
        if res.matching and not args.no_reloc:
            rep = asmdiff.check_relocs(res, original, targets)
            rep.mismatches += check.special_mismatches(res, original, targets, full_names, source, defined)
            if rep.mismatches:
                mismatched += 1
                for m in rep.mismatches:
                    sym = check.strip_params(full_names.get(m.symbol, m.symbol))
                    print(f"  RELOC  {asmdiff.format_mismatch(m, sym)}")
    if not args.no_alias_probe:
        alias_probe(src, obj, args.flags, results, original, by_name, source, names, limits)
    unmapped = len(funcs) - len(results)
    matched = sum(r.matching for r in results) - mismatched
    print(f"{matched}/{len(results)} functions match" + (f" ({unmapped} not mapped to an address)" if unmapped else "")
          + (f"; {mismatched} with a wrong relocation target" if mismatched else ""))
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
