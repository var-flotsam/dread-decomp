"""Which class each virtual table belongs to, by evidence in the binary: data/vtable_classes.csv.

The game is built without RTTI, so its virtual tables carry no names (tools/vtables.py finds them as runs of
function pointers). Many of their classes are reflected, though, and a reflected class says so in its own table:
one slot (slot 0 in most hierarchies) holds the class's dynamic-class override, a short function whose only call is
the class's getter, `T::refl_GetClass` (named from the reflection in data/functions/). This reads that and three
weaker kinds of evidence, strongest first; a table takes the first that applies:

  getter      a slot of the table holds a function of at most GETTER_MAX bytes whose one call or tail call is a
              named class getter, T::refl_GetClass (the lowest such slot; `by` is that function). Sourced:
              the getter's name comes from the reflection.
  construct   T::refl_Construct, refl_CopyConstruct or refl_MoveConstruct (named from the reflection) stores the
              table's address point at offset 0 of the object it builds, last of the tables it stores there
              (constructors run base first, so the last store is the class's own; calls that pass the object on
              in x0 are followed, DEPTH deep). `by` is that function. Sourced.
  source      a tracked table already says it: data/vtable_addresses.csv or a `vtable` row of
              data/class_methods.csv (both record the table's object, 0x10 before its address point). Sourced.
  names       every slot function found in no other table is named in data/functions/ as a member of one class,
              from RTTI, a symbol, a library or a string. `by` is the first of them. Sourced.
  base-order  a constructor of a class identified above stores this table at offset 0 k stores before its
              own, and the class's k-th reflected ancestor (data/reflection_types.csv) has no table of its own
              identified: the table is that ancestor's (each ancestor's constructor stores its table in turn).
              Inferred, not sourced: a base class without a virtual table of its own, or one whose constructor
              stores twice, would shift the count (where both are known the position agrees 97% of the time).

data/vtable_classes.csv columns: table,vtable,slots,class,evidence,by,sourced
  table: the address point (the first slot, as tools/vtables.py writes it); vtable: the table's object, 0x10
  before it (the address the original's code loads as `g_unk_<address>` and adds 16 to, and the one
  data/vtable_addresses.csv records); slots: the run's length; class: the class's name as data/functions/ spells
  it; evidence and by: as above; sourced: `yes`, or `inferred` for base-order. Tables no evidence reaches have
  no row. Addresses and names only: no code bytes.

A table whose getter and constructor evidence name two classes keeps the getter's, and the report lists it.

Usage:
  python tools/gen_vtable_classes.py --version 2.1.0             # derive and report; writes nothing
  python tools/gen_vtable_classes.py --version 2.1.0 --write     # also write data/vtable_classes.csv
  python tools/gen_vtable_classes.py --version 2.1.0 --check     # exit 1 if the file is not what this derives
  python tools/gen_vtable_classes.py --version 2.1.0 --function 7100490d14
      # the classes whose tables hold the function, at which slot, and the class that introduces the slot
      # (its highest reflected ancestor whose identified table is long enough), with that slot's function in
      # each ancestor: what a worker needs to write it as the class's member
Reads the user's own dump (orig/<version>/main.elf) and data/; --function reads data/vtable_classes.csv only.
"""

from __future__ import annotations

import argparse
import csv
import difflib
import io
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import vtables  # noqa: E402
from dread import functions  # noqa: E402
from dread.paths import DATA, orig  # noqa: E402

PATH = DATA / "vtable_classes.csv"
COLUMNS = ["table", "vtable", "slots", "class", "evidence", "by", "sourced"]
EVIDENCE = ("getter", "construct", "source", "names", "base-order")
GETTER = "::refl_GetClass"
CONSTRUCTORS = ("::refl_Construct", "::refl_CopyConstruct", "::refl_MoveConstruct")
NAME_SOURCES = ("rtti", "symbol", "library", "string")
GETTER_MAX = 40   # the dynamic-class overrides are 4 (a tail call) to 28 bytes (a call, then the static's address)
DEPTH = 4         # calls followed from a constructor that pass the object on
HEADER = 0x10     # offset-to-top and type info words in front of a primary table's address point
CALLER_SAVED = {f"x{n}" for n in range(19)} | {"x30"}


# --- the image -----------------------------------------------------------------------------------------------

