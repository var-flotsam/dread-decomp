#!/usr/bin/env python3
"""One linker name, one body, one signature: fail when src/ defines a name the linker sees in two different ways.

The second review's R2-12 (issue #1169). Two units defined a global inline `operator*(const CVector3D&, f32)`
with different return types (#1159): one linker name, two bodies. At -O2 both inlined away and nothing showed,
but a linker keeps one weak definition for every caller, and the other unit's callers would have read their
result from the wrong place. The port sweep's definitions report (tools/port_sweep.py) lists strong symbols
defined twice and fn_<addr> functions defined twice, but it reads -O2 objects and is a report, not a check.

This compiles every source under src/ for x86-64 Linux with the port sweep's compiler, headers and flags, but
at -O0, where nothing is inlined, so every inline function, template instance and inline variable a unit uses
is emitted as a weak definition. It reads the objects back (ELF, standard library only) and fails on:

  STRONG      a strong symbol defined in more than one object (a link error);
  BODIES      one linker name (an inline function, a template instance, an inline variable, a vtable) defined
              with two different bodies: the linker keeps one for every caller. Bodies are compared as their
              bytes with each relocation replaced by what it refers to: a named symbol by its name, a constant
              or string in the unit's own data by its bytes, a unit-local function by its name and bytes;
  SIGNATURES  one function defined under more than one linker name: two signatures of one function, which no
              linker notices (each caller gets its own copy). A function is known by its placeholder (fn_<addr>,
              Unk_fn_<addr>), or by the member function name the function list (data/functions/) gives its address,
              so a placeholder beside the renamed function counts too.

The objects that port/sample_duplicates.txt lists are left out, as port/CMakeLists.txt and tools/port_link.py
leave them out of the port: the frozen Phase 3 identification samples that define a function another source
also defines. A listed file that no longer duplicates any definition fails the check (STALE), so the list stays
what it says.

The findings already on main when the check was added are listed in data/one_definition_known.csv (kind, name,
count, reason), to be fixed in src/ and then deleted. A listed finding passes when it defines its name exactly
`count` ways (bodies, signatures or objects); more fails, and fewer fails until the row is lowered, so the list
only shrinks. Any other finding fails, and so does a row whose name is defined once now (STALE). Files that do
not compile are skipped here (the port sweep reports and fails them).

Objects go to build/port/one_definition/ (with --objects, elsewhere), the report to stdout and, with --json,
to a file. --no-compile checks objects already built. The target is x86_64-linux-gnu whatever the host, so the
objects are ELF on every system; standard library only (it imports tools/port_sweep.py for the flags).

Usage:
  python tools/one_definition.py                         # compile src/ at -O0 and check
  python tools/one_definition.py --jobs 16 --json build/port/one_definition.json
  python tools/one_definition.py --no-compile            # check the objects of an earlier run
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import os
import struct
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import port_sweep  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
TARGET = "x86_64-linux-gnu"
OBJECTS = ROOT / "build" / "port" / "one_definition"
SAMPLE_DUPLICATES = ROOT / "port" / "sample_duplicates.txt"
FUNCTIONS = ROOT / "data" / "functions"
KNOWN = ROOT / "data" / "one_definition_known.csv"

# ELF constants (System V gABI and the x86-64 psABI).
SHT_SYMTAB, SHT_RELA, SHT_NOBITS = 2, 4, 8
SHF_MERGE, SHF_STRINGS = 0x10, 0x20
STB_LOCAL, STB_GLOBAL, STB_WEAK, STB_GNU_UNIQUE = 0, 1, 2, 10
STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_SECTION, STT_TLS = 0, 1, 2, 3, 6
SHN_UNDEF, SHN_LORESERVE = 0, 0xff00
# PC-relative relocations: the addend is the target's offset less the distance from the field to the end of
# the instruction (4 for a 32-bit field at the end), so the target starts 4 bytes past the addend.
PC_RELATIVE = {2, 4, 9, 24, 26, 41, 42}  # PC32, PLT32, GOTPCREL, PC64, GOTPC32, GOTPCRELX, REX_GOTPCRELX
LOCAL_BODY_LIMIT = 1 << 16


@dataclass
class Section:
    name: str
    type: int
    flags: int
    offset: int
    size: int
    link: int
    info: int
    entsize: int = 0


@dataclass
class Symbol:
    name: str
    bind: int
    type: int
    shndx: int
    value: int
    size: int

    @property
    def defined(self) -> bool:
        return SHN_UNDEF < self.shndx < SHN_LORESERVE


@dataclass
class Elf:
    """A relocatable ELF64 little-endian object, as much of it as comparing definitions needs."""
    data: bytes
    sections: list[Section] = field(default_factory=list)
    symbols: list[Symbol] = field(default_factory=list)
    relocs: dict[int, list[tuple[int, int, int, int]]] = field(default_factory=dict)  # section -> (off, type, sym, addend)

    @classmethod
    def parse(cls, data: bytes) -> "Elf":
        if data[:4] != b"\x7fELF" or data[4] != 2 or data[5] != 1:
            raise ValueError("not a little-endian ELF64 object")
        shoff, = struct.unpack_from("<Q", data, 0x28)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x3a)
        raw = []
        for i in range(shnum):
            name, typ, flags, _addr, off, size, link, info, _align, _entsize = struct.unpack_from(
                "<IIQQQQIIQQ", data, shoff + i * shentsize)
            raw.append((name, typ, flags, off, size, link, info, _entsize))
        strtab = raw[shstrndx]
        elf = cls(data)
        for name, typ, flags, off, size, link, info, entsize in raw:
            elf.sections.append(Section(cstring(data, strtab[3] + name), typ, flags, off, size, link, info, entsize))
        for sec in elf.sections:
            if sec.type == SHT_SYMTAB:
                names = elf.sections[sec.link]
                for j in range(sec.size // 24):
                    st_name, st_info, _other, shndx, value, size = struct.unpack_from("<IBBHQQ", data, sec.offset + j * 24)
                    elf.symbols.append(Symbol(cstring(data, names.offset + st_name) if st_name else "",
                                              st_info >> 4, st_info & 0xf, shndx, value, size))
        for sec in elf.sections:
            if sec.type == SHT_RELA:
                entries = []
                for j in range(sec.size // 24):
                    off, info, addend = struct.unpack_from("<QQq", data, sec.offset + j * 24)
                    entries.append((off, info & 0xffffffff, info >> 32, addend))
                entries.sort()
                elf.relocs.setdefault(sec.info, []).extend(entries)
        return elf

    def bytes_at(self, shndx: int, start: int, length: int) -> bytes:
        """`length` bytes of a section from `start`, clipped to the section; zeros for a section with no bytes."""
        sec = self.sections[shndx]
        start = max(0, start)
        length = max(0, min(length, sec.size - start))
        if sec.type == SHT_NOBITS:
            return bytes(length)
        return self.data[sec.offset + start:sec.offset + start + length]


def cstring(data: bytes, at: int) -> str:
    end = data.find(b"\0", at)
    return data[at:end if end >= 0 else len(data)].decode("utf-8", "replace")


def target_key(elf: Elf, symidx: int, rtype: int, addend: int) -> tuple:
    """What a relocation refers to, in a form that does not depend on where the unit put things: a named
    symbol other units can see by its name; anything private to the unit by its contents."""
    sym = elf.symbols[symidx]
    # A section's own symbol, or an assembler-local label (.L.str.1, .LCPI4_0: numbered per unit).
    if sym.type == STT_SECTION or not sym.name or (sym.bind == STB_LOCAL and sym.name.startswith(".L")):
        if not sym.defined:
            return ("section?", addend)
        sec = elf.sections[sym.shndx]
        at = sym.value + addend + (4 if rtype in PC_RELATIVE else 0)
        if sec.flags & SHF_STRINGS:
            tail = elf.bytes_at(sym.shndx, at, sec.size)
            return ("string", sec.name, tail.split(b"\0", 1)[0])
        if sec.flags & SHF_MERGE and sec.entsize:
            return ("constant", sec.name, elf.bytes_at(sym.shndx, at, sec.entsize))
        # Other data of the unit's own (a jump table, a file-static object without a symbol): where it lies in the
        # section depends on what else the unit has, so only the section is compared.
        return ("data", sec.name)
    if sym.bind == STB_LOCAL:
        if not sym.defined:
            return ("local?", sym.name, addend)
        body = elf.bytes_at(sym.shndx, sym.value, min(sym.size, LOCAL_BODY_LIMIT))
        return ("local", sym.name, sym.size, hashlib.sha1(body).hexdigest(), addend)
    return ("symbol", sym.name, addend)


def body(elf: Elf, sym: Symbol) -> str:
    """A digest of a definition: its kind, size, bytes and normalised relocations."""
    start, end = sym.value, sym.value + sym.size
    code = elf.bytes_at(sym.shndx, start, sym.size)
    refs = [(off - start, rtype, target_key(elf, symidx, rtype, addend))
            for off, rtype, symidx, addend in elf.relocs.get(sym.shndx, ()) if start <= off < end]
    h = hashlib.sha1()
    h.update(repr((sym.type, sym.size, elf.sections[sym.shndx].type == SHT_NOBITS)).encode())
    h.update(code)
    h.update(repr(refs).encode())
    return h.hexdigest()[:16]


def definitions(elf: Elf) -> tuple[dict[str, str], dict[str, str], set[str]]:
    """(strong name -> body, weak name -> body, every function name defined, local ones included)."""
    strong: dict[str, str] = {}
    weak: dict[str, str] = {}
    functions: set[str] = set()
    for sym in elf.symbols:
        if not sym.name or not sym.defined or sym.type not in (STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_TLS):
            continue
        if sym.type == STT_FUNC:
            functions.add(sym.name)
        if sym.bind == STB_GLOBAL:
            strong[sym.name] = body(elf, sym)
        elif sym.bind in (STB_WEAK, STB_GNU_UNIQUE):
            weak[sym.name] = body(elf, sym)
    return strong, weak, functions


@dataclass
class Unit:
    source: str
    strong: dict[str, str]
    weak: dict[str, str]
    functions: set[str]


def read_unit(source: str, obj: Path) -> Unit:
    strong, weak, functions = definitions(Elf.parse(obj.read_bytes()))
    return Unit(source, strong, weak, functions)


def function_addresses(directory: Path = FUNCTIONS) -> dict[str, str]:
    """Each member function name the function list (data/functions/) gives to exactly one address, without its
    template arguments, to that address: how a definition under a real name is matched with one under the same
    address's fn_<addr> placeholder. A name the list gives to more than one address (overloads, a destructor's
    variants) is left out, and so are free functions and operators, whose overloads a source may add (a placement
    operator new is not the game's operator new)."""
    seen: dict[str, set[str]] = defaultdict(set)
    for path in sorted(directory.glob("main_*.csv")):
        with path.open(encoding="utf-8", newline="") as f:
            for row in csv.DictReader(f):
                name = port_sweep.own_name(row.get("name") or "")
                last = name.rsplit("::", 1)[-1]
                if "::" in name and "operator" not in last and not port_sweep.FN_ADDR.search(name):
                    seen[name].add(row["address"].lower().removeprefix("0x"))
    return {name: next(iter(addrs)) for name, addrs in seen.items() if len(addrs) == 1}


def find(units: list[Unit], demangled: dict[str, str], addresses: dict[str, str] | None = None) -> list[dict]:
    """The findings over a set of units: STRONG, BODIES and SIGNATURES, each with the sources involved.
    `addresses` (function_addresses) places functions with real names; without it only fn_<addr> names are."""
    findings: list[dict] = []
    strong_in: dict[str, list[str]] = defaultdict(list)
    bodies: dict[str, dict[str, list[str]]] = defaultdict(lambda: defaultdict(list))
    for u in units:
        for name in u.strong:
            strong_in[name].append(u.source)
        for name, digest in {**u.weak, **u.strong}.items():
            bodies[name][digest].append(u.source)
    for name, srcs in sorted(strong_in.items()):
        if len(srcs) > 1:
            findings.append({"kind": "STRONG", "name": name, "sources": sorted(srcs)})
    for name, per in sorted(bodies.items()):
        if len(per) > 1 and len(strong_in.get(name, ())) <= 1:
            groups = sorted(sorted(s) for s in per.values())
            findings.append({"kind": "BODIES", "name": name, "sources": sorted(s for g in groups for s in g),
                             "groups": groups})
    # Keyed by the demangled name: a constructor's or destructor's variants (C1/C2, D0/D1/D2) are one signature.
    by_address: dict[str, dict[str, set[str]]] = defaultdict(lambda: defaultdict(set))
    for u in units:
        for name in u.functions:
            plain = demangled.get(name, name)
            if local_entity(plain):
                continue
            own = port_sweep.own_name(plain)
            m = port_sweep.FN_ADDR.search(own.rsplit("::", 1)[-1].lstrip("~"))
            addr = m.group(1) if m else (addresses or {}).get(own)
            if addr:
                by_address[addr][plain].add(u.source)
    for addr, per in sorted(by_address.items()):
        # Two signatures under the placeholder, or the placeholder beside the real name the list gives the
        # address. Two real names alone are left alone: the list's names carry no parameters, so they are as likely
        # two overloads, one of them the source's own.
        placeholders = [n for n in per if port_sweep.FN_ADDR.search(port_sweep.own_name(n))]
        if len(per) > 1 and placeholders:
            findings.append({"kind": "SIGNATURES", "name": f"fn_{addr}",
                             "sources": sorted({s for srcs in per.values() for s in srcs}),
                             "symbols": {n: sorted(s) for n, s in sorted(per.items())}})
    return findings


def local_entity(demangled: str) -> bool:
    """Whether a demangled name is an entity inside a function (a lambda, a local class's member, a static):
    `fn_71011fe3d8(void*, char*)::$_0::operator()() const` is not fn_71011fe3d8 itself."""
    depth = 0
    for i, ch in enumerate(demangled):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == "(" and depth == 0:
            if demangled.startswith("(anonymous namespace)", i):
                continue
            parens = 0
            for j in range(i, len(demangled)):
                if demangled[j] == "(":
                    parens += 1
                elif demangled[j] == ")":
                    parens -= 1
                    if parens == 0:
                        return "::" in demangled[j + 1:]
            return False
    return False


def sample_duplicates(path: Path = SAMPLE_DUPLICATES) -> list[str]:
    """The sources port/sample_duplicates.txt leaves out of the port (blank lines and comments skipped)."""
    if not path.is_file():
        return []
    out = []
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line and not line.startswith("#"):
            out.append(line)
    return out


def stale_samples(units: list[Unit], listed: list[str], demangled: dict[str, str],
                  addresses: dict[str, str] | None = None) -> list[str]:
    """The listed files that duplicate nothing: each is checked with every unlisted unit, and is stale when
    adding it to them makes no finding of its own."""
    by_source = {u.source: u for u in units}
    rest = [u for u in units if u.source not in set(listed)]
    stale = []
    for src in listed:
        u = by_source.get(src)
        if u is None:
            continue  # not compiled here (missing, or it failed to compile): nothing to say about it
        if not any(src in f["sources"] for f in find(rest + [u], demangled, addresses)):
            stale.append(src)
    return stale


def count(finding: dict) -> int:
    """How many ways a finding defines its name: bodies (BODIES), signatures (SIGNATURES), objects (STRONG)."""
    if finding["kind"] == "BODIES":
        return len(finding["groups"])
    if finding["kind"] == "SIGNATURES":
        return len(finding["symbols"])
    return len(finding["sources"])


def known(path: Path | None = None) -> dict[tuple[str, str], dict]:
    """data/one_definition_known.csv: (kind, name) -> {count, reason}."""
    path = path or KNOWN
    if not path.is_file():
        return {}
    with path.open(encoding="utf-8", newline="") as f:
        return {(r["kind"], r["name"]): {"count": int(r["count"]), "reason": r["reason"]} for r in csv.DictReader(f)}


def judge(findings: list[dict], rows: dict[tuple[str, str], dict]) -> list[str]:
    """Per finding, why it fails ("" when its row in the known list covers it exactly). A row's count is the
    number of ways the name is defined; a finding with more fails, and so does one with fewer, so that the row
    is lowered and no slack is left for another copy."""
    out = []
    for f in findings:
        row = rows.get((f["kind"], f["name"]))
        n = count(f)
        if row is None:
            out.append("not in the known list")
        elif n > row["count"]:
            out.append(f"{n} now, the known list says {row['count']}")
        elif n < row["count"]:
            out.append(f"{n} now: lower its row's count from {row['count']} to {n}")
        else:
            out.append("")
    return out


def rel(path: Path) -> str:
    return port_sweep.rel(path)


def demangle_all(units: list[Unit]) -> dict[str, str]:
    """Every mangled name the units define, demangled by llvm-cxxfilt (else c++filt). SIGNATURES needs it, so
    a run with neither stops instead of reporting each constructor's variants as two signatures."""
    import hostenv  # noqa: E402
    names = {n for u in units for n in (*u.strong, *u.weak, *u.functions) if n.startswith("_Z")}
    if not names:
        return {}
    for tool in (hostenv.cxxfilt(), "c++filt"):
        try:
            out = port_sweep.demangle(tool, names)
        except OSError:
            continue
        if any(out[n] != n for n in names):
            return out
    raise SystemExit("one definition: no demangler (llvm-cxxfilt or c++filt) on PATH")


def flags() -> list[str]:
    """The port sweep's flags for x86-64 Linux, with -O0 for -O2."""
    host = ["-O0" if f == "-O2" else f for f in port_sweep.HOST_FLAGS]
    out = [f"--target={TARGET}", *host, *port_sweep.DIAG_FLAGS, "-ferror-limit=1"]
    out += port_sweep.stdlib_flags("project", TARGET)
    out += port_sweep.project_includes()
    if port_sweep.RUNTIME_INCLUDE.is_dir():
        out += ["-I", str(port_sweep.RUNTIME_INCLUDE)]
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--cxx", default=None, help="clang++ (default: as the port sweep, $CXX or clang++ on PATH)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4, help="parallel compiles")
    ap.add_argument("--objects", default=str(OBJECTS), help="object directory (default build/port/one_definition)")
    ap.add_argument("--no-compile", action="store_true", help="check the objects already in --objects")
    ap.add_argument("--only", action="append", default=[], help="regex on the source path (repeatable)")
    ap.add_argument("--json", default=None, help="write the findings here too")
    ap.add_argument("--time-limit", type=float, default=600, help="seconds one file may compile (default 600)")
    args = ap.parse_args()

    srcs = port_sweep.sources(args.only)
    obj_dir = Path(args.objects)
    failed: list[str] = []
    if not args.no_compile:
        cxx = args.cxx or port_sweep.host_cxx()
        fl = flags()
        print(f"one definition: {len(srcs)} sources at -O0, target {TARGET}, {port_sweep.compiler_version(cxx)},"
              f" {args.jobs} jobs", flush=True)
        with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
            results = list(pool.map(lambda s: port_sweep.compile_one(cxx, fl, s, obj_dir, args.time_limit or None), srcs))
        failed = sorted(port_sweep.rel(s) for s, code, _ in results if code != 0)
    units: list[Unit] = []
    for s in srcs:
        source = port_sweep.rel(s)
        obj = port_sweep.obj_path(s, obj_dir)
        if source in failed or not obj.is_file():
            if source not in failed:
                failed.append(source)
            continue
        units.append(read_unit(source, obj))
    failed.sort()
    demangled = demangle_all(units)
    listed = sample_duplicates()
    left_out = set(listed)
    addresses = function_addresses()
    findings = find([u for u in units if u.source not in left_out], demangled, addresses)
    stale = stale_samples(units, listed, demangled, addresses)

    rows = known()
    verdicts = judge(findings, rows)

    print(f"{len(units)} objects read, {len(failed)} sources not compiled (the port sweep reports why),"
          f" {len(left_out & {u.source for u in units})} left out as port/sample_duplicates.txt lists")
    for f, verdict in zip(findings, verdicts):
        label = f["kind"] if verdict else "known"
        print(f"{label:10s} {f['kind'] + ' ' if not verdict else ''}{f['name']}  {demangled.get(f['name'], f['name'])}"
              + (f"  ({verdict})" if verdict else ""))
        if f["kind"] == "BODIES":
            for i, group in enumerate(f["groups"], 1):
                print(f"             body {i}: " + "  ".join(group))
        elif f["kind"] == "SIGNATURES":
            for sym, srcs_ in f["symbols"].items():
                print(f"             {demangled.get(sym, sym)}: " + "  ".join(srcs_))
        else:
            print("             " + "  ".join(f["sources"]))
    found = {(f["kind"], f["name"]) for f in findings}
    gone = sorted(key for key in rows if key not in found)
    for kind, name in gone:
        print(f"STALE      {kind} {name}  is in {rel(KNOWN)} but defined once now: delete its row")
    for src in stale:
        print(f"STALE      {src}  is listed in port/sample_duplicates.txt but duplicates no definition: take it off the list")
    failing = [f for f, v in zip(findings, verdicts) if v]
    counts = {k: sum(1 for f in failing if f["kind"] == k) for k in ("STRONG", "BODIES", "SIGNATURES")}
    print("one definition: " + ", ".join(f"{k} {v}" for k, v in counts.items())
          + f", STALE {len(stale) + len(gone)}; {len(findings) - len(failing)} known ({rel(KNOWN)})")
    if args.json:
        out = Path(args.json)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(json.dumps({"objects": len(units), "not_compiled": failed, "left_out": sorted(left_out),
                                   "findings": [dict(f, verdict=v) for f, v in zip(findings, verdicts)],
                                   "stale_samples": stale, "stale_known": [list(k) for k in gone], "counts": counts},
                                  indent=1) + "\n", encoding="utf-8")
    return 1 if failing or stale or gone else 0


if __name__ == "__main__":
    sys.exit(main())
