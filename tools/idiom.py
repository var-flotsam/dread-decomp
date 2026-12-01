#!/usr/bin/env python3
"""Find matched functions whose original code has the instructions a near-miss draft gets wrong.

A near miss usually differs from the original in one instruction choice: tbnz for cbnz, msub for madd,
compare operands swapped, mvn for eor #1, a compare constant off by one. Some function that already matches
(status `O`) almost always compiles to the same few instructions from similar logic, and its source shows a
spelling that produces them. This builds the draft as tools/trymatch.py does, aligns each function that does
not match with the original, and for every differing stretch takes the original's instructions plus two on
each side, abstracted, and looks for the same window in the original code of every matched function. Each hit
is printed with the matched function's source file and the source lines that produced the window (from a
line-table build of that file; the whole function when there is none).

Abstraction, in the order hits are searched:
  level 1  registers reduced to their class (w, x, s, d, q, v), struct offsets in [reg, #off] to #m,
           branch and call targets and adrp/lo12 address fields blanked; other immediates kept
  level 2  level 1 with every immediate blanked too
Hits are ranked by whether they also have the original's register pattern (registers renamed in order of
first use; this is what tells `orr x8, x9, x8` from `orr x8, x8, x9`) and its exact offsets, then by
hand-written source over generated. With no hit at two instructions of context, one is tried.

The matched corpus is indexed once into build/idiom/<version>/index.pkl (about a minute) and brought up to
date on each run when data/functions/ has new matches; the source of each matched function comes from
tools/check.py's diff cache (build/check/<version>/). Everything printed, original instructions included, is
for the terminal only: never write it into tracked files.

Usage:
  python tools/idiom.py --version 2.1.0 drafts/game/Foo/fn_7101178564.cpp
  python tools/idiom.py --version 2.1.0 0x7101178564           # the draft drafts/INDEX.csv lists for it
  python tools/idiom.py --version 2.1.0 FILE.cpp --top 5 --context 3 [--address ADDR] [--no-lines]
  python tools/idiom.py --version 2.1.0 --reindex              # rebuild the index from scratch
"""

from __future__ import annotations

import argparse
import bisect
import csv
import hashlib
import json
import pickle
import re
import subprocess
import sys
from array import array
from difflib import SequenceMatcher
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FORMAT = 1  # of the index: raise it when exact_tokens changes
GENERATED_DIRS = ("reflection", "reflection_types", "reflection_statics", "clones", "tables", "lifted")

# --- abstraction -------------------------------------------------------------------------------------------

_REG = re.compile(r"\b(?:[xwqdsbhv]\d+|[xw]zr|sp|lr|fp)(?:\.\w+)?\b")
_REGPARTS = re.compile(r"([xwvqdshb])(\d+)(\.\w+)?$")
_BASE = re.compile(r"\[(\w+)")
_MEM0 = re.compile(r"\[(\w+)\]")
_IMM = re.compile(r"#-?(?:0x[0-9a-f]+|\d+(?:\.\d+)?(?:e[-+]?\d+)?)")
_MEMOFF = re.compile(r"\[(\w+), #-?(?:0x[0-9a-f]+|\d+)\]")


def exact_tokens(insns: list[tuple[str, str]]) -> list[str]:
    """One token per instruction (mnemonic, capstone operand text) with the fields that depend on where the
    code sits blanked: branch and call targets (<t>), adrp and adr pages (<pg>) and the low 12 bits an add or
    load/store adds to a page (#lo; our objects leave them zero, the original has them filled in)."""
    out = []
    pages: set[str] = set()
    for m, ops in insns:
        regs = [r.strip() for r in ops.split(",")] if ops else []
        if m in ("b", "bl") or m.startswith("b."):
            tok = f"{m} <t>"
        elif m in ("cbz", "cbnz"):
            tok = f"{m} {regs[0]}, <t>"
        elif m in ("tbz", "tbnz"):
            tok = f"{m} {regs[0]}, {regs[1]}, <t>"
        elif m in ("adrp", "adr"):
            tok = f"{m} {regs[0]}, <pg>"
        elif m.startswith("ld") and ops and "[" not in ops and len(regs) == 2 and regs[1].startswith("#"):
            tok = f"{m} {regs[0]}, <t>"  # a pc-relative literal load
        else:
            base = _BASE.search(ops)
            base = base.group(1) if base else (regs[1] if m == "add" and len(regs) > 2 else None)
            if base is not None and base in pages:
                ops = _IMM.sub("#lo", _MEM0.sub(r"[\1, #0]", ops))
            tok = f"{m} {ops}".strip()
        if m == "adrp":
            pages.add(regs[0])
        elif regs and regs[0] in pages and not m.startswith("st"):
            pages.discard(regs[0])  # the page register is overwritten
        out.append(tok)
    return out