def loads(elf: bytes) -> list[tuple[int, bytes]]:
    """(absolute address, bytes) of each loaded segment of main.elf, rebased as tools/vtables.py rebases."""
    phoff, = struct.unpack_from("<Q", elf, 0x20)
    phentsize, phnum = struct.unpack_from("<HH", elf, 0x36)
    segs = []
    for i in range(phnum):
        ptype, _, off, vaddr, _, filesz, _, _ = struct.unpack_from("<IIQQQQQQ", elf, phoff + i * phentsize)
        if ptype == vtables.PT_LOAD:
            segs.append((vaddr, elf[off:off + filesz]))
    bias = vtables.BASE if min(v for v, _ in segs) < vtables.BASE else 0
    return [(v + bias, d) for v, d in segs]


class Code:
    """Instructions of the original's functions, decoded once each."""

    def __init__(self, segs: list[tuple[int, bytes]], sizes: dict[int, int]):
        import capstone
        self.segs, self.sizes, self.cache = segs, sizes, {}
        self.cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        self.cs.detail = True

    def insns(self, address: int) -> list:
        if address not in self.cache:
            size = self.sizes.get(address, 0)
            code = next((d[address - v:address - v + size] for v, d in self.segs if v <= address < v + len(d)), b"")
            self.cache[address] = list(self.cs.disasm(code, address))
        return self.cache[address]


# --- evidence ------------------------------------------------------------------------------------------------

def branch_targets(insns) -> list[int | None]:
    """Each call and branch-away of a function in order: the target of b/bl, None for br/blr."""
    from capstone import arm64_const as c
    out = []
    for i in insns:
        if i.mnemonic in ("b", "bl") and i.operands and i.operands[0].type == c.ARM64_OP_IMM:
            out.append(i.operands[0].imm)
        elif i.mnemonic in ("br", "blr"):
            out.append(None)
    return out


def getter_evidence(tables: list[tuple[int, list[int]]], targets, sizes: dict[int, int],
                    names: dict[int, str]) -> dict[int, tuple[int, int, str]]:
    """table -> (slot, function, class) for the lowest slot holding a dynamic-class override. `targets(fn)` gives
    a function's branch_targets."""
    out = {}
    for table, run in tables:
        for slot, fn in enumerate(run):
            if sizes.get(fn, GETTER_MAX + 1) > GETTER_MAX:
                continue
            ts = targets(fn)
            if len(ts) == 1 and ts[0] is not None and names.get(ts[0], "").endswith(GETTER):
                out[table] = (slot, fn, names[ts[0]][:-len(GETTER)])
                break
    return out


def _reg(cs, op) -> str:
    """An operand's register as its 64-bit name (w8 -> x8)."""
    name = cs.reg_name(op.reg)
    return "x" + name[1:] if name[:1] in "wx" and name[1:].isdigit() else name


class Stores:
    """The tables a function stores at offset 0 of the object it gets in x0, in order (follows calls that pass the
    object on in x0, DEPTH deep). Tracks registers holding an address built by adrp/add or loaded from a GOT slot
    (`pointers`: slot -> the address its relocation stores) and registers holding the object."""

    def __init__(self, code: Code, pointers: dict[int, int], table_set: set[int]):
        self.code, self.pointers, self.tables, self.memo = code, pointers, table_set, {}

    def __call__(self, address: int, depth: int = 0) -> list[int]:
        if address in self.memo:
            return self.memo[address]
        self.memo[address] = []  # a recursive call sees nothing
        from capstone import arm64_const as c
        cs = self.code.cs
        const: dict[str, int] = {}
        this = {"x0"}
        seq: list[int] = []
        for i in self.code.insns(address):
            m, ops = i.mnemonic, i.operands
            dst = _reg(cs, ops[0]) if ops and ops[0].type == c.ARM64_OP_REG else None
            if m == "adrp":
                const[dst] = ops[1].imm
                this.discard(dst)
            elif m == "add" and len(ops) == 3 and ops[1].type == c.ARM64_OP_REG and ops[2].type == c.ARM64_OP_IMM:
                src = _reg(cs, ops[1])
                if src in const:
                    const[dst] = const[src] + ops[2].imm
                else:
                    const.pop(dst, None)
                this.discard(dst)
            elif m == "ldr" and len(ops) == 2 and ops[1].type == c.ARM64_OP_MEM:
                base = cs.reg_name(ops[1].mem.base)
                slot =const[base] + ops[1].mem.disp if base in const and ops[1].mem.index == 0 else None
                if slot in self.pointers:
                    const[dst] = self.pointers[slot]
                else:
                    const.pop(dst, None)
                this.discard(dst)
            elif m == "mov" and len(ops) == 2 and ops[1].type == c.ARM64_OP_REG:
                src = _reg(cs, ops[1])
                (this.add if src in this else this.discard)(dst)
                if src in const:
                    const[dst] = const[src]
                else:
                    const.pop(dst, None)
            elif m in ("str", "stp") and ops and ops[-1].type == c.ARM64_OP_MEM:
                mem = ops[-1].mem
                base = cs.reg_name(mem.base)
                if base in this and mem.index == 0 and len(ops) in (2, 3):
                    for k, op in enumerate(ops[:-1]):
                        name = cs.reg_name(op.reg)
                        if mem.disp + 8 * k == 0 and name.startswith("x") and const.get(name) in self.tables:
                            seq.append(const[name])
            elif m in ("bl", "b") and ops and ops[0].type == c.ARM64_OP_IMM:
                if "x0" in this and depth < DEPTH and ops[0].imm != address and ops[0].imm in self.code.sizes:
                    seq.extend(self(ops[0].imm, depth + 1))
                if m == "bl":
                    for r in CALLER_SAVED:
                        const.pop(r, None)
                    this -= CALLER_SAVED
            elif m in ("blr",):
                for r in CALLER_SAVED:
                    const.pop(r, None)
                this -= CALLER_SAVED
            elif dst is not None and not m.startswith(("st", "cmp", "cmn", "tst", "cb", "tb", "b.", "fcmp", "ccmp")):
                const.pop(dst, None)
                this.discard(dst)
                if m in ("ldp", "ldnp") and len(ops) > 1 and ops[1].type == c.ARM64_OP_REG:
                    const.pop(_reg(cs, ops[1]), None)
                    this.discard(_reg(cs, ops[1]))
        self.memo[address] = seq
        return seq


def constructor_class(name: str) -> str | None:
    for suffix in CONSTRUCTORS:
        if name.endswith(suffix):
            return name[:-len(suffix)]
    return None


def names_evidence(tables: list[tuple[int, list[int]]], rows: dict[int, dict]) -> dict[int, tuple[str, int]]:
    """table -> (class, first named function) when the table's own functions (in no other table) that carry a name
    from NAME_SOURCES all name one class, and at least one does."""
    where = Counter(fn for _, run in tables for fn in set(run))
    out = {}
    for table, run in tables:
        found = []
        for fn in run:
            r = rows.get(fn)
            if (where[fn] == 1 and r and r["name_source"] in NAME_SOURCES and "::" in r["name"]
                    and not r["name"].startswith("<")):
                found.append((r["name"].rsplit("::", 1)[0], fn))
        if found and len({c for c, _ in found}) == 1:
            out[table] = found[0]
    return out


def ancestors(cls: str, parent: dict[str, str]) -> list[str]:
    out, seen = [], {cls}
    while parent.get(cls) and parent[cls] not in seen:
        cls = parent[cls]
        seen.add(cls)
        out.append(cls)
    return out