def _regclass(mo: re.Match) -> str:
    r = mo.group(0)
    p = _REGPARTS.match(r)
    if not p:
        return r  # xzr, wzr, sp
    return p.group(1) + (p.group(3) or "")


def level_token(tok: str, level: int) -> str:
    """An exact token at abstraction level 1 (register classes, struct offsets blanked) or 2 (also every
    immediate blanked)."""
    m, _, ops = tok.partition(" ")
    ops = _MEMOFF.sub(r"[\1, #m]", ops)
    ops = _REG.sub(_regclass, ops)
    if level >= 2:
        ops = _IMM.sub("#i", ops)
    return f"{m} {ops}".strip()


def canon(toks: list[str], offsets: bool = True) -> tuple[str, ...]:
    """Tokens with registers renamed in order of first use (x8 and w8 are one register, as are d8, s8 and v8),
    so two windows compare equal when they differ only by a consistent renaming. Without offsets the struct
    offsets are blanked too."""
    seen: dict[tuple[str, str], int] = {}

    def sub(mo: re.Match) -> str:
        p = _REGPARTS.match(mo.group(0))
        if not p:
            return mo.group(0)
        bank = "g" if p.group(1) in "xw" else "f"
        k = seen.setdefault((bank, p.group(2)), len(seen))
        return f"{p.group(1)}{k}{p.group(3) or ''}"

    out = []
    for t in toks:
        m, _, ops = t.partition(" ")
        if not offsets:
            ops = _MEMOFF.sub(r"[\1, #m]", ops)
        out.append(f"{m} {_REG.sub(sub, ops)}".strip())
    return tuple(out)


def disassemble(code: bytes) -> list[tuple[str, str]]:
    """(mnemonic, operands) per 4-byte word; a word capstone cannot decode becomes ('.word', '')."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    out: list[tuple[str, str]] = []
    off = 0
    while off < len(code):
        for _a, size, m, ops in cs.disasm_lite(code[off:], off):
            out.append((m, ops))
            off += size
        if off < len(code):
            out.append((".word", ""))
            off += 4
    return out


# --- differing stretches -----------------------------------------------------------------------------------

class Region:
    """A stretch [i1, i2) of the original's instructions that ours, [j1, j2), gets differently. kind is
    'replace', 'delete' (only the original has them), 'insert' (only ours has instructions here, i1 == i2)
    or 'registers' (same instructions, another register pattern)."""

    def __init__(self, kind: str, i1: int, i2: int, j1: int, j2: int):
        self.kind, self.i1, self.i2, self.j1, self.j2 = kind, i1, i2, j1, j2

    def __repr__(self) -> str:
        return f"Region({self.kind!r}, {self.i1}, {self.i2}, {self.j1}, {self.j2})"

    def __eq__(self, other) -> bool:
        return isinstance(other, Region) and repr(self) == repr(other)


_NO_DEST = ("cmp", "cmn", "tst", "fcmp", "fcmpe", "ccmp", "ccmn", "fccmp", "fccmpe", "cbz", "cbnz", "tbz", "tbnz",
            "ret", "br", "blr", "prfm")
_READS_DEST = ("movk", "bfi", "bfxil", "bfm", "fmla", "fmls", "ins")
_CALLER_SAVED = [("g", str(n)) for n in range(19)] + [("f", str(n)) for n in (*range(8), *range(16, 32))]


def _reg_key(r: str) -> tuple[str, str] | None:
    p = _REGPARTS.match(r)
    if not p:
        return None  # sp, xzr, wzr
    return ("g" if p.group(1) in "xw" else "f", p.group(2))


def sources(tokens: list[str]) -> list[list]:
    """For each instruction, where each register it reads was last written: the index of that instruction, or
    the register's name when nothing before it in the function writes it (an argument or a callee-saved value).
    Calls write every caller-saved register. Two versions that differ only in register choice have the same
    sources at every aligned instruction; a swapped operand pair does not."""
    last: dict[tuple[str, str], int] = {}
    out = []
    for k, tok in enumerate(tokens):
        m, _, ops = tok.partition(" ")
        regs = [mo.group(0) for mo in _REG.finditer(ops)]
        if m in _NO_DEST or m.startswith(("st", "b.")) or m in ("b", "bl"):
            dests, reads = [], regs
        elif m.startswith("ldp") or m.startswith("ldnp") or m.startswith("ldxp") or m.startswith("ldaxp"):
            dests, reads = regs[:2], regs[2:]
        elif m in _READS_DEST:
            dests, reads = regs[:1], regs
        else:
            dests, reads = regs[:1], regs[1:]
        src = []
        for r in reads:
            key = _reg_key(r)
            src.append(r if key is None else last.get(key, "in:" + "".join(key)))
        out.append(src)
        for r in dests:
            key = _reg_key(r)
            if key is not None:
                last[key] = k
        if m in ("bl", "blr"):
            for key in _CALLER_SAVED:
                last[key] = k
    return out


def regions(orig: list[str], ours: list[str]) -> list[Region]:
    """Where two exact token lists differ: stretches the level-1 alignment does not pair, then, inside the
    paired stretches, instructions that read their registers from other instructions than the original's
    (sources(): a swapped operand pair, or a value taken from another copy), adjacent ones merged."""
    a = [level_token(t, 1) for t in orig]
    b = [level_token(t, 1) for t in ours]
    out: list[Region] = []
    opcodes = SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
    to_ours = {i1 + k: j1 + k for tag, i1, i2, j1, j2 in opcodes if tag == "equal" for k in range(i2 - i1)}
    src_o, src_u = sources(orig), sources(ours)

    from_ours = {j: i for i, j in to_ours.items()}

    def same_source(so, su) -> bool:
        if isinstance(so, int) and so not in to_ours or isinstance(su, int) and su not in from_ours:
            return True  # written inside a stretch that differs anyway
        return to_ours.get(so, so) == su

    def same_sources(oi: int, oj: int) -> bool:
        a, b = src_o[oi], src_u[oj]
        return len(a) == len(b) and all(same_source(so, su) for so, su in zip(a, b))

    for tag, i1, i2, j1, j2 in opcodes:
        if tag != "equal":
            out.append(Region(tag, i1, i2, j1, j2))
            continue
        run: Region | None = None
        for k in range(i2 - i1):
            oi, oj = i1 + k, j1 + k
            same = orig[oi] == ours[oj] or same_sources(oi, oj)
            if not same:
                if run is not None and run.i2 == oi:
                    run.i2, run.j2 = oi + 1, oj + 1
                else:
                    run = Region("registers", oi, oi + 1, oj, oj + 1)
                    out.append(run)
    out.sort(key=lambda r: (r.i1, r.j1))
    return out


# --- the matched corpus ------------------------------------------------------------------------------------

def _char(i: int) -> str:
    i += 1  # 0 separates functions
    return chr(i + 0x800 if i >= 0xD800 else i)


class Corpus:
    """Exact token ids of every matched function's original code, and one string per level in which each
    character is a level token (functions separated by NUL), so str.find does the search."""

    def __init__(self):
        self.vocab: list[str] = []
        self.ids: dict[str, int] = {}
        self.funcs: dict[int, array] = {}
        self.sources: dict[int, str] = {}
        self.digest = ""
        self._derived = False

    # building
    def intern(self, tok: str) -> int:
        i = self.ids.get(tok)
        if i is None:
            i = self.ids[tok] = len(self.vocab)
            self.vocab.append(tok)
        return i

    def add(self, addr: int, tokens: list[str]) -> None:
        self.funcs[addr] = array("I", (self.intern(t) for t in tokens))
        self._derived = False

    def derive(self) -> None:
        self.order = sorted(self.funcs)
        self.starts: list[int] = []
        self.level_ids: dict[int, dict[str, int]] = {}
        self.text: dict[int, str] = {}
        for level in (1, 2):
            lids: dict[str, int] = {}
            chars = [_char(lids.setdefault(level_token(t, level), len(lids))) for t in self.vocab]
            parts, pos = [], 0
            starts = []
            for a in self.order:
                starts.append(pos)
                parts.append("".join([chars[i] for i in self.funcs[a]]) + "\0")
                pos += len(self.funcs[a]) + 1
            self.level_ids[level] = lids
            self.text[level] = "".join(parts)
            self.starts = starts
        self._derived = True

    # searching
    def query(self, tokens: list[str], level: int) -> str | None:
        lids = self.level_ids[level]
        out = []
        for t in tokens:
            i = lids.get(level_token(t, level))
            if i is None:
                return None
            out.append(_char(i))
        return "".join(out)

    def find(self, tokens: list[str], level: int, limit: int = 20000, skip: int | None = None) -> list[tuple[int, int]]:
        """(function address, instruction index) of every place the window occurs at `level`."""
        if not self._derived:
            self.derive()
        q = self.query(tokens, level)
        if not q:
            return []
        text, out = self.text[level], []
        i = text.find(q)
        while i != -1 and len(out) < limit:
            f = bisect.bisect_right(self.starts, i) - 1
            addr = self.order[f]
            if addr != skip:
                out.append((addr, i - self.starts[f]))
            i = text.find(q, i + 1)
        return out

    def tokens(self, addr: int, lo: int, hi: int) -> list[str]:
        return [self.vocab[i] for i in self.funcs[addr][lo:hi]]

    def __getstate__(self):
        return {"format": FORMAT, "vocab": self.vocab, "funcs": self.funcs, "sources": self.sources,
                "digest": self.digest}

    def __setstate__(self, s):
        self.__init__()
        if s.get("format") != FORMAT:  # tokens of another abstraction: start again
            return
        self.vocab, self.funcs, self.sources, self.digest = s["vocab"], s["funcs"], s["sources"], s["digest"]
        self.ids = {t: i for i, t in enumerate(self.vocab)}


def index_path(version: str) -> Path:
    return ROOT / "build" / "idiom" / version / "index.pkl"


def matched_sources(version: str) -> dict[int, str]:
    """Matched address -> the src/ file whose object defines it, from check.py's diff cache; a hand-written
    file wins over a generated one."""
    cache = ROOT / "build" / "check" / version
    out: dict[int, str] = {}
    for p in cache.rglob("*.o.diff.json"):
        rel = p.relative_to(cache)
        stem = rel.as_posix()[:-len(".o.diff.json")]
        src = next((f"src/{stem}{ext}" for ext in (".cpp", ".c", ".cc") if (ROOT / "src" / f"{stem}{ext}").is_file()),
                   None)
        if src is None:
            continue
        try:
            entries = json.loads(p.read_text(encoding="utf-8"))["entries"]
        except (OSError, ValueError, KeyError, TypeError):
            continue
        for e in entries:
            a = e.get("address")
            if e.get("matching") and a is not None and (a not in out or is_generated(out[a])):
                out[a] = src
    return out


def is_generated(src: str) -> bool:
    parts = src.split("/")
    return len(parts) > 1 and parts[1] in GENERATED_DIRS


def load_corpus(version: str, rows: dict[str, dict], original, reindex: bool = False) -> Corpus:
    """The index, brought up to date with the functions data/functions/ lists as `O`."""
    path = index_path(version)
    corpus = None
    if not reindex and path.is_file():
        try:
            with open(path, "rb") as f:
                corpus = pickle.load(f)
            if not isinstance(corpus, Corpus) or getattr(corpus, "vocab", None) is None:
                corpus = None
        except Exception:
            corpus = None
    matched = sorted(int(a, 16) for a, r in rows.items() if r.get("status") == "O")
    digest = hashlib.sha256(",".join(map(str, matched)).encode()).hexdigest()
    if corpus is not None and corpus.digest == digest:
        return corpus
    if corpus is None:
        corpus = Corpus()
    wanted = set(matched)
    for a in [a for a in corpus.funcs if a not in wanted]:
        del corpus.funcs[a]
    new = [a for a in matched if a not in corpus.funcs and a in original.sizes]
    if new:
        print(f"idiom: indexing {len(new)} matched functions into {path.relative_to(ROOT)}", file=sys.stderr)
    for a in new:
        corpus.add(a, exact_tokens(disassemble(original.function(a))))
    corpus.sources = matched_sources(version)
    corpus.digest = digest
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(".tmp")
    with open(tmp, "wb") as f:
        pickle.dump(corpus, f, protocol=pickle.HIGHEST_PROTOCOL)
    tmp.replace(path)
    return corpus


# --- source lines of a hit ---------------------------------------------------------------------------------

_SYM_LINE = re.compile(r"^[0-9a-f]{16} <?([^>]+?)>?:$")
_INSN_LINE = re.compile(r"^\s+([0-9a-f]+):\s")


def parse_objdump_lines(text: str) -> dict[str, dict[int, tuple[str, int]]]:
    """llvm-objdump -d -l output -> symbol -> byte offset -> (file, line)."""
    out: dict[str, dict[int, tuple[str, int]]] = {}
    sym, loc = None, None
    for line in text.splitlines():
        m = _SYM_LINE.match(line)
        if m:
            sym, loc = m.group(1), None
            out.setdefault(sym, {})
            continue
        if line.startswith("; "):
            path, sep, num = line[2:].rpartition(":")
            if sep and num.strip().isdigit():
                loc = (path, int(num))
            continue
        m = _INSN_LINE.match(line)
        if m and sym is not None and loc is not None:
            out[sym][int(m.group(1), 16)] = loc
    return out


class LineTables:
    """Line tables of matched sources, built on demand with -gline-tables-only into build/idiom/."""

    def __init__(self, version: str, original, by_name):
        self.version, self.original, self.by_name = version, original, by_name
        self.cache: dict[str, dict[int, tuple[str, dict[int, tuple[str, int]], bool]] | None] = {}

    def table(self, src: str):
        """address -> (symbol, offset -> (file, line), bytes match) for one source, or None."""
        if src in self.cache:
            return self.cache[src]
        import asmdiff
        import buildcfg
        import check
        path = ROOT / src
        out_dir = ROOT / "build" / "idiom" / self.version / "obj"
        out_dir.mkdir(parents=True, exist_ok=True)
        obj = out_dir / (hashlib.sha256(src.encode()).hexdigest()[:16] + ".o")
        result = None
        r = subprocess.run(buildcfg.cxx_command(path, obj, ["-gline-tables-only"]), capture_output=True, text=True)
        if r.returncode == 0:
            objdump = Path(buildcfg.fetch_toolchains.clang_path(buildcfg.COMPILER)).parent / "llvm-objdump"
            d = subprocess.run([str(objdump), "-d", "-l", "--no-show-raw-insn", str(obj)],
                               capture_output=True, text=True, encoding="utf-8", errors="replace")
            lines = parse_objdump_lines(d.stdout)
            diffs, _, _, _ = check.diff_with_targets(asmdiff.read_object(obj), self.original, self.by_name,
                                                     source=src)
            result = {res.address: (res.symbol, lines.get(res.symbol, {}), res.bytes_match) for res in diffs}
        self.cache[src] = result
        return result


def show_source(path: Path, numbers: list[int], indent: str) -> None:
    try:
        text = path.read_text(encoding="utf-8", errors="replace").splitlines()
    except OSError:
        return
    for n in numbers:
        if 0 < n <= len(text):
            print(f"{indent}{n:5}  {text[n - 1].rstrip()[:110]}")


def rel(p: str) -> str:
    try:
        return Path(p).resolve().relative_to(ROOT).as_posix()
    except (ValueError, OSError):
        return p


# --- the command -------------------------------------------------------------------------------------------

def resolve_input(arg: str) -> tuple[Path, int | None]:
    """A source path, or an address that drafts/INDEX.csv lists a draft for."""
    p = Path(arg)
    if p.suffix in (".cpp", ".c", ".cc"):
        return p.resolve(), None
    addr = int(arg, 16)
    with open(ROOT / "drafts" / "INDEX.csv", newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            if int(row["address"], 16) == addr:
                return (ROOT / row["file"]).resolve(), addr
    raise SystemExit(f"{arg}: no draft for this address in drafts/INDEX.csv; pass the source file")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("input", nargs="?", help="a draft or source file, or the address of a draft")
    ap.add_argument("--address", help="only this function of the file")
    ap.add_argument("--top", type=int, default=3, help="hits shown per stretch (default 3)")
    ap.add_argument("--context", type=int, default=2, help="instructions of context on each side (default 2)")
    ap.add_argument("--max-regions", type=int, default=8, help="stretches searched per function (default 8)")
    ap.add_argument("--max-span", type=int, default=6, help="longest stretch of the original searched (default 6)")
    ap.add_argument("--no-lines", action="store_true", help="skip the line-table builds; print file and offset")
    ap.add_argument("--reindex", action="store_true", help="rebuild the index from scratch")
    ap.add_argument("--obj-dir", type=Path, help="where the draft's object goes (default build/idiom/<version>/)")
    args = ap.parse_args()

    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import asmdiff
    import buildcfg
    import check

    rows, _ = check.load_csv()
    original = asmdiff.Original(args.version)
    corpus = load_corpus(args.version, rows, original, args.reindex)
    if not args.input:
        print(f"idiom: {len(corpus.funcs)} matched functions indexed")
        return 0
    src, only = resolve_input(args.input)
    if args.address:
        only = int(args.address, 16)
    obj = (args.obj_dir or ROOT / "build" / "idiom" / args.version) / (src.stem + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    r = subprocess.run(buildcfg.cxx_command(src, obj), capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stderr, end="")
        return 2
    by_name = check.csv_by_name(rows)
    funcs = asmdiff.read_object(obj)
    codes = {f.symbol: f.code for f in funcs}
    source = src.relative_to(ROOT).as_posix() if src.is_relative_to(ROOT) else None
    results, names, _, _ = check.diff_with_targets(funcs, original, by_name, source=source)
    lines = None if args.no_lines else LineTables(args.version, original, by_name)
    shown = 0
    for res in results:
        if only is not None and res.address != only:
            continue
        shown += 1
        if res.bytes_match:
            print(f"MATCH  {res.address:#x}  {names.get(res.symbol, res.symbol)}")
            continue
        report(res, names.get(res.symbol, res.symbol), original.function(res.address), codes[res.symbol],
               corpus, rows, lines, args)
    if not shown:
        print("idiom: no function of the file maps to " + (f"{only:#x}" if only is not None else "an address"))
        return 1
    return 0


def report(res, name: str, orig_code: bytes, our_code: bytes, corpus: Corpus, rows, lines, args) -> None:
    orig_insns, our_insns = disassemble(orig_code), disassemble(our_code)
    orig, ours = exact_tokens(orig_insns), exact_tokens(our_insns)
    regs = regions(orig, ours)
    print(f"{res.score:6.1%}  {res.address:#x}  {name}: {len(regs)} differing stretch"
          f"{'es' if len(regs) != 1 else ''}")
    for n, r in enumerate(regs[:args.max_regions], 1):
        print(f"\n  [{n}] {r.kind}, original {r.i1}..{r.i2 - 1} (+{r.i1 * 4:#x}), ours {r.j1}..{r.j2 - 1}")
        for i in range(r.i1, r.i2):
            print(f"        original  {orig_insns[i][0]} {orig_insns[i][1]}")
        for j in range(r.j1, r.j2):
            print(f"        ours      {our_insns[j][0]} {our_insns[j][1]}")
        if r.i2 - r.i1 > args.max_span:
            print(f"      not searched: {r.i2 - r.i1} instructions of the original (--max-span {args.max_span})")
            continue
        search(r, orig, corpus, rows, lines, args, res.address)
    if len(regs) > args.max_regions:
        print(f"\n  ... {len(regs) - args.max_regions} more stretches (--max-regions)")
    print()


def windows(n: int, r: Region, context: int) -> list[tuple[int, int]]:
    """The original's instruction ranges to search for a region, widest first: `context` instructions on each
    side, then fewer, the side before the stretch kept longer on a tie (it sets up the operands). Each has at
    least two instructions."""
    out = []
    for total in range(2 * context, -1, -1):
        for before in range(min(total, context), -1, -1):
            after = total - before
            if after > context:
                continue
            lo, hi = max(0, r.i1 - before), min(n, max(r.i2, r.i1) + after)
            if hi - lo >= 2 and (lo, hi) not in out:
                out.append((lo, hi))
    return out


def rank(corpus: Corpus, rows, hits: list[tuple[int, int]], want: list[str]) -> dict[int, tuple[tuple, int]]:
    """Best hit per function: (exact register pattern and offsets, register pattern, has a source, hand-written,
    smaller function first) -> instruction index."""
    exact, loose = canon(want), canon(want, offsets=False)
    ranked: dict[int, tuple[tuple, int]] = {}
    for addr, pos in hits:
        toks = corpus.tokens(addr, pos, pos + len(want))
        src = corpus.sources.get(addr)
        key = (canon(toks) == exact, canon(toks, offsets=False) == loose, src is not None,
               src is not None and not is_generated(src), -int(rows.get(f"{addr:#x}", {}).get("size", 0) or 0))
        if addr not in ranked or key > ranked[addr][0]:
            ranked[addr] = (key, pos)
    return ranked


def search(r: Region, orig: list[str], corpus: Corpus, rows, lines, args, skip: int) -> None:
    """Search the widest window first; settle for the first that has a hit with the original's register
    pattern, else report the widest that has any hit."""
    first = best = None
    for lo, hi in windows(len(orig), r, args.context):
        for level in (1, 2):
            hits = corpus.find(orig[lo:hi], level, skip=skip)
            if not hits:
                continue
            ranked = rank(corpus, rows, hits, orig[lo:hi])
            found = (level, lo, hi, hits, ranked)
            first = first or found
            if any(k[1] for k, _ in ranked.values()):
                best = found
                break
        if best:
            break
    best = best or first
    if not best:
        print("      no matched function has this window")
        return
    level, lo, hi, hits, ranked = best
    same_regs = sum(1 for k, _ in ranked.values() if k[1])
    print(f"      level {level}, window {r.i1 - lo} before and {hi - max(r.i2, r.i1)} after: {len(hits)} hits in "
          f"{len(ranked)} matched functions, {same_regs} with the original's register pattern")
    for addr, (key, pos) in sorted(ranked.items(), key=lambda kv: kv[1][0], reverse=True)[:args.top]:
        row = rows.get(f"{addr:#x}", {})
        tag = "exact" if key[0] else ("regs" if key[1] else "shape")
        src = corpus.sources.get(addr)
        at = pos + (r.i1 - lo)
        print(f"      [{tag}] {addr:#x} {row.get('name', '')}  {src or '(source not in the check cache)'}  "
              f"+{at * 4:#x}")
        if src is None or lines is None:
            continue
        table = lines.table(src)
        entry = table.get(addr) if table else None
        if entry is None or not entry[1]:
            print("             (no line table for it)")
            continue
        _, offsets, same = entry
        locs = []
        for i in range(pos, pos + hi - lo):
            loc = offsets.get(i * 4)
            if loc and loc not in locs:
                locs.append(loc)
        if not same:
            print("             (its line-table build does not match; lines are approximate)")
        for path, group in _group(locs):
            print(f"             {rel(path)}")
            show_source(Path(path), group, "           ")


def _group(locs: list[tuple[str, int]]) -> list[tuple[str, list[int]]]:
    out: list[tuple[str, list[int]]] = []
    for path, n in locs:
        if out and out[-1][0] == path:
            if n not in out[-1][1]:
                out[-1][1].append(n)
        else:
            out.append((path, [n]))
    return out


if __name__ == "__main__":
    sys.exit(main())