def assign(tables: list[tuple[int, list[int]]], getter: dict, constructs: dict[int, tuple[str, list[int]]],
           source: dict[int, str], names: dict, parent: dict[str, str]) -> tuple[list[dict], list[str]]:
    """The rows of data/vtable_classes.csv and the conflicts to report. `constructs`: constructor function ->
    (its class, the tables it stores at offset 0 in order)."""
    final: dict[int, list[tuple[str, int]]] = defaultdict(list)
    for fn, (cls, seq) in sorted(constructs.items()):
        if seq and cls in parent:  # a reflected class (a container's element wrapper stores its element's table)
            final[seq[-1]].append((cls, fn))
    length = dict(tables)
    chosen: dict[int, tuple[str, str, int | str]] = {}
    conflicts = []
    for table, _run in tables:
        built = {c for c, _ in final.get(table, [])}
        if table in getter:
            slot, fn, cls = getter[table]
            chosen[table] = (cls, "getter", fn)
            # A subclass's constructor whose own store was not seen ends on its base's table: not a conflict.
            other = {b for b in built if b != cls and cls not in ancestors(b, parent)}
            if other:
                conflicts.append(f"0x{table:x}: getter 0x{fn:x} says {cls}, a constructor says "
                                 f"{', '.join(sorted(other))}")
        elif len(built) == 1:
            cls = next(iter(built))
            chosen[table] = (cls, "construct", min(fn for c, fn in final[table] if c == cls))
        elif len(built) > 1:
            conflicts.append(f"0x{table:x}: constructors say {', '.join(sorted(built))}; left out")
        elif table in source:
            chosen[table] = (source[table], "source", "data")
        elif table in names:
            chosen[table] = (names[table][0], "names", names[table][1])
    # base-order: the k-th earlier table of an identified constructor's stores is the k-th ancestor's
    has_table = {cls for cls, _, _ in chosen.values()}
    votes: dict[int, set[tuple[str, int]]] = defaultdict(set)
    for fn, (_cls, seq) in sorted(constructs.items()):
        if len(seq) < 2 or seq[-1] not in chosen:
            continue
        dedup = [t for k, t in enumerate(seq) if k == 0 or seq[k - 1] != t]
        chain = ancestors(chosen[seq[-1]][0], parent)
        for k, t in enumerate(reversed(dedup[:-1])):
            if t not in chosen and t in length and k < len(chain) and chain[k] not in has_table:
                votes[t].add((chain[k], fn))
    for t, vs in votes.items():
        classes = {c for c, _ in vs}
        if len(classes) == 1:
            chosen[t] = (next(iter(classes)), "base-order", min(fn for _, fn in vs))
        else:
            conflicts.append(f"0x{t:x}: base order says {', '.join(sorted(classes))}; left out")
    rows = []
    for table in sorted(chosen):
        cls, kind, by = chosen[table]
        rows.append({"table": f"0x{table:x}", "vtable": f"0x{table - HEADER:x}", "slots": len(length[table]),
                     "class": cls, "evidence": kind, "by": by if isinstance(by, str) else f"0x{by:x}",
                     "sourced": "inferred" if kind == "base-order" else "yes"})
    return rows, conflicts


# --- derive, write, check ------------------------------------------------------------------------------------

def source_tables() -> dict[int, str]:
    """Address point -> class from the tracked tables that record a vtable object."""
    out = {}
    with (DATA / "vtable_addresses.csv").open(encoding="utf-8", newline="") as f:
        for r in csv.DictReader(f):
            out[int(r["address"], 16) + HEADER] = r["class"]
    with (DATA / "class_methods.csv").open(encoding="utf-8", newline="") as f:
        for r in csv.DictReader(f):
            if r["kind"] == "vtable" and r["address"]:
                out.setdefault(int(r["address"], 16) + HEADER, r["class"])
    return out


def reflected_parents() -> dict[str, str]:
    with (DATA / "reflection_types.csv").open(encoding="utf-8", newline="") as f:
        return {r["type"]: r["parent"] for r in csv.DictReader(f) if r["kind"] == "class"}


def derive(version: str) -> tuple[list[dict], list[str], int]:
    elf_path = orig(version) / "main.elf"
    if not elf_path.exists():
        sys.exit(f"{elf_path} is missing: tools/setup.py and tools/nso2elf.py produce it from your dump")
    elf = elf_path.read_bytes()
    fn_rows = {int(r["address"], 16): r for r in functions.rows()}
    sizes = {a: int(r["size"]) for a, r in fn_rows.items()}
    names = {a: r["name"] for a, r in fn_rows.items()}
    pointers = vtables.relative_pointers(elf)
    tables = vtables.find_tables(pointers, set(sizes))
    code = Code(loads(elf), sizes)
    getter = getter_evidence(tables, lambda fn: branch_targets(code.insns(fn)), sizes, names)
    stores = Stores(code, pointers, {t for t, _ in tables})
    constructs = {}
    for a, name in names.items():
        cls = constructor_class(name)
        if cls is not None:
            constructs[a] = (cls, stores(a))
    rows, conflicts = assign(tables, getter, constructs, source_tables(), names_evidence(tables, fn_rows),
                             reflected_parents())
    return rows, conflicts, len(tables)


def render(rows: list[dict]) -> str:
    buf = io.StringIO()
    w = csv.DictWriter(buf, fieldnames=COLUMNS, lineterminator="\n")
    w.writeheader()
    w.writerows(rows)
    return buf.getvalue()


def read() -> list[dict]:
    if not PATH.exists():
        sys.exit(f"{PATH} is missing: run tools/gen_vtable_classes.py --version <version> --write")
    with PATH.open(encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


def report(rows: list[dict], conflicts: list[str], n_tables: int) -> list[str]:
    by_kind = Counter(r["evidence"] for r in rows)
    out = [f"gen_vtable_classes: {n_tables:,} tables; {len(rows):,} with a class "
           f"({len({r['class'] for r in rows}):,} classes), {n_tables - len(rows):,} without"]
    out += [f"  {k}: {by_kind[k]:,}" for k in EVIDENCE]
    out.append(f"conflicts: {len(conflicts)}")
    out += [f"  {c}" for c in conflicts]
    return out


# --- --function ----------------------------------------------------------------------------------------------

def function_view(address: int, rows: list[dict], slots: list[dict], parent: dict[str, str],
                  fn_rows: dict[int, dict]) -> list[str]:
    cls_of = {int(r["table"], 16): r for r in rows}
    runs: dict[int, dict[int, int]] = defaultdict(dict)
    for s in slots:
        runs[s["table"]][s["slot"]] = s["function"]
    tables_of: dict[str, list[int]] = defaultdict(list)
    for t, r in cls_of.items():
        tables_of[r["class"]].append(t)

    def label(fn: int) -> str:
        r = fn_rows.get(fn)
        return f"0x{fn:x} {r['name']} ({r['size']} bytes, {r['status']})" if r else f"0x{fn:x}"

    mine = sorted((s["table"], s["slot"]) for s in slots if s["function"] == address)
    out = [f"{label(address)}: in {len(mine)} table slots"]
    classes = set()
    for t, slot in mine:
        r = cls_of.get(t)
        out.append(f"  table 0x{t:x} slot {slot}: " + (f"{r['class']} ({r['evidence']}, {r['sourced']})" if r
                                                         else "no class known"))
        if r:
            classes.add((r["class"], slot))
    for cls, slot in sorted(classes):
        intro = cls
        lines = []
        for anc in ancestors(cls, parent):
            ts = tables_of.get(anc)
            if not ts:
                lines.append(f"    {anc}: no table identified")
                continue
            fn = runs[min(ts)].get(slot)
            if fn is None:
                lines.append(f"    {anc}: {len(runs[min(ts)])} slots, not this one")
                continue
            intro = anc
            lines.append(f"    {anc}: {label(fn)}")
        out.append(f"  {cls}, slot {slot}: introduced by {intro}" + (" (its own slot)" if intro == cls else ""))
        out += lines
    return out


def stale_lines(current: str, derived: str) -> list[str]:
    """The lines that differ between the committed file and the derived one, as a unified
    diff with no context: a run without the dump can then apply what the check derived."""
    return [line.rstrip("\n") for line in difflib.unified_diff(
        current.splitlines(keepends=True), derived.splitlines(keepends=True),
        "committed", "derived now", n=0)]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--write", action="store_true", help="write data/vtable_classes.csv")
    mode.add_argument("--check", action="store_true", help="exit 1 if data/vtable_classes.csv is stale")
    mode.add_argument("--function", help="address of a function: its tables' classes and the slot's ancestors")
    args = ap.parse_args()

    if args.function is not None:
        fn_rows = {int(r["address"], 16): r for r in functions.rows()}
        slots = (vtables.read(args.version) if vtables.slots_path(args.version).exists()
                 else [dict(r, table=int(r["table"], 16), function=int(r["function"], 16))
                       for r in vtables.build(args.version, 3)])
        print("\n".join(function_view(int(args.function, 16), read(), slots, reflected_parents(), fn_rows)))
        return 0
    rows, conflicts, n_tables = derive(args.version)
    text = render(rows)
    if args.check:
        current = PATH.read_text(encoding="utf-8") if PATH.exists() else ""
        if current != text:
            print("\n".join(stale_lines(current, text)))
            print(f"{PATH.relative_to(DATA.parent).as_posix()} is stale: run tools/gen_vtable_classes.py "
                  f"--version {args.version} --write")
            return 1
        print(f"{PATH.relative_to(DATA.parent).as_posix()}: up to date ({len(rows):,} tables)")
        return 0
    print("\n".join(report(rows, conflicts, n_tables)))
    if args.write:
        PATH.write_text(text, encoding="utf-8", newline="\n")
        print(f"wrote {PATH.relative_to(DATA.parent).as_posix()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
