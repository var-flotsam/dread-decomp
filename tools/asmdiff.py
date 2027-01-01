#!/usr/bin/env python3
"""Compare functions in a compiled AArch64 object file against the original binary.

Functions are matched by name: any symbol containing fn_<10 hex digits> is
compared against that address in the original module (size from .eh_frame).
Instruction fields that a relocation fills in (ADRP pages, lo12 offsets, BL/B
targets, conditional branch offsets) are masked on both sides.

Relocation targets are checked separately (check_relocs), so a function that
matches byte-for-byte also has to name the original's callees, globals and GOT
slots. Each relocation's symbol is resolved to an original address (fn_<addr>,
g_unk_<addr>, or whatever the caller's resolver knows) and compared with the
target the original instruction encodes:
  CALL26/JUMP26          the BL/B offset; a PLT stub is followed to the import it names
  ADRP + ADD/LDST lo12   the absolute address (pairs on the same symbol+addend; an
                         unpaired half checks only its page or its low 12 bits)
  ADR_GOT_PAGE + LD64_GOT_LO12_NC   the slot's RELATIVE relocation (or the import's name); the slot must lie in
                         the original's .got (Original.got_bounds), and a plain ADRP / lo12 address, paired
                         or not, must not (kind `got-direct`)
An object our object defines (ObjReloc.home) must lie in the same part of the original (REGIONS: the read-only
segment, the writable segment's initialized part, or its zero-filled rest).
Contents are checked for the two kinds of data a function reaches by a section-relative
ADRP + lo12 pair: a string literal (`.rodata.str*` with one-byte characters) and a constant-pool
entry (`.rodata.cst*`: floating-point constants, vector constants, the lookup table a switch
compiles to). The bytes in our object must equal the bytes at the address the original's
instructions encode, the string's terminator included, so a longer original string differs too, and those bytes
must lie in its read-only segment (the same bytes in the writable segment are another object). A 32-bit string literal
(`.rodata.str*` with four-byte characters) is compared the same way (ObjReloc.wide), at an address a 32-bit character
can have. A 32-bit text in plain `.rodata`, the compiler's copy of a local array's or struct's initial value, is
compared whole when it is private to the function and the code only loads from inside it (plain_text,
compare_plain_text, kind `text`).
A switch's jump table in the function's own `.rodata.<symbol>` section is checked the same way
(jump_table, compare_jump_table): the dispatch after its adrp + add is decoded (an ldrb/ldrh of the
entry, an adr anchor, an add scaling it by 4, a br), and the original's table, in its read-only data,
must hold our table's bytes over our table's whole length, the compare before the dispatch must allow
no more entries than that, and every entry must lead inside the function (kind `jumptable`).
A switch's value lookup table (the constants a switch whose cases each yield one compiles to, in plain
`.rodata` under the project's flags) is checked on the owner's three conditions of 2026-12-08 (value_table,
compare_value_table, kind `valuetable`): it is the compiler's private table for the function (no symbol, no
relocation of its own, no other section of our object points into it, and the dispatch that reads it is
decoded: a compare and an out-of-range branch, in a switch with holes a test of its cases' mask too, then an
indexed load from the adrp + add's register), the original's bytes at the address its instructions encode, in its
read-only data, equal ours over every entry the compare allows, and nothing else of the original forms or holds an
address in it (Original.reaches_into: every `adrp` to its page followed through its function, every `adr`, literal load and relocated data cell).
A table another part of the original reaches stays unchecked, as before, with why in RelocReport.notes (printed
by -v and on check.py's UNCHECKED line); a different place or different bytes are a mismatch.
Conditional branches, other section-relative references (a table whose dispatch is not decoded, 16-bit
strings, local data) and symbols that do not resolve are counted as unchecked by kind, never as a
mismatch; the references to guard variables and inline functions' statics among the unresolved ones
are listed in RelocReport.statics, for check.py to verify across functions (tools/dread/inline_statics.py), and
the references to a static or guard of a function of the object itself (one that is not inline) in
RelocReport.owned, for check.py to compare with what that function encodes (inline_statics.owned). A page load is
paired with the first low half after it; a later low half of a static of the object is compared too, when every path to
it carries one page load of the same symbol and addend, and so is a static whose address the code forms from another's
(tools/dread/shared_page.py).

Usage:
  python tools/asmdiff.py --version 2.1.0 build/obj/foo.o [-v] [--no-reloc]
As a library: diff_object(obj_path, original, strict=False) -> list[FunctionResult]
              check_relocs(result, original, resolve) -> RelocReport
With strict=True (what the generators use) a function whose bytes match is also checked for
its relocation targets: its symbols are demangled with llvm-cxxfilt (one call per object,
object_resolver) and resolved through fn_/g_unk_<addr> names in any namespace, the globals
data/global_names.csv names (tools/dread/global_names.py) or the functions the object itself defines; a wrong target lands in FunctionResult.reloc_mismatches
and makes `matching` False (bytes_match stays True). Without strict the caller runs
check_relocs itself, as check.py does with its data/functions/ names as a further source.
The command line resolves symbols as check.py does (demangled fn_/g_unk_ names, unique
data/functions/ names) and prints a RELOC line under each matching function with a wrong target;
without check.py's tools (the toolchain modules) it demangles on its own, and without
llvm-cxxfilt it says so on stderr and resolves plain fn_/g_unk_ symbol names (and named globals) only.

Disassembly printed with -v is for discussion only. Never write it into
tracked files.
"""

from __future__ import annotations

import argparse
import bisect
import hashlib
import io
import json
import re
import struct
import subprocess
import sys
import threading
from array import array
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

from elftools.elf.constants import SH_FLAGS
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent / "recon"))
import hostenv  # noqa: E402
from image import BASE, R_AARCH64_RELATIVE, Image  # noqa: E402
from dread import global_names  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
NAME_RE = re.compile(r"fn_([0-9a-fA-F]{10})")   # any mention; symbol_address() decides what a definition is
_IDENT = re.compile(r"[A-Za-z_]\w*")


def symbol_address(symbol: str) -> int | None:
    """The original address a compiled function's (mangled) symbol names by itself, or None: `fn_<addr>` as a
    whole identifier of it (the function's own name, in any scope), or as the end of a whole tag identifier
    `<Tag>_fn_<addr>` in a template argument (UnkRefl_fn_<addr>, UnkClone_fn_<addr>: how the reflection and
    clone templates name the instantiation that is that function) or in a scope (`Unk_fn_<addr>::Unk_fn_<addr>()`,
    a class named for its constructor: the Phase 3 samples). Not taken: fn_<addr> inside a longer identifier
    (`fn_<addr>_helper`, `fn_<addr>0`, `Myfn_<addr>`), a free function whose own name is a tag
    (`Unk_fn_<addr>()`), and an identifier exactly fn_<addr> inside template arguments (`Invoke<&fn_<addr>>()`: a
    pointer to that function, not the function itself). An unmangled (extern "C") symbol counts only when it is exactly fn_<addr>. The
    identifier's length prefix decides where it starts and ends, so a name next to it (`UnkStruct_0x18` then
    `fn_<addr>`, mangled `14UnkStruct_0x1813fn_<addr>`) is apart."""
    hit = symbol_match(symbol)
    return None if hit is None else hit[0]


def symbol_match(symbol: str) -> tuple[int, bool] | None:
    """(address, tagged) of symbol_address: `tagged` is True when the address comes from a tag identifier
    (`<Tag>_fn_<addr>`) rather than from an identifier that is exactly fn_<addr> (tools/check.py holds the tree-wide
    rule for tags, tag_conflicts: one tag, one function). The identifiers are the mangled name's own
    (mangled_identifiers); one that is exactly fn_<addr> inside template arguments is not taken (`Invoke<&fn_<addr>>()`
    is not that function, and `Pair<&fn_<a>, UnkRefl_fn_<b>>` takes the tag), and a symbol whose identifiers cannot
    be read names no address."""
    if not symbol.startswith("_Z"):
        m = NAME_RE.fullmatch(symbol)
        return (int(m.group(1), 16), False) if m else None
    idents = mangled_identifiers(symbol)
    if idents is None:
        return None
    for start, end, in_args in idents:
        ident = symbol[start:end]
        m = NAME_RE.search(ident, max(0, len(ident) - 13))
        if m is None or m.end() != len(ident):
            continue
        if m.start() == 0:
            if not in_args:
                return int(m.group(1), 16), False
        elif ident[m.start() - 1] == "_" and _IDENT.fullmatch(ident) and start - len(str(end - start)) > 2:
            return int(m.group(1), 16), True
    return None


def mangled_identifiers(symbol: str) -> list[tuple[int, int, bool]] | None:
    """(start, end, inside template arguments) of each source name (`<length><identifier>`) of an Itanium-mangled
    symbol, in order, or None when the symbol cannot be read this far. A reader of the grammar's shape only: it
    follows what opens and closes with `E` (nested names, template arguments, argument packs, local names, function
    types, expressions, lambdas, literals) and skips what holds digits that are not a length (substitutions,
    template parameters, vector and array sizes, discriminators, literal values, thunk offsets)."""
    n, i, stack, out = len(symbol), 2, [], []
    if "." in symbol:   # a compiler's suffix (`.1`, `.cold`): no C++ identifier holds a dot
        n = symbol.index(".")

    def past(ch: str, at: int) -> int:
        k = symbol.find(ch, at)
        if k < 0:
            raise ValueError
        return k + 1
    try:
        if symbol.startswith(("TV", "TI", "TS", "TT", "GV", "GR", "TW", "TH"), 2):
            i = 4
        elif symbol.startswith(("Th", "Tv"), 2):
            i = past("_", 4)
            if symbol[3] == "v":
                i = past("_", i)
        while i < n:
            c = symbol[i]
            if c.isdigit():
                j = i
                while j < n and symbol[j].isdigit():
                    j += 1
                if stack and stack[-1] == "literal" and j < n and symbol[j] == "E":
                    i = j   # a literal's value, after its type
                    continue
                end = j + int(symbol[i:j])
                if end > n:
                    return None
                out.append((j, end, "I" in stack or "J" in stack))
                i = end
            elif c in "NIJFX":
                stack.append(c)
                i += 1
            elif c == "Z":
                stack.append("Z")
                i += 1
            elif c == "E":
                if not stack:
                    return None
                top = stack.pop()
                i += 1
                if top == "U":   # a lambda's discriminator: [<number>] _
                    i = past("_", i)
            elif c == "L":
                if symbol.startswith("L_Z", i) or symbol.startswith("LZ", i):
                    stack.append("L")
                    i += 3 if symbol[i + 1] == "_" else 2
                else:            # a literal: its type, read as any type, then its value (digits before E)
                    stack.append("literal")
                    i += 1
            elif c == "S":
                i = i + 2 if i + 1 < n and symbol[i + 1] in "tabsiod" else past("_", i)
            elif c == "T" or c == "A":
                i = past("_", i)
            elif c == "D":
                nxt = symbol[i + 1] if i + 1 < n else ""
                if nxt == "v":
                    i = past("_", i)
                elif nxt in ("t", "T"):
                    stack.append("X")
                    i += 2
                else:
                    i += 2
            elif c == "C" and i + 1 < n and (symbol[i + 1].isdigit() or symbol[i + 1] == "I"):
                i += 2
            elif c == "U":
                if symbol.startswith("Ut", i):
                    i = past("_", i)
                elif symbol.startswith("Ul", i):
                    stack.append("U")
                    i += 2
                else:
                    i += 1
            elif c == "_":   # a local name's discriminator: _<digit> or __<number>_
                i += 1
                if i < n and symbol[i] == "_":
                    i = past("_", i + 1)
                else:
                    while i < n and symbol[i].isdigit():
                        i += 1
            else:
                i += 1
    except (ValueError, IndexError):
        return None
    return out
# A symbol that *is* an original function or global (optionally namespaced: callee::, folded::,
# noret::, base::), as opposed to one that merely mentions an address (Unk_fn_<addr>::...).
# unk_<addr> is the older spelling of g_unk_<addr>.
TARGET_RE = re.compile(r"^(?:\w+::)*(?:fn|g_unk|unk)_([0-9a-f]{10})$")


def name_address(name: str) -> int | None:
    """The original address a name spells by itself: fn_/g_unk_/unk_<addr> in any namespace (TARGET_RE), or a
    global data/global_names.csv names (tools/dread/global_names.py). `name` is demangled, parameters left out."""
    m = TARGET_RE.match(name)
    return int(m.group(1), 16) if m else global_names.address(name)


QUALIFIERS = re.compile(r"(\s*(const|volatile|&&|&))+$")

# relocation type -> bits of the instruction that are *kept* when comparing
MASKS = {
    275: 0x9F00001F,                 # ADR_PREL_PG_HI21 (ADRP)
    276: 0x9F00001F,                 # ADR_PREL_PG_HI21_NC
    277: ~(0xFFF << 10) & 0xFFFFFFFF,  # ADD_ABS_LO12_NC
    278: ~(0xFFF << 10) & 0xFFFFFFFF,  # LDST8_ABS_LO12_NC
    284: ~(0xFFF << 10) & 0xFFFFFFFF,  # LDST16
    285: ~(0xFFF << 10) & 0xFFFFFFFF,  # LDST32
    286: ~(0xFFF << 10) & 0xFFFFFFFF,  # LDST64
    299: ~(0xFFF << 10) & 0xFFFFFFFF,  # LDST128
    282: 0xFC000000,                 # JUMP26
    283: 0xFC000000,                 # CALL26
    280: ~(0x7FFFF << 5) & 0xFFFFFFFF,  # CONDBR19
    279: ~(0x3FFF << 5) & 0xFFFFFFFF,   # TSTBR14
    311: 0x9F00001F,                 # ADR_GOT_PAGE
    312: ~(0xFFF << 10) & 0xFFFFFFFF,  # LD64_GOT_LO12_NC
}

ADRP_TYPES = {275, 276}
LO12_SCALE = {277: 0, 278: 0, 284: 1, 285: 2, 286: 3, 299: 4}  # imm12 is in units of the access size
JUMP26, CALL26, TSTBR14, CONDBR19, GOT_PAGE, GOT_LO12 = 282, 283, 279, 280, 311, 312


@dataclass(frozen=True)
class ObjReloc:
    """One relocation inside a function of our object."""
    type: int
    symbol: str   # the referenced symbol; for a section-relative reference, the named symbol that
                  # covers the target in that section, else the section's name (section=True)
    addend: int   # relative to `symbol`
    section: bool = False
    # For a section-relative reference into .rodata.str* (one-byte characters) or .rodata.cst*: the
    # bytes it points at in our object (a string with its terminator; a constant up to the end of
    # its entry), which check_relocs compares with the original's. None for every other reference.
    data: bytes | None = None
    # The binding of a named symbol in our object: "local", "global", "weak", or "undefined" when the object
    # only refers to it; "" for a section-relative reference (and in hand-made test relocations).
    bind: str = ""
    # The kind of memory the target lies in when our object defines it (section_kind): "rodata", "relro", "data",
    # "bss" or "text"; "" when the object only refers to it (and in hand-made test relocations). check_relocs holds
    # the original's target to the same kind (review of 2026-12-08, R2-14).
    home: str = ""
    # `data` for a reference to a 32-bit string literal (.rodata.str* with four-byte characters), its terminator
    # included. Kept apart: tools/equiv_test.py's digest takes `data` in, so every proof of a function with such a
    # reference would go stale.
    wide: bytes | None = None


@dataclass(frozen=True)
class ObjData:
    """A read-only byte range of our object that a function refers to (read_object): a jump table, a lookup
    table, a constant object, a table of pointers. Strings and constant-pool entries are not listed: ObjReloc.data
    holds them. `via` is how the function reaches it: (offset of the function's relocation,) or, for a range a
    listed range's relocation points into, (that range's index in ObjFunction.rodata, offset in it)."""
    via: tuple[int, ...]
    data: bytes
    relocs: dict[int, ObjReloc]  # offset within data -> relocation
    # How many sections of the object hold a relocation that points into the range (a function's code under
    # -ffunction-sections, a table of pointers): 1 for a table only its function reaches. check_relocs requires it of
    # a switch's value lookup table (value_table). Not part of tools/equiv_test.py's digest, which takes via, data and
    # relocs by name; 0 where nobody counted (a hand-made range).
    users: int = 0


@dataclass
class ObjFunction:
    symbol: str
    code: bytes
    relocs: dict[int, ObjReloc]  # offset within the function -> relocation
    rodata: tuple[ObjData, ...] = ()  # the read-only data it refers to, in a fixed order (read_object)
    section: str = ""  # the name of the section holding its code (.text.<symbol> with -ffunction-sections)
    # The function-local statics and guards (`_ZZ...`, `_ZGV...`) our object defines that its relocations name, each
    # once, in the order of the first relocation naming it: ((symbol, ObjStatic), ...). tools/equiv_test.py's digest
    # takes their initial bytes in (format "a3", review of 2026-12-08, R2-16), so a changed initial value makes a
    # verdict stale.
    statics: tuple = ()
    layout: ObjLayout | None = None   # its object's, shared by every function of the object (read_object)


@dataclass
class ObjLayout:
    """Where our object keeps its data, for the references no relocation shows whole (tools/dread/shared_page.py and
    tools/dread/own_copies.py): `places`, each named object of its writable sections -> (section, offset, size);
    `tables`, each virtual table, construction table and VTT it defines (`_ZTV`, `_ZTC`, `_ZTT`), as ObjStatic."""
    places: dict[str, tuple[int, int, int]] = field(default_factory=dict)
    tables: dict[str, ObjStatic] = field(default_factory=dict)


@dataclass
class FunctionResult:
    symbol: str
    address: int
    orig_size: int
    our_size: int
    diff_insns: list[int] = field(default_factory=list)  # indices of differing instructions
    relocs: dict[int, ObjReloc] = field(default_factory=dict)
    rodata: tuple[ObjData, ...] = ()  # ObjFunction.rodata: what check_relocs reads a jump table from
    section: str = ""                 # ObjFunction.section: which read-only section is the function's own
    layout: ObjLayout | None = None   # ObjFunction.layout
    # Relocations naming a target other than the original's; filled by diff_functions(strict=True)
    # on functions whose bytes match (check_relocs), empty otherwise.
    reloc_mismatches: list[RelocMismatch] = field(default_factory=list)

    @property
    def bytes_match(self) -> bool:
        """Byte-identical with the relocated fields masked, whatever the relocations name."""
        return self.orig_size == self.our_size and not self.diff_insns

    @property
    def matching(self) -> bool:
        """bytes_match, and (strict mode) every checked relocation names the original's target."""
        return self.bytes_match and not self.reloc_mismatches

    @property
    def score(self) -> float:
        n = max(self.orig_size, self.our_size) // 4
        same = min(self.orig_size, self.our_size) // 4 - len(self.diff_insns)
        return same / n if n else 0.0


@dataclass
class RelocMismatch:
    offset: int           # of the instruction within the function
    kind: str             # call26, jump26, adrp+lo12, adrp (page only), lo12 (low bits only), got, *-plt/-import
    symbol: str           # as named in our object
    addend: int
    expected: int | None  # what our symbol+addend resolves to (None when only a name is known)
    actual: int | None    # what the original encodes (None when it names an import instead)
    actual_name: str | None = None  # the import the original's PLT stub or GOT slot names
    detail: str | None = None       # string/const: `ours -> original theirs`, both as short excerpts


@dataclass
class RelocReport:
    checked: Counter = field(default_factory=Counter)    # kind -> count
    unchecked: Counter = field(default_factory=Counter)  # kind -> count
    mismatches: list[RelocMismatch] = field(default_factory=list)
    # (symbol, use) of each relocation counted as unchecked "unresolved"; use is call, jump, got or address
    unresolved: list[tuple[str, str]] = field(default_factory=list)
    # (symbol, use, original address) of each unresolved reference to a guard variable or a function-local static
    # of an inline function (inline_static) whose address the original encodes: still counted as unresolved here;
    # check.py verifies them across every function that names them (tools/dread/inline_statics.py)
    statics: list[tuple[str, str, int]] = field(default_factory=list)
    # (offset, symbol, use, original address) of each unresolved reference to a function-local static or guard
    # that belongs to our object alone (local_static): still counted as unresolved here; check.py compares it with
    # the address the static's own function encodes, when that function matches (tools/dread/inline_statics.py).
    # A page load's later low halves are among them only by tools/dread/shared_page.py's rule, and so is a static no
    # relocation of the function names though one names its guard: use `formed`, the offset an instruction that forms
    # the static's address from another's, never counted as unresolved
    owned: list[tuple[int, str, str, int]] = field(default_factory=list)
    # (slot, what the original's cell holds: an address or an import's name) of each GOT reference read through a
    # cell inside the GOT, for tools/name_check.py --strict (one target, one slot)
    got_slots: list[tuple[int, int | str]] = field(default_factory=list)
    # (section symbol, kind) of each section-relative reference counted as unchecked `section` or `string`, so that
    # check.py can tell the function's own .rodata (a jump or lookup table) from other data when it sorts what a
    # raised relocation ceiling allows (tools/dread/reloc_ceiling.py, classify)
    sections: list[tuple[str, str]] = field(default_factory=list)
    # The page relocation's offset -> its low half's offset, for every page and low half check_relocs read as one
    # address; and the offsets of the relocations it counted as checked or as unresolved (a pair under its page's
    # offset). One function's report only (not merged): check.py's exit registrations need to know that the very pair
    # they traced is the one compared, or the one left unresolved (tools/dread/exit_registrations.py).
    pairs: dict[int, int] = field(default_factory=dict)
    checked_at: set[int] = field(default_factory=set)
    unresolved_at: set[int] = field(default_factory=set)
    # (offset, symbol, addend, use, the original's address) of each reference counted as unresolved whose address the
    # original encodes, for tools/dread/own_copies.py
    open: list[tuple[int, str, int, str, int]] = field(default_factory=list)
    # (page offset, why) of each section reference left unchecked that check_relocs tried as a switch's value lookup
    # table and could not verify (value_table_why, compare_value_table): `asmdiff.py -v` and check.py's UNCHECKED
    # line print them, addresses and words only
    notes: list[tuple[int, str]] = field(default_factory=list)

    def merge(self, other: RelocReport) -> None:
        self.checked.update(other.checked)
        self.unchecked.update(other.unchecked)
        self.mismatches.extend(other.mismatches)
        self.unresolved.extend(other.unresolved)
        self.statics.extend(other.statics)
        self.owned.extend(other.owned)
        self.got_slots.extend(other.got_slots)
        self.sections.extend(other.sections)


class Original:
    def __init__(self, version: str, module: str = "main"):
        self.version, self.module = version, module  # (gen_lift.lift_all's spawned workers rebuild it)
        self.img = Image(ROOT / "orig" / version / "exefs" / module)
        fdes = json.loads((ROOT / "build" / "recon" / version / f"{module}_eh_functions.json").read_text())
        self.sizes = {int(a, 16): n for a, n in fdes}
        self.dynsym = {s["name"]: s for s in self.img.symbols if s["name"]}

    def digest(self) -> str:
        """sha256 of what this has loaded, as loaded: the module's image and the layout read with it (its segments,
        the end of .bss, the dynamic section, the symbol table's size), its functions' sizes, and the GOT's bounds once
        got_bounds has read them (tools/check.py's diff key, which reads no file again)."""
        mod = self.img.mod
        h = hashlib.sha256(self.img.data)
        h.update(json.dumps([self.version, self.module,
                             [[s.name, s.mem_offset, s.size] for s in (mod.text, mod.rodata, mod.data)], mod.bss_end,
                             mod.mod0, mod.dynamic, list(mod.eh_frame_hdr), sorted(mod.dyn.items()), mod.dynsym_size,
                             sorted(self.sizes.items()), getattr(self, "_got", None)]).encode())
        return h.hexdigest()

    def function(self, address: int) -> bytes:
        size = self.sizes[address]
        off = address - BASE
        return self.img.data[off:off + size]

    def data_at(self, address: int, size: int) -> bytes | None:
        """`size` bytes of the module's image at an absolute address, None outside it."""
        off = address - BASE
        if off < 0 or off + size > len(self.img.data):
            return None
        return self.img.data[off:off + size]

    def region(self, address: int, size: int = 1) -> str | None:
        """Which part of the module `size` bytes at an absolute address lie in: "text", "rodata", "data" (the
        writable segment's initialized part) or "bss" (its zero-filled rest); None outside them or across two."""
        mod = self.img.mod
        data_end = mod.data.mem_offset + mod.data.size
        parts = (("text", mod.text.mem_offset, mod.text.mem_offset + mod.text.size),
                 ("rodata", mod.rodata.mem_offset, mod.rodata.mem_offset + mod.rodata.size),
                 ("data", mod.data.mem_offset, data_end), ("bss", data_end, mod.bss_end))
        off = address - BASE
        return next((name for name, lo, hi in parts if lo <= off and off + size <= hi), None)

    def got_bounds(self) -> tuple[int, int]:
        """[start, end) of the module's .got, as data/got_bounds.csv records it for this version and module.

        The dynamic section gives where it starts and a run of relocated 8-byte cells from there (got_range_of: .got
        follows .got.plt); the run goes on into the writable data after it. `end` is one cell past the last cell of
        that run the module's code loads as a slot (`adrp` + 64-bit `ldr`), derived once from the dump and recorded;
        every cell before it is loaded so, none after it (2.1.0: 68,946 slots, then 2,760 cells of data no code
        loads). A record whose start or run differs from the dynamic section's, or none, stops the run: a GOT
        reference could not be held to the GOT (review of 2026-12-08, R2-14)."""
        if not hasattr(self, "_got"):
            derived = got_range_of(self.img)
            recorded = read_got_bounds().get((self.version, self.module))
            if recorded is None:
                raise SystemExit(f"data/got_bounds.csv has no row for {self.version} {self.module}: the dynamic section "
                                 f"gives {derived[0]:#x}-{derived[1]:#x}; record the start, the end of the cells the "
                                 "code loads as slots, and the run's end")
            start, end, run_end = recorded
            if (start, run_end) != derived or not start < end <= run_end:
                raise SystemExit(f"data/got_bounds.csv records {start:#x}-{end:#x} (run to {run_end:#x}) for "
                                 f"{self.version} {self.module}; the dynamic section gives {derived[0]:#x}-{derived[1]:#x}")
            self._got = (start, end)
        return self._got

    def in_got(self, address: int) -> bool:
        lo, hi = self.got_bounds()
        return lo <= address < hi

    def got_cell(self, slot: int) -> tuple[int | None, str | None]:
        """got_slot(slot) for a cell inside the module's .got (got_bounds), (None, None) for any other address: what
        check_relocs reads a GOT reference through. A pointer variable elsewhere holds the same address as a slot,
        and only where the cell lies tells them apart (review of 2026-12-08, R2-14)."""
        if not self.in_got(slot):
            return None, None
        return self.got_slot(slot)

    def got_slot(self, slot: int) -> tuple[int | None, str | None]:
        """(target address, import name) of the relocated 8-byte cell at absolute address `slot`, wherever it lies
        (a GOT slot, a vtable's entry, a pointer variable; got_cell answers for the GOT alone).

        A RELATIVE relocation gives the address; GLOB_DAT/JUMP_SLOT/ABS64 give the symbol's
        name and, when the module defines it, its address too. (None, None) for an unknown slot.
        """
        r = self.img.relocs.get(slot - BASE)
        if r is None:
            return None, None
        if r.type == R_AARCH64_RELATIVE:
            return BASE + r.addend, None
        if r.sym:
            s = self.dynsym.get(r.sym)
            defined = s is not None and s["shndx"] != 0 and s["value"] != 0
            return (BASE + s["value"] + r.addend if defined else None), r.sym
        return None, None

    def references_into(self, lo: int, hi: int, own: tuple[int, int] = (0, 0)) -> list[int]:
        """The addresses reaches_into finds, without the reasons."""
        return [address for address, _why in self.reaches_into(lo, hi, own)]

    def reaches_into(self, lo: int, hi: int, own: tuple[int, int] = (0, 0)) -> list[tuple[int, str]]:
        """Reach.reaches_into over the module: what outside `own` forms or holds an address in [lo, hi), and why (a
        value table's third condition, compare_value_table). The index is built on first use, once per Original
        (check.py shares one across its worker threads)."""
        with _REACH_LOCK:
            if getattr(self, "_reach", None) is None:
                mod = self.img.mod
                text = self.img.data[mod.text.mem_offset:mod.text.mem_offset + mod.text.size]
                functions = sorted((a, a + n) for a, n in self.sizes.items())
                cells = []
                for off, r in self.img.relocs.items():
                    if r.type == R_AARCH64_RELATIVE:
                        cells.append((BASE + r.addend, BASE + off))
                    elif r.sym:
                        target, _name = self.got_slot(BASE + off)
                        if target is not None:
                            cells.append((target, BASE + off))
                self._reach = Reach(text, BASE + mod.text.mem_offset, functions, sorted(cells),
                                    lambda a, n: self.data_at(a, n) if self.region(a, n) == "rodata" else None)
        return self._reach.reaches_into(lo, hi, own)

    def plt_import(self, address: int) -> str | None:
        """The import a PLT stub at `address` jumps through (adrp x16; ldr x17, [x16, #lo12]), else None."""
        off = address - BASE
        if address in self.sizes or not self.img.in_text(off) or off + 8 > len(self.img.data):
            return None
        adrp, ldr = self.img.u32(off), self.img.u32(off + 4)
        if adrp & 0x9F00001F != 0x90000010 or ldr & 0xFFC003FF != 0xF9400211:
            return None
        slot = adrp_target(adrp, address) + ((ldr >> 10) & 0xFFF) * 8
        _, name = self.got_slot(slot)
        return name


# Original.reaches_into builds its index once (a module-wide lock: no lock to pickle)
_REACH_LOCK = threading.Lock()

GOT_BOUNDS = ROOT / "data" / "got_bounds.csv"


def read_got_bounds() -> dict[tuple[str, str], tuple[int, int, int]]:
    """data/got_bounds.csv: (version, module) -> (start, end, run_end) of the module's .got (Original.got_bounds;
    addresses only)."""
    import csv
    out = {}
    if GOT_BOUNDS.is_file():
        with GOT_BOUNDS.open(encoding="utf-8", newline="") as fh:
            for row in csv.DictReader(fh):
                out[(row["version"], row["module"])] = tuple(int(row[k], 16) for k in ("start", "end", "run_end"))
    return out


def got_range_of(img) -> tuple[int, int]:
    """[start, end) of a module's .got from its dynamic section: it follows .got.plt (DT_PLTGOT; three reserved
    cells and one per PLT relocation, DT_PLTRELSZ / 24) and is a run of relocated 8-byte cells."""
    start = img.mod.dyn[3] + 8 * (3 + img.mod.dyn[2] // 24)
    end = start
    while end in img.relocs:
        end += 8
    return BASE + start, BASE + end


def _sext(value: int, bits: int) -> int:
    return value - (1 << bits) if value & (1 << (bits - 1)) else value


def adrp_target(insn: int, pc: int) -> int:
    """The page an ADRP at pc computes."""
    imm = ((insn >> 5) & 0x7FFFF) << 2 | (insn >> 29) & 3
    return (pc & ~0xFFF) + (_sext(imm, 21) << 12)


def branch_target(insn: int, pc: int) -> int:
    """The target of a B/BL at pc."""
    return pc + _sext(insn & 0x3FFFFFF, 26) * 4


def lo12_field(insn: int, rtype: int) -> int:
    """The low 12 bits of the address an ADD/LDST lo12 instruction encodes."""
    return ((insn >> 10) & 0xFFF) << LO12_SCALE.get(rtype, 3)


def read_object(path: Path, statics: dict[str, "ObjStatic"] | None = None, data: bytes | None = None
                ) -> list[ObjFunction]:
    """Every defined function in an ELF object, with its code and relocations. With `statics` (a dict), also every
    function-local static and guard the object defines (`_ZZ...`, `_ZGV...`), by symbol (ObjStatic). With `data`, the
    object is those bytes (read once by a caller that digests them: tools/check.py's diff_chunk), not the file's."""
    out = []
    with (io.BytesIO(data) if data is not None else path.open("rb")) as f:
        elf = ELFFile(f)
        symtab = elf.get_section_by_name(".symtab")
        syms = list(symtab.iter_symbols())
        # Named symbols per section, to turn a section-relative reference (how the assembler
        # writes a reference to a local symbol) back into symbol + addend. `$x`/`$d` are the
        # AArch64 mapping symbols.
        in_section: dict[int, list[tuple[int, int, str]]] = {}
        for s in syms:
            if (s.name and not s.name.startswith("$") and s["st_info"]["type"] != "STT_SECTION"
                    and isinstance(s["st_shndx"], int)):
                in_section.setdefault(s["st_shndx"], []).append((s["st_value"], s["st_size"], s.name))
        for v in in_section.values():
            v.sort()

        blobs: dict[int, bytes] = {}

        def section_bytes(shndx: int) -> bytes:
            if shndx not in blobs:
                blobs[shndx] = elf.get_section(shndx).data()
            return blobs[shndx]

        def wide_at(shndx: int, addend: int) -> bytes | None:
            """ObjReloc.wide for a reference to `addend` in section `shndx`."""
            sec = elf.get_section(shndx)
            if not sec.name.startswith(".rodata.str") or sec["sh_entsize"] != 4 or addend < 0 or addend % 4:
                return None
            blob = section_bytes(shndx)
            end = next((o for o in range(addend, len(blob) - 3, 4) if blob[o:o + 4] == bytes(4)), None)
            return None if end is None else blob[addend:end + 4]

        def pointed_at(shndx: int, addend: int) -> bytes | None:
            """ObjReloc.data for a reference to `addend` in section `shndx`."""
            sec = elf.get_section(shndx)
            ent = sec["sh_entsize"]
            string = sec.name.startswith(".rodata.str") and ent == 1
            if not string and not (sec.name.startswith(".rodata.cst") and ent):
                return None
            blob = section_bytes(shndx)
            if not 0 <= addend < len(blob):
                return None
            if string:
                end = blob.find(b"\0", addend)
                return blob[addend:end + 1] if end >= 0 else None
            return blob[addend:(addend // ent + 1) * ent]

        def describe(r) -> ObjReloc:
            s = syms[r["r_info_sym"]]
            addend = r["r_addend"]
            shndx = s["st_shndx"]
            home = section_kind(elf.get_section(shndx)) if isinstance(shndx, int) and 0 < shndx < elf.num_sections() \
                else ""
            if s["st_info"]["type"] != "STT_SECTION":
                bind = ("undefined" if shndx == "SHN_UNDEF" else
                        {"STB_LOCAL": "local", "STB_GLOBAL": "global", "STB_WEAK": "weak"}.get(s["st_info"]["bind"], ""))
                return ObjReloc(r["r_info_type"], s.name, addend, bind=bind, home=home)
            for value, size, name in reversed(in_section.get(shndx, [])):
                if value <= addend < value + max(size, 1):
                    return ObjReloc(r["r_info_type"], name, addend - value, home=home)
            return ObjReloc(r["r_info_type"], elf.get_section(shndx).name, addend, section=True,
                            data=pointed_at(shndx, addend), home=home, wide=wide_at(shndx, addend))

        def placed(r) -> tuple[int, int] | None:
            """(section index, offset) a relocation points at in this object, None for an undefined symbol."""
            s = syms[r["r_info_sym"]]
            shndx = s["st_shndx"]
            if not isinstance(shndx, int) or not 0 < shndx < elf.num_sections():
                return None
            base = 0 if s["st_info"]["type"] == "STT_SECTION" else s["st_value"]
            return shndx, base + r["r_addend"]

        relocs_by_section: dict[int, dict[int, ObjReloc]] = {}
        targets_by_section: dict[int, dict[int, tuple[int, int]]] = {}   # where each relocation points
        anchors: dict[int, set[int]] = {}   # section -> every offset in it a relocation of the object points at
        for sec in elf.iter_sections():
            if isinstance(sec, RelocationSection):
                target = sec["sh_info"]
                for r in sec.iter_relocations():
                    relocs_by_section.setdefault(target, {})[r["r_offset"]] = describe(r)
                    at = placed(r)
                    if at is not None:
                        targets_by_section.setdefault(target, {})[r["r_offset"]] = at
                        anchors.setdefault(at[0], set()).add(at[1])
        starts = {k: sorted(anchor) for k, anchor in anchors.items()}
        # section -> (offset in it, section whose relocation points there)
        pointing: dict[int, list[tuple[int, int]]] = {}
        for source, targets in targets_by_section.items():
            for shndx, off in targets.values():
                pointing.setdefault(shndx, []).append((off, source))

        def read_only(shndx: int) -> bool:
            """Allocated data no instruction executes and no store changes: .rodata*, .data.rel.ro* (written only
            by the loader's relocations). Strings and constant-pool entries are left to ObjReloc.data."""
            sec = elf.get_section(shndx)
            flags = sec["sh_flags"]
            if not flags & SH_FLAGS.SHF_ALLOC or flags & SH_FLAGS.SHF_EXECINSTR or sec["sh_type"] == "SHT_NOBITS":
                return False
            if sec.name.startswith((".rodata.str", ".rodata.cst")) and sec["sh_entsize"]:
                return False
            return not flags & SH_FLAGS.SHF_WRITE or sec.name.startswith(".data.rel.ro")

        def extent(shndx: int, off: int) -> tuple[int, int]:
            """The bytes of the object at `off` in section `shndx`: the named symbol that covers it, whole (its
            st_size); else from `off` to the next place that starts something else: a named symbol, another
            offset a relocation of the object points at (a jump table's own label is one), or the section's end."""
            size = elf.get_section(shndx)["sh_size"]
            ends = [size]
            for value, n, _ in in_section.get(shndx, []):
                if n and value <= off < value + n:
                    return value, value + n
                if value > off:
                    ends.append(value)
                    break
            nxt = next((x for x in starts.get(shndx, []) if x > off), None)
            if nxt is not None:
                ends.append(nxt)
            return off, max(off, min(ends))

        def rodata_of(sec_index: int, start: int, size: int) -> tuple[ObjData, ...]:
            """ObjFunction.rodata: the read-only ranges the function's relocations point into (by offset), then
            those their own relocations point into, breadth first, each range once."""
            todo = [((o - start,), at) for o, at in sorted(targets_by_section.get(sec_index, {}).items())
                    if start <= o < start + size and read_only(at[0])]
            found: list[ObjData] = []
            seen: set[tuple[int, int]] = set()
            while todo:
                via, (shndx, off) = todo.pop(0)
                lo, hi = extent(shndx, off)
                if (shndx, lo) in seen:
                    continue
                seen.add((shndx, lo))
                if shndx not in blobs:
                    blobs[shndx] = elf.get_section(shndx).data()
                inner = {o - lo: r for o, r in sorted(relocs_by_section.get(shndx, {}).items()) if lo <= o < hi}
                users = len({source for off, source in pointing.get(shndx, ()) if lo <= off < hi and source != shndx})
                found.append(ObjData(via, blobs[shndx][lo:hi], inner, users))
                todo += [((len(found) - 1, o - lo), at) for o, at in sorted(targets_by_section.get(shndx, {}).items())
                         if lo <= o < hi and read_only(at[0])]
            return tuple(found)

        own: dict[str, ObjStatic] = {}
        layout = ObjLayout()
        for sym in syms:
            shndx = sym["st_shndx"]
            if sym["st_info"]["type"] != "STT_OBJECT" or not isinstance(shndx, int):
                continue
            sec = elf.get_section(shndx)
            start, size = sym["st_value"], sym["st_size"]
            kind = section_kind(sec)
            if kind in ("data", "bss"):
                layout.places[sym.name] = (shndx, start, size)
            if not sym.name.startswith(("_ZZ", "_ZGV", *TABLES)):
                continue
            if sec["sh_type"] == "SHT_NOBITS":
                data = bytes(size)
            else:
                if shndx not in blobs:
                    blobs[shndx] = sec.data()
                data = blobs[shndx][start:start + size]
            rel = {o - start: r for o, r in relocs_by_section.get(shndx, {}).items() if start <= o < start + size}
            (layout.tables if sym.name.startswith(TABLES) else own)[sym.name] = ObjStatic(kind, data, rel)
        if statics is not None:
            statics.update(own)
        for sym in syms:
            if sym["st_info"]["type"] != "STT_FUNC" or sym["st_shndx"] in ("SHN_UNDEF", "SHN_ABS"):
                continue
            sec = elf.get_section(sym["st_shndx"])
            start, size = sym["st_value"], sym["st_size"]
            code = sec.data()[start:start + size]
            rel = {o - start: r for o, r in relocs_by_section.get(sym["st_shndx"], {}).items()
                   if start <= o < start + size}
            named = dict.fromkeys(r.symbol for _, r in sorted(rel.items()) if not r.section and r.symbol in own)
            out.append(ObjFunction(sym.name, code, rel, rodata_of(sym["st_shndx"], start, size), sec.name,
                                   tuple((s, own[s]) for s in named), layout))
    return out


@dataclass(frozen=True)
class ObjStatic:
    """A function-local static or guard our object defines (read_object's `statics`): the kind of memory it is in
    (section_kind), its initial bytes (zeros for .bss) and the relocations that fill fields of it (offset in it ->
    relocation). check.py compares it with the original's object at the address the functions encode (R2-16)."""
    kind: str
    data: bytes
    relocs: dict[int, ObjReloc]


TABLES = ("_ZTV", "_ZTC", "_ZTT")   # ObjLayout.tables


def section_kind(sec) -> str:
    """The kind of memory an object's section is, for comparison with the part Original.region names: "text" (code),
    "rodata" (read-only data without relocations: strings, constants), "relro" (.data.rel.ro*), "data" (other
    initialized data the program may write) or "bss" (zero-filled); "" for a section the program does not load."""
    flags = sec["sh_flags"]
    if not flags & SH_FLAGS.SHF_ALLOC:
        return ""
    if flags & SH_FLAGS.SHF_EXECINSTR:
        return "text"
    if not flags & SH_FLAGS.SHF_WRITE:
        return "rodata"
    if sec.name.startswith(".data.rel.ro"):
        return "relro"
    return "bss" if sec["sh_type"] == "SHT_NOBITS" else "data"


# Which of the original's parts (Original.region) may hold an object of ours of each kind (section_kind). The module's
# segment map tells only its read-only segment ("rodata", which holds no relocation at all) from its writable
# segment, whose initialized part ("data") holds .data.rel.ro, .got, .init_array and .data alike, and whose rest is
# zero-filled ("bss"). So: read-only data with the read-only segment; .data.rel.ro (it is relocated) and other
# initialized data with the writable segment's initialized part; zero-filled with its zero-filled rest.
REGIONS = {"rodata": ("rodata",), "relro": ("data",), "data": ("data",), "bss": ("bss",), "text": ("text",)}


def compare_static(static: ObjStatic, original: "Original", address: int, resolve) -> str | None:
    """None when the original's object at `address` agrees with our static: it lies in the same kind of memory
    (REGIONS), its bytes are ours outside relocated fields, and each relocated field of ours names, through
    resolve(symbol), the address the original's cell holds (by the module's own relocation of that cell). Otherwise
    why not, in words (review of 2026-12-08, R2-16). A field whose symbol does not resolve is a difference too: its
    initial value cannot be shown to be the original's."""
    size = max(len(static.data), 1)
    region = original.region(address, size)
    if region not in REGIONS.get(static.kind, ()):
        return f"ours is in {static.kind or 'unloaded memory'}, the original's in {region or 'no one part of the module'}"
    theirs = bytes(size) if region == "bss" else original.data_at(address, size)
    if theirs is None:
        return "the original's bytes are outside the image"
    covered: set[int] = set()
    for off, r in sorted(static.relocs.items()):
        width = 8 if r.type in (257, 1027) else 4 if r.type in (258, 261) else 0   # ABS64/RELATIVE, ABS32/PREL32
        if width != 8:
            return f"a field at +{off:#x} is filled by a relocation of type {r.type}, which this does not compare"
        covered.update(range(off, off + 8))
        target = None if r.section else resolve(r.symbol)
        cell = original.got_slot(address + off)
        if target is None:
            return f"the field at +{off:#x} names {r.symbol}, whose address nothing gives"
        if cell[0] != target + r.addend:
            got = "nothing" if cell[0] is None else f"{cell[0]:#x}"
            return f"the field at +{off:#x} names {target + r.addend:#x}, the original's holds {got}"
    for i in range(len(static.data)):
        if i not in covered and static.data[i] != theirs[i]:
            return (f"the initial bytes differ at +{i:#x}: ours {static.data[i:i + 8].hex()}, "
                    f"the original's {theirs[i:i + 8].hex()}")
    return None


def object_functions(path: Path) -> list[tuple[str, bytes, dict[int, int]]]:
    """(symbol, code bytes, {offset: reloc type}) for each defined function in an ELF object."""
    return [(f.symbol, f.code, {o: r.type for o, r in f.relocs.items()}) for f in read_object(path)]


def strip_params(demangled: str) -> str:
    """Drop a trailing parameter list and qualifiers: 'a::b(int) const' -> 'a::b'.

    Unlike demangle(strip=True) it leaves names that only contain parentheses alone, so a
    function-local static 'f()::s' is not mistaken for 'f'.
    """
    name = QUALIFIERS.sub("", demangled)
    if not name.endswith(")"):
        return demangled
    depth = 0
    for i in range(len(name) - 1, -1, -1):
        depth += {")": 1, "(": -1}.get(name[i], 0)
        if depth == 0:
            return name[:i]
    return demangled


def own_last_name(demangled: str) -> str:
    """A function's own last name from its demangled name: its parameters dropped (strip_params), then what follows
    the last `::` outside template arguments, parameter lists and lambda braces ('a::fn_X(int)' -> 'fn_X';
    'fn_X()::{lambda()#1}::operator()()' -> 'operator()'; 'fn_X::foo()' -> 'foo')."""
    name = strip_params(demangled)
    depth = 0
    for i in range(len(name) - 1, 0, -1):
        c = name[i]
        depth += 1 if c in ">)}" else -1 if c in "<({" else 0
        if depth == 0 and name[i - 1:i + 1] == "::":
            return name[i + 1:]
    return name


def tagged_by_name(symbol: str, demangled: str, reference: bool = False) -> tuple[int, bool] | None:
    """symbol_match, with `tagged` also True when the address comes from an identifier that is exactly fn_<addr>
    but is not the function's own last name (own_last_name): a scope (`fn_<addr>::foo()`), or a lambda or local
    class inside fn_<addr>. Only a function whose own last name is fn_<addr> reaches its address untagged (the
    tree-wide rule, tools/check.py tag_conflicts).

    `reference`: the symbol is only named by a relocation. Then an fn_<addr> that is a template argument's value
    (`UnkMapIter<120u, &fn_<addr>(void*)>::Advance()`, a pointer to that function) is no tag: nothing resolves a
    reference through it (check.py's resolver maps a referenced symbol by its name, never by symbol_match), and the
    function it names is fn_<addr> itself. symbol_match itself no longer takes an fn_<addr> inside template
    arguments, so such a symbol, defined or referenced, reaches no address at all; the test on `demangled` below
    stays for a name the two readings split differently."""
    hit = symbol_match(symbol)
    if hit is None or hit[1]:
        return hit
    name = f"fn_{hit[0]:010x}"
    if own_last_name(demangled).lower() == name:
        return hit[0], False
    if reference:
        at = demangled.lower().find(name)
        depth = sum(1 if c == "<" else -1 if c == ">" else 0 for c in demangled[:max(at, 0)])
        if at >= 0 and depth > 0:
            return None
    return hit[0], True


_CXXFILT: str | None = None


def cxxfilt() -> str:
    """llvm-cxxfilt's path (hostenv.cxxfilt), looked up once."""
    global _CXXFILT
    if _CXXFILT is None:
        _CXXFILT = hostenv.cxxfilt()
    return _CXXFILT


def demangle(names: list[str], strip: bool = True) -> dict[str, str]:
    """Symbol -> demangled name, through one llvm-cxxfilt subprocess for the whole batch; `strip`
    cuts at the first '(' (the qualified function name). Raises OSError when llvm-cxxfilt is missing."""
    names = [n for n in names if n]
    if not names:
        return {}
    out = subprocess.run([cxxfilt()], input="\n".join(names), capture_output=True, text=True,
                         check=True).stdout.splitlines()
    return {n: o.split("(")[0] if strip else o for n, o in zip(names, out)}


def target_resolver(full_names: dict[str, str], defined: dict[str, int], fallback=None):
    """resolve(symbol) -> the original address a relocation's symbol stands for, or None.

    In order: a function the object itself defines (`defined`: symbol -> the address its diff
    used, so a call into the same object checks against that function), the symbol's demangled
    name (`full_names`, else the symbol itself) with its parameter list stripped when it is
    fn_<addr>/g_unk_<addr>/unk_<addr> in any namespace (TARGET_RE) or a global data/global_names.csv
    names (name_address), then fallback(name) on that stripped name (check.py: a name unique in
    data/functions/).
    """
    def resolve(sym: str) -> int | None:
        if sym in defined:
            return defined[sym]
        name = strip_params(full_names.get(sym, sym))
        hit = name_address(name)
        if hit is not None:
            return hit
        return fallback(name) if fallback else None
    return resolve


def object_resolver(functions: list[ObjFunction], results: list[FunctionResult], fallback=None):
    """target_resolver for one object: its relocation symbols demangled in a single llvm-cxxfilt
    call, its diffed functions as the defined set. Raises OSError without llvm-cxxfilt."""
    symbols = sorted({r.symbol for f in functions for r in f.relocs.values() if not r.section})
    return target_resolver(demangle(symbols, strip=False), {res.symbol: res.address for res in results}, fallback)


def diff_functions(functions: list[ObjFunction], original: Original, resolve=None,
                   strict: bool = False) -> list[FunctionResult]:
    """Diff every function that maps to an original address (see diff_object).

    With strict=True, each function whose bytes match is also checked for its relocation targets
    (check_relocs through object_resolver): the mismatches go in FunctionResult.reloc_mismatches
    and make `matching` False; so does a string literal or constant-pool entry whose content
    differs. Other section-relative relocations, conditional branches and symbols that do not
    resolve stay unchecked, never a failure.
    """
    results = []
    for fn in functions:
        addr = symbol_address(fn.symbol)
        if addr is None and resolve:
            addr = resolve(fn.symbol)
        if addr is None:
            continue
        if addr not in original.sizes:
            raise SystemExit(f"{fn.symbol}: {addr:#x} is not a known function start")
        orig = original.function(addr)
        res = FunctionResult(fn.symbol, addr, len(orig), len(fn.code), relocs=fn.relocs, rodata=fn.rodata,
                             section=fn.section, layout=fn.layout)
        for i in range(min(len(orig), len(fn.code)) // 4):
            a, = struct.unpack_from("<I", orig, 4 * i)
            b, = struct.unpack_from("<I", fn.code, 4 * i)
            r = fn.relocs.get(4 * i)
            mask = MASKS.get(r.type, 0xFFFFFFFF) if r else 0xFFFFFFFF
            if (a & mask) != (b & mask):
                res.diff_insns.append(i)
        results.append(res)
    if strict:
        try:
            targets = object_resolver(functions, results)
        except OSError as e:
            raise SystemExit(f"the strict relocation check needs llvm-cxxfilt ({cxxfilt()}): {e}")
        for res in results:
            if res.bytes_match:
                res.reloc_mismatches = check_relocs(res, original, targets).mismatches
    return results


def diff_object(obj: Path, original: Original, resolve=None, strict: bool = False) -> list[FunctionResult]:
    """Diff every function in obj that maps to an original address.

    A symbol maps through the fn_<addr> it names (symbol_address), or through resolve(symbol) -> address|None.
    strict=True also rejects a byte match whose relocations name the wrong target (diff_functions).
    """
    return diff_functions(read_object(obj), original, resolve, strict)


def name_aliases(name: str) -> list[str]:
    """Other qualified names under which an object defines the function data/functions/ calls `name`. A
    descriptor constructor T::refl_InitClass is CClass's constructor instantiated for T::refl_Description
    in a source written with base/reflection/ReflectedClass.h; refl_InitType<T>, the CEnumType, CFlagsetType,
    CPointerType or CCollectionType constructor instantiated for T; refl_GetType<T>, a pointer type's
    PointerType<T>::Get (base/reflection/CPointerType.h) or a plain type's PrimitiveType<T>::Get
    (base/reflection/PrimitiveType.h)."""
    if name.endswith("::refl_InitClass"):
        return [f"base::reflection::CClass::CClass<{name[:-len('::refl_InitClass')]}::refl_Description>"]
    # An enum's or a flag set's, written with base/reflection/ValueOps.h (tools/gen_types.py), is its
    # descriptor's constructor instantiated for the type.
    if name.startswith("base::reflection::refl_InitType<") and name.endswith(">"):
        t = name[len("base::reflection::refl_InitType<"):-1]
        return [f"base::reflection::CEnumType::CEnumType<{t}>", f"base::reflection::CFlagsetType::CFlagsetType<{t}>",
                f"base::reflection::CPointerType::CPointerType<{t}>",
                f"base::reflection::CCollectionType::CCollectionType<{t}>"]
    if name.startswith("base::reflection::refl_GetType<") and name.endswith(">"):
        t = name[len("base::reflection::refl_GetType<"):-1]
        return [f"base::reflection::PointerType<{t}>::Get", f"base::reflection::PrimitiveType<{t}>::Get"]
    return []


def default_resolve(symbol: str) -> int | None:
    """fn_<addr> / g_unk_<addr> / unk_<addr> symbols and the globals data/global_names.csv names at global
    scope (plain C names) -> address, without llvm-cxxfilt; object_resolver and check.py's resolver also
    demangle."""
    return name_address(symbol)


def inline_static(r: ObjReloc) -> bool:
    """A reference to a guard variable (`_ZGV...`) or to a function-local static of an inline function (`_ZZ...`)
    that our object defines weak or global, or only refers to: an object every unit that inlines the function
    emits, whose name no declaration can bind to an address (a local-binding one belongs to this object alone,
    most often the function's own static, and is not one)."""
    return r.symbol.startswith(("_ZGV", "_ZZ")) and r.bind in ("weak", "global", "undefined")


def local_static(r: ObjReloc) -> bool:
    """A reference to a function-local static (`_ZZ<function>E...`) or its guard (`_ZGVZ<function>E...`) that our
    object alone has: a static of a function that is not inline, local to the object (a section-relative reference
    the reader turned back into the symbol has no binding). Its function is in the same object, and what that
    function's own code encodes for it in the original is its address (tools/dread/inline_statics.py, owned)."""
    return r.symbol.startswith(("_ZGVZ", "_ZZ")) and r.bind in ("local", "") and not r.section


@dataclass(frozen=True)
class JumpTable:
    """A switch's jump table as the dispatch after its adrp + add decodes it (jump_table): `data` is our table's
    bytes (ObjData.data: up to the next table or the end of the section), `width` the entry size the load reads,
    `anchor` the function offset of the `adr` the entries count from, `extend` the add's extend option (0-7, the
    AArch64 encoding) applied before the entry is scaled by 4, `bound` the entry count the compare before
    the dispatch allows (None when it was not found), `compare` the function offset of that compare, and `jump`
    the offset of the `br`."""
    data: bytes
    width: int
    anchor: int
    extend: int
    bound: int | None
    compare: int | None = None
    jump: int | None = None

    def entries(self) -> list[int]:
        """The table's entries as the dispatch reads them (every whole entry in `data`)."""
        n = len(self.data) // self.width
        return [int.from_bytes(self.data[i * self.width:(i + 1) * self.width], "little") for i in range(n)]

    def target(self, entry: int) -> int:
        """The function offset an entry sends the dispatch to: anchor + extend(entry) * 4."""
        bits = (8, 16, 32, 64)[self.extend & 3]
        v = entry & ((1 << bits) - 1)
        if self.extend & 4 and v >> (bits - 1):   # SXTB, SXTH, SXTW, SXTX
            v -= 1 << bits
        return self.anchor + v * 4


_BRANCH_CLASS = (0x1C000000, 0x14000000)   # op0 = x101: every branch, call, return and exception


def _fields(w: int) -> set[int]:
    """Every register number an instruction's usual operand fields hold (Rd/Rt, Rn, Rt2/Ra, Rm): used to keep a
    decoded dispatch's live registers away from the instructions the compiler scheduled among it."""
    return {w & 31, (w >> 5) & 31, (w >> 10) & 31, (w >> 16) & 31}


def jump_table(res: FunctionResult, code: bytes, page_off: int, lo_off: int, scan: int = 16) -> JumpTable | None:
    """The function's own switch jump table that the adrp at `page_off` and the add at `lo_off` address, or None
    when the reference is not one this decodes: it must point into the function's own read-only section (the
    `.rodata.<symbol>` Clang puts a function's jump tables in under -ffunction-sections, beside its
    `.text.<symbol>`), the table must carry no relocations of its own, and the add's result must feed this
    dispatch within `scan` instructions:

        ldrb wE, [xT, xI] | ldrh wE, [xT, xI, lsl #1]      (the entry)
        adr  xA, <anchor>
        add  xB, xA, wE, <extend> #2
        br   xB

    with nothing else scheduled among them that branches or names a register still to be used. `code` is the
    original's (check_relocs runs on functions whose bytes match, so outside the relocated fields, which the
    dispatch may not have, it is ours too)."""
    if not res.section.startswith(".text.") or not res.bytes_match:
        return None
    page, lo = res.relocs[page_off], res.relocs[lo_off]
    if page.symbol != ".rodata." + res.section[len(".text."):] or page.type != 275 or lo.type != 277:
        return None
    ours = next((d for d in res.rodata if d.via in ((page_off,), (lo_off,))), None)
    if ours is None or ours.relocs or not ours.data:
        return None
    def at(o: int) -> int:
        return struct.unpack_from("<I", code, o)[0]

    add = at(lo_off)
    if add & 0xFFC00000 != 0x91000000:   # add xD, xN, #imm (64-bit, unshifted)
        return None
    table_reg = add & 31
    load = anchor = total = None   # (entry reg, width, index reg, offset) / (reg, target offset) / (reg, extend)

    def live() -> set[int]:
        """The registers the rest of the dispatch still reads."""
        regs = {table_reg} if load is None else set()
        if anchor and not total:
            regs.add(anchor[0])
        if load and not total:
            regs.add(load[0])
        if total:
            regs.add(total[0])
        return regs

    for o in range(lo_off + 4, min(len(code), lo_off + 4 + 4 * scan), 4):
        w = at(o)
        rd, rn, rm = w & 31, (w >> 5) & 31, (w >> 16) & 31
        if o in res.relocs:   # a relocated field: the original's bytes there are not ours
            return None
        if load is None and rn == table_reg and w & 0xBFE00C00 == 0x38600800:   # ldrb / ldrh (register)
            width = 2 if w & 0x40000000 else 1
            if width == 2 and not w & 0x1000 or rd in live() - {table_reg}:   # halfwords are indexed scaled by 2
                return None
            load = (rd, width, rm, o)
            continue
        if anchor is None and w & 0x9F000000 == 0x10000000:   # adr
            if rd in live():
                return None
            imm = ((w >> 5) & 0x7FFFF) << 2 | (w >> 29) & 3
            anchor = (rd, o + _sext(imm, 21))
            continue
        if load and anchor and total is None and rn == anchor[0] and rm == load[0]:
            if w & 0xFFE01C00 == 0x8B200800:   # add xB, xA, wE, <extend> #2
                total = (rd, (w >> 13) & 7)
                continue
            if w & 0xFFE0FC00 == 0x8B000800:   # add xB, xA, xE, lsl #2 (the load zero-extended the entry)
                total = (rd, 3)
                continue
        if total and w & 0xFFFFFC1F == 0xD61F0000 and rn == total[0]:   # br xB
            if not 0 <= anchor[1] < len(code):
                return None
            # The compare guards the index the load reads only if nothing between the adrp and the load sets it.
            between = [at(p) for p in range(page_off + 4, load[3], 4)]
            bound = None if any(b & 31 == load[2] for b in between) else _bound(code, page_off, load[2])
            return JumpTable(ours.data, load[1], anchor[1], total[1], *(bound or (None, None)), jump=o)
        if w & _BRANCH_CLASS[0] == _BRANCH_CLASS[1] or _fields(w) & live():
            return None
    return None


def _bound(code: bytes, page_off: int, index: int, scan: int = 8) -> tuple[int, int] | None:
    """(the entry count the compare guarding a dispatch allows, that compare's offset): `cmp wI, #n` then `b.hi`
    (n + 1 entries) or `b.hs` (n) within `scan` instructions before the table's adrp, with nothing between them that
    writes the index register but a `mov wI, wJ` of the register then compared. None when there is no such compare (the
    count is then the table's length)."""
    cond = None
    for o in range(page_off - 4, max(-4, page_off - 4 - 4 * scan), -4):
        w = struct.unpack_from("<I", code, o)[0]
        if cond is None and w & 0xFF000010 == 0x54000000 and w & 0xF in (8, 2):   # b.hi / b.hs
            cond = w & 0xF
            continue
        if cond is not None and w & 0x7F80001F == 0x7100001F and (w >> 5) & 31 == index:   # cmp wI, #imm
            n = (w >> 10) & 0xFFF
            if w & 0x400000:
                n <<= 12
            return (n + 1 if cond == 8 else n), o
        if w & 0xFFE0FFFF == 0x2A0003E0 | index and (w >> 16) & 31 != 31:   # mov wI, wJ: wJ's value, zero-extended
            index = (w >> 16) & 31
            continue
        if index in _writes(w) or w & _BRANCH_CLASS[0] == _BRANCH_CLASS[1]:
            return None
    return None


def compare_jump_table(table: JumpTable, res: FunctionResult, original: Original, page_off: int,
                       lo_off: int) -> RelocMismatch | None:
    """None when the original's table, at the address its adrp + add encode, agrees with ours: in the module's
    read-only data, the same bytes over our table's whole length (so the same entry count and the same relative
    targets), the compare before the dispatch allows no more entries than the table holds, and every entry
    leads inside the function. Otherwise a mismatch of kind `jumptable` saying which."""
    orig = original.function(res.address)
    page, lo = (struct.unpack_from("<I", orig, o)[0] for o in (page_off, lo_off))
    where = adrp_target(page, res.address + page_off) + lo12_field(lo, 277)
    entries = table.entries()
    count = table.bound if table.bound is not None else len(entries)

    def fail(why: str) -> RelocMismatch:
        r = res.relocs[page_off]
        return RelocMismatch(page_off, "jumptable", r.symbol, r.addend, None, where,
                             detail=f"jump table of {count} {table.width}-byte entries: {why}")
    if table.bound is not None and table.bound > len(entries):
        return fail(f"the compare allows {table.bound} entries, the table holds {len(entries)}")
    if original.region(where, len(table.data)) != "rodata":
        return fail("the original's table is not in the module's read-only data")
    theirs = original.data_at(where, len(table.data))
    if theirs != table.data:
        i = next(i for i in range(len(table.data)) if theirs is None or theirs[i] != table.data[i]) // table.width
        return fail(f"the original's entry {i} differs")
    outside = [i for i, e in enumerate(entries) if not 0 <= table.target(e) < len(orig)]
    if outside:
        return fail(f"entry {outside[0]} leads outside the function")
    return None


def switch_jumps(res: FunctionResult, code: bytes, original: Original, pairs: dict[int, int]) -> dict[int, list[int]]:
    """{the `br`'s offset: the offsets it may go to} of each switch of the function whose jump table says so. `pairs`
    are its page loads and their low halves, `code` is the original's. The table must be one compare_jump_table finds
    equal to the original's, the dispatch must be entered by its compare alone (the compare found, only loads and
    stores, which leave the flags, between it and its `b.hi` or `b.hs`, and no branch or switch of the function landing
    after the compare up to the `br`), and the offsets are every entry's. A `br` without all that is not listed: its
    targets stay unknown."""
    found: dict[int, tuple[JumpTable, list[int]]] = {}
    for page_off, lo_off in pairs.items():
        r = res.relocs[page_off]
        table = jump_table(res, code, page_off, lo_off) if r.section and r.data is None else None
        if table is None or table.compare is None or compare_jump_table(table, res, original, page_off, lo_off):
            continue
        after = (struct.unpack_from("<I", code, o)[0] for o in range(table.compare + 4, table.jump, 4))
        if next((w for w in after if w & 0x0A000000 != 0x08000000), 0) & 0xFF00001F in (0x54000008, 0x54000002):
            found[table.jump] = table, sorted({table.target(e) for e in table.entries()})
    lands = {_direct_target(w, 4 * i) for i, (w,) in enumerate(struct.iter_unpack("<I", code[:len(code) // 4 * 4]))}
    lands.update(t for _table, targets in found.values() for t in targets)
    return {jump: targets for jump, (table, targets) in found.items()
            if not any(t in lands for t in range(table.compare + 4, jump + 4, 4))}


# ---- a switch's value lookup table (issue #1172; owner, 2026-12-08, class iv) ------------------------------------
# A switch whose cases each yield a constant becomes, under Clang, an indexed load from a private constant table
# (`switch.table.<function>`): no source name, so a section-relative reference into .rodata that no symbol covers.

def _is_branch(w: int) -> bool:
    """A branch, call, return or exception (not the hints and barriers that share their encoding class)."""
    return _direct_target(w, 0) is not None or w & 0xFE000000 == 0xD6000000 or w & 0xFF000000 == 0xD4000000


def _direct_target(w: int, off: int) -> int | None:
    """The function offset a direct branch at `off` may go to (B, BL, B.cond, CBZ/CBNZ, TBZ/TBNZ), else None."""
    if w & 0x7C000000 == 0x14000000:                       # B, BL
        return off + _sext(w & 0x3FFFFFF, 26) * 4
    if w & 0xFF000010 == 0x54000000 or w & 0x7E000000 == 0x34000000:   # B.cond, CBZ/CBNZ
        return off + _sext((w >> 5) & 0x7FFFF, 19) * 4
    if w & 0x7E000000 == 0x36000000:                       # TBZ/TBNZ
        return off + _sext((w >> 5) & 0x3FFF, 14) * 4
    return None


def _indirect_jump(w: int) -> bool:
    """BR (and the authenticated forms): a jump whose targets the code does not say."""
    return w & 0xFE1F0000 == 0xD61F0000 and (w >> 21) & 0xF in (0, 8)


def _regs(w: int) -> tuple[set[int], set[int]] | None:
    """(registers read, registers written) of an instruction's general-purpose register fields, for the common integer,
    load, store and branch forms (register 31 is listed as encoded, the zero register or SP alike; a call's link
    register and its arguments are not listed); None for any other form, which callers take as reading, and maybe
    writing, every register-sized field (_fields)."""
    rd, rn, rm, ra = w & 31, (w >> 5) & 31, (w >> 16) & 31, (w >> 10) & 31
    if w & 0x7C000000 == 0x14000000 or w & 0xFF000010 == 0x54000000 or w & 0xFFFFF01F == 0xD503201F:
        return set(), set()                                # B, BL, B.cond, hints (NOP)
    if w & 0x7C000000 == 0x34000000:                       # CBZ/CBNZ, TBZ/TBNZ
        return {rd}, set()
    if w & 0xFE000000 == 0xD6000000:                       # BR, BLR, RET (and their authenticated forms)
        return {rn}, set()
    if w & 0x1F000000 == 0x10000000:                       # ADR, ADRP
        return set(), {rd}
    if w & 0x1F800000 in (0x11000000, 0x12000000):         # ADD/SUB (immediate), logical (immediate)
        return {rn}, {rd}
    if w & 0x1F800000 == 0x12800000:                       # MOVN, MOVZ, MOVK (which keeps the other bits)
        return ({rd} if (w >> 29) & 3 == 3 else set()), {rd}
    if w & 0x1F800000 == 0x13000000:                       # SBFM, BFM (which keeps the other bits), UBFM
        return ({rn, rd} if (w >> 29) & 3 == 1 else {rn}), {rd}
    if w & 0x1F800000 == 0x13800000:                       # EXTR
        return {rn, rm}, {rd}
    if w & 0x1F000000 in (0x0A000000, 0x0B000000) or w & 0x1FE00000 in (0x1A000000, 0x1A800000) \
            or w & 0x5FE00000 == 0x1AC00000:               # logical, ADD/SUB (register), ADC/SBC, CSEL, 2-source
        return {rn, rm}, {rd}
    if w & 0x5FE00000 == 0x5AC00000:                       # 1-source (RBIT, REV, CLZ)
        return {rn}, {rd}
    if w & 0x1F000000 == 0x1B000000:                       # MADD, MSUB and the multiplies
        return {rn, rm, ra}, {rd}
    if w & 0x1FE00000 == 0x1A400000:                       # CCMP, CCMN
        return ({rn} if w & 0x800 else {rn, rm}), set()
    fp = bool(w & 0x04000000)                              # SIMD and FP: Rt (and Rt2) are not general registers
    if w & 0x3B000000 == 0x39000000 or w & 0x3B200C00 == 0x38200800 or w & 0x3B200000 == 0x38000000:
        # LDR/STR (unsigned offset), (register offset), (unscaled, pre- or post-indexed)
        reads = {rn} | ({rm} if w & 0x3B200C00 == 0x38200800 else set())
        writes = {rn} if w & 0x3B200000 == 0x38000000 and w & 0x400 else set()   # pre/post-index write back
        if fp:
            return reads, writes
        if (w >> 22) & 3 == 0:
            return reads | {rd}, writes                    # a store reads Rt
        if w >> 30 == 3 and (w >> 22) & 3 == 2:
            return reads, writes                           # PRFM
        return reads, writes | {rd}
    if w & 0x38000000 == 0x28000000:                       # LDP/STP (and the non-temporal forms)
        writes = {rn} if (w >> 23) & 3 in (1, 3) else set()
        if fp:
            return {rn}, writes
        if not w & 0x400000:
            return {rn, rd, ra}, writes                    # a store reads Rt and Rt2
        return {rn}, writes | {rd, ra}
    return None


def _reads(w: int) -> set[int]:
    known = _regs(w)
    return _fields(w) if known is None else known[0]


def _writes(w: int) -> set[int]:
    known = _regs(w)
    return _fields(w) if known is None else known[1]


def _bitmask(n: int, immr: int, imms: int, bits: int) -> int | None:
    """The value of a logical immediate (N:immr:imms) of `bits` bits, None for a reserved encoding."""
    combined = (n << 6) | (~imms & 0x3F)
    if not combined:
        return None
    length = combined.bit_length() - 1
    if length < 1:
        return None
    esize = 1 << length
    levels = esize - 1
    s, r = imms & levels, immr & levels
    if s == levels:
        return None
    elem = (1 << (s + 1)) - 1
    elem = ((elem >> r) | (elem << (esize - r))) & ((1 << esize) - 1)
    out = 0
    for i in range(0, bits, esize):
        out |= elem << i
    return out


@dataclass(frozen=True)
class ValueTable:
    """A switch's value lookup table as the load that reads it decodes (value_table): `data` is our table's bytes over
    the `count` entries of `width` bytes the compare before the load lets it read; `load` the function offset of that
    load."""
    data: bytes
    width: int
    count: int
    load: int


def value_table(res: FunctionResult, code: bytes, page_off: int, lo_off: int, span: int = 12,
                jumps: dict[int, list[int]] | None = None) -> ValueTable | None:
    """value_table_why's table, or None when it gives a reason instead."""
    table = value_table_why(res, code, page_off, lo_off, span, jumps)
    return table if isinstance(table, ValueTable) else None


def _hole_mask(words: tuple[int, ...], page: int, load: int, into: dict[int, list[int]]) -> tuple[int, int, int] | None:
    """(the load's block's first instruction, the `tbnz` that leads there, the mask) when a switch with holes reads the
    table at instruction `load` from a block of its own, which holds the adrp at `page`; else None. All of these are
    instruction numbers; `into` lists what may jump to each one. The dispatch is

        movz wM, #mask          (bit i set when the switch has a case for entry i)
        lsr  wS, wM, wI         (I the load's index)
        tbnz wS, #0, <block>

    and nothing else may lead to the block: no other branch or switch lands on its first instruction, and the
    instruction before it does not run on into it (a `b`, a `ret` or a `br`)."""
    if any(_is_branch(w) for w in words[page:load]):
        return None
    head = page
    while head not in into:
        if head == 0 or _is_branch(words[head - 1]):
            return None
        head -= 1
    if head == 0 or len(into[head]) != 1 or not (
            words[head - 1] & 0xFC000000 == 0x14000000 or words[head - 1] & 0xFFFFFC1F in (0xD65F0000, 0xD61F0000)):
        return None
    test = into[head][0]
    if test < 2 or words[test] & 0xFFF80000 != 0x37000000:                       # tbnz wS, #0
        return None
    mask, shift, index = words[test - 2], words[test - 1], (words[load] >> 16) & 31
    if mask & 0xFFE00000 != 0x52800000 or shift & 0xFFE0FC00 != 0x1AC02400 or shift & 31 != words[test] & 31 \
            or (shift >> 5) & 31 != mask & 31 or (shift >> 16) & 31 != index or mask & 31 in (index, 31):
        return None
    return head, test, (mask >> 5) & 0xFFFF


def value_table_why(res: FunctionResult, code: bytes, page_off: int, lo_off: int, span: int = 12,
                    jumps: dict[int, list[int]] | None = None) -> ValueTable | str:
    """The switch value lookup table that the adrp at `page_off` and the add at `lo_off` address, or, when the
    reference is not one this decodes, why not, in words (check_relocs keeps it for `asmdiff.py -v` and check.py's
    UNCHECKED line). `code` is the original's (check_relocs runs on functions whose bytes match).

    The reference must be section-relative into read-only data other than a string or constant-pool section (no
    symbol of the object covers it: a table the compiler made, with no source name), the range carry no relocation
    of its own (values, not addresses) and be pointed into by this function's section alone (ObjData.users), and
    the code must read it as one dispatch, in straight-line code with no instruction inside it a branch of the
    function lands on (and no indirect jump in the function whose targets the code does not say: `jumps` are the ones
    it does say, switch_jumps):

        cmp  wI|xI, #k          (subs to the zero register)
        b.hi <out>  | b.hs     (taken when the index is out of range: k + 1 entries, or k)
        ...                    (the adrp and add, before or after; `and` of the index with an immediate,
                                `ubfx` of its low bits from bit 0, or `mov wI, wI`, which only make it smaller;
                                `sxtb`/`sxth`/`sxtw` when the compare keeps the sign bit clear: the same value)
        ldr{b,h,sb,sh,sw,} / ldr s|d|q  Rt, [xT, I, uxtw|sxtw|lsl|sxtx #log2(width)]

    where xT is the add's result from the adrp's page. A 64-bit index (lsl, sxtx) must be bounded in all 64 bits:
    a 64-bit compare, a 32-bit write of the index just before a 32-bit compare, or an `and` that clears the upper
    half. Our table must hold the `count` entries the compare allows.

    A switch with holes tests a mask of its cases after the compare and reads the table in a block only that test leads
    to (_hole_mask). The dispatch is then the code up to the test and that block, read as one line; the mask may have
    a bit for the entries the compare allows only. Every entry is compared, a hole's too."""
    if not res.section.startswith(".text.") or not res.bytes_match:
        return "not in a function section of its own, or its bytes differ"
    page, lo = res.relocs[page_off], res.relocs[lo_off]
    if not page.section or page.type != 275 or lo.type != 277 or page.data is not None:
        return "not an adrp and add pair into a section"
    if not (page.symbol == ".rodata" or page.symbol.startswith(".rodata.")) \
            or page.symbol.startswith((".rodata.str", ".rodata.cst")):
        return "not plain read-only data (a string or constant-pool section, or writable)"
    ours = next((d for d in res.rodata if d.via in ((page_off,), (lo_off,))), None)
    if ours is None or not ours.data:
        return "our object has no data where the pair points"
    if ours.relocs:
        return "our table holds relocations (addresses, not values)"
    if ours.users != 1:
        return f"{ours.users} sections of our object point into the table (a private table has one: the function's)"

    words = struct.unpack(f"<{len(code) // 4}I", code[:len(code) // 4 * 4])
    line = words

    def at(o: int) -> int:
        return line[o // 4]
    adrp, add = at(page_off), at(lo_off)
    if adrp & 0x9F000000 != 0x90000000 or add & 0xFFC00000 != 0x91000000 or (add >> 5) & 31 != adrp & 31:
        return "the pair is not an adrp and an add of its page"
    table_reg = add & 31
    load_off = next((o for o in range(lo_off + 4, min(len(code), lo_off + 4 + 4 * span), 4)
                     if at(o) & 0x3B200C00 == 0x38200800 and (at(o) >> 5) & 31 == table_reg), None)
    if load_off is None:
        return f"no load indexed from the table register within {span} instructions of the add"
    w = at(load_off)
    size, simd, opc = w >> 30, (w >> 26) & 1, (w >> 22) & 3
    if simd:
        if opc == 1:
            width = 1 << size
        elif opc == 3 and size == 0:
            width = 16
        else:
            return "the indexed access is a store"
    elif opc == 0 or (size == 3 and opc != 1) or (size == 2 and opc == 3):
        return "the indexed access is a store, a prefetch or unallocated"
    else:
        width = 1 << size
    option, scaled, index = (w >> 13) & 7, (w >> 12) & 1, (w >> 16) & 31
    if option not in (2, 3, 6, 7) or (width > 1 and not scaled) or index in (31, table_reg):
        return "the load's index is not scaled to the entry, or is the table register"

    into: dict[int, list[int]] = {}   # instruction -> what may jump to it
    unknown = False                   # an indirect jump whose targets the code does not say
    for i, v in enumerate(words):
        targets = (jumps or {}).get(4 * i) if _indirect_jump(v) else [_direct_target(v, 4 * i)]
        unknown = unknown or targets is None
        for t in targets or ():
            if t is not None:
                into.setdefault(t // 4, []).append(i)
    real_load, hole = load_off, None if unknown else _hole_mask(words, page_off // 4, load_off // 4, into)
    if hole is not None:              # one line: the code before the test, then the block
        head, test, mask = hole
        line = words[:test] + words[head:load_off // 4 + 1]
        page_off, lo_off, load_off = (o + 4 * (test - head) for o in (page_off, lo_off, load_off))

    # The compare: the nearest `b.hi`/`b.hs` before the load, directly after a compare of the index.
    first = max(0, load_off - 4 * span)
    cond_off = next((o for o in range(load_off - 4, first - 4, -4) if _is_branch(at(o))), None)
    if cond_off is None or cond_off < 4 or at(cond_off) & 0xFF00001F not in (0x54000008, 0x54000002):
        return "the nearest branch before the load is not a b.hi or b.hs"
    cmp = at(cond_off - 4)
    if cmp & 0x7F80001F != 0x7100001F or (cmp >> 5) & 31 != index:
        return "the b.hi or b.hs does not follow a compare of the load's index with an immediate"
    cmp_off = cond_off - 4
    k = (cmp >> 10) & 0xFFF
    if cmp & 0x400000:
        k <<= 12
    count = k + 1 if at(cond_off) & 0xF == 8 else k
    if count < 1 or count * width > len(ours.data):
        return (f"the compare lets the load read {count} entries of {width} bytes, more than our table's "
                f"{len(ours.data)} bytes")
    if hole is not None and mask >> count:
        return "the mask of the switch's cases has a bit past the entries the compare allows"
    # How far the index is bounded: its low 32 bits by any compare; all 64 by a 64-bit one, or by a 32-bit write of
    # the index directly before a 32-bit one (data processing with sf = 0 clears the upper half).
    full = bool(cmp >> 31)
    start = min(cmp_off, page_off)
    if not full and cmp_off >= 4:
        prev = at(cmp_off - 4)
        known = _regs(prev)
        dp = prev & 0x1F800000 in (0x11000000, 0x12000000, 0x12800000, 0x13000000) \
            or prev & 0x1F000000 in (0x0A000000, 0x0B000000)
        if dp and known is not None and not prev >> 31 and prev & 31 == index:
            full, start = True, min(start, cmp_off - 4)

    # Straight-line from `start` to the load: no branch but the compare's, nothing a branch lands on, the table
    # register written by its add only, the index only by an `and`, a `ubfx #0`, a `mov wI, wI` or a sign extension
    # that keeps it after the compare.
    for o in range(start + 4, load_off, 4):
        v = at(o)
        if o == cond_off:
            continue
        if _is_branch(v):
            return "a branch between the compare and the load"
        writes = _writes(v)
        if o > lo_off and table_reg in writes or page_off < o < lo_off and adrp & 31 in writes:
            return "the table register is written between the add and the load"
        if o > cmp_off and index in writes:
            if v & 0x7F800000 == 0x12000000 and v & 31 == index and (v >> 5) & 31 == index:   # AND (immediate)
                mask = _bitmask((v >> 22) & 1, (v >> 16) & 0x3F, (v >> 10) & 0x3F, 64 if v >> 31 else 32)
                if mask is None:
                    return "an and of the index with a mask that does not decode"
                full = full or not v >> 31 or mask < 1 << 32
            elif v == 0x2A0003E0 | index << 16 | index:   # MOV wI, wI: zero-extends
                full = True
            elif v & 0x7F800000 == 0x53000000 and v & 31 == index and (v >> 5) & 31 == index \
                    and not (v >> 16) & 0x3F:             # UBFX wI|xI, I, #0, #n (UXTB, UXTH): the low n bits
                full = full or not v >> 31 or (v >> 10) & 0x3F < 32
            elif v & 0x7F800000 == 0x13000000 and v & 31 == index and (v >> 5) & 31 == index \
                    and not (v >> 16) & 0x3F and (v >> 10) & 0x3F < 32 and count - 1 < 1 << ((v >> 10) & 0x3F):
                full = True                               # SXTB, SXTH, SXTW: the low n bits, whose sign bit the
                                                          # compare keeps clear, so the index itself, in all 64 bits
            else:
                return ("the index is changed between the compare and the load other than by and, ubfx, mov or a "
                        "sign extension")
    if option in (3, 7) and not full:
        return "a 64-bit index whose upper half nothing bounds"
    if unknown:
        return "the function has an indirect jump (targets the code does not say)"
    inside = range(start // 4 + 1, load_off // 4 + 1)
    if hole is not None:              # the test itself lands on the block's first instruction, and nothing else
        inside = [*range(start // 4 + 1, test + 1), *range(head + 1, real_load // 4 + 1)]
    if any(i in into for i in inside):
        return "a branch of the function lands between the compare and the load"
    return ValueTable(ours.data[:count * width], width, count, real_load)


def compare_value_table(table: ValueTable, res: FunctionResult, original: Original, page_off: int,
                        lo_off: int) -> RelocMismatch | None | str:
    """The owner's conditions for a function's own switch value lookup table (2026-12-08): None when the original's
    table, at the address its adrp + add encode, lies in the module's read-only data and holds our table's bytes over
    every entry the function may read, and no other function or data of the original reaches it
    (Original.reaches_into); a mismatch of kind `valuetable` when the place or the bytes differ; why not, in words,
    when they agree but something else of the original reaches the table, or the original cannot say what does (the
    reference then stays unchecked, as before)."""
    orig = original.function(res.address)
    page, lo = (struct.unpack_from("<I", orig, o)[0] for o in (page_off, lo_off))
    where = adrp_target(page, res.address + page_off) + lo12_field(lo, 277)

    def fail(why: str) -> RelocMismatch:
        r = res.relocs[page_off]
        return RelocMismatch(page_off, "valuetable", r.symbol, r.addend, None, where,
                             detail=f"value table of {table.count} {table.width}-byte entries: {why}")
    if original.region(where, len(table.data)) != "rodata":
        return fail("the original's table is not in the module's read-only data")
    theirs = original.data_at(where, len(table.data))
    if theirs != table.data:
        i = next(i for i in range(len(table.data)) if theirs is None or theirs[i] != table.data[i]) // table.width
        return fail(f"the original's entry {i} differs")
    span = (where, where + len(table.data), (res.address, res.address + len(orig)))
    reaches = getattr(original, "reaches_into", None)
    if reaches is not None:
        others = reaches(*span)
    elif getattr(original, "references_into", None) is not None:
        others = [(a, "") for a in original.references_into(*span)]
    else:
        return "the original cannot say what else reaches its table"
    if not others:
        return None
    shown = ", ".join(f"{a:#x}" + (f" ({why})" if why else "") for a, why in others[:3])
    more = f" and {len(others) - 3} more" if len(others) > 3 else ""
    return f"{len(others)} other place(s) of the original may reach its table: {shown}{more}"


def _offset_access(w: int) -> tuple[int, int, bool] | None:
    """(immediate, bytes, True) for an add of an unshifted immediate to the register in field 5-9 (an address formed,
    counted as one byte); (offset, bytes it accesses, False) for a load or store at an immediate offset from it
    (unsigned offset, unscaled, or a pair's signed offset); else None."""
    if w & 0xFFC00000 == 0x91000000:                                    # ADD xD, xN, #imm (unshifted)
        return (w >> 10) & 0xFFF, 1, True
    if w & 0x3B000000 == 0x39000000:                                    # LDR/STR [xN, #imm] (unsigned offset)
        scale = 4 if w & 0x04800000 == 0x04800000 else w >> 30
        return ((w >> 10) & 0xFFF) << scale, 1 << scale, False
    if w & 0x3B200C00 == 0x38000000:                                    # LDUR/STUR [xN, #simm9] (unscaled)
        scale = 4 if w & 0x04800000 == 0x04800000 else w >> 30
        return _sext((w >> 12) & 0x1FF, 9), 1 << scale, False
    if w & 0x3B800000 == 0x29000000:                                    # LDP/STP [xN, #simm7] (signed offset)
        scale = (2 + (w >> 31)) if not w & 0x04000000 else 2 + (w >> 30)
        return _sext((w >> 15) & 0x7F, 7) * (1 << scale), 2 << scale, False
    return None


def _is_text32(data: bytes) -> bool:
    """Whether `data` is one 32-bit text: characters (no control but tab, line feed and carriage return, no surrogate,
    none past U+10FFFF), at least one, then the terminator, the only zero."""
    if len(data) < 8 or len(data) % 4:
        return False
    *text, last = struct.unpack(f"<{len(data) // 4}I", data)
    return last == 0 and all((c in (9, 10, 13) or 0x20 <= c <= 0x10FFFF) and c != 0x7F and not 0xD800 <= c < 0xE000
                             for c in text)


def _leaves(words: tuple[int, ...], start: int, reg: int, size: int, jumps: dict[int, list[int]]) -> str | None:
    """How the code may use the address of `size` bytes, which register `reg` holds from instruction `start` on, other
    than to load from inside them; None when it cannot. Every path is followed, with each register that may hold the
    address or one an add of an immediate forms from it; `jumps` are the targets of the indirect jumps (switch_jumps)."""
    todo, seen = [(start, ((reg, 0),))], set()
    while todo:
        i, state = todo.pop()
        held = dict(state)
        if not held or (i, state) in seen:
            continue
        seen.add((i, state))
        if len(seen) > 20000:
            return "too many paths to follow"
        out = any(r <= 8 for r in held)                 # x0-x7 and x8: what a call, a return or a tail call may read
        if not 0 <= i < len(words):
            if out:
                return "passes its address on by leaving the function"
            continue
        w = words[i]
        if _indirect_jump(w):
            targets = jumps.get(4 * i)
            if targets is None or any((w >> 5) & 31 == r for r in held):
                return "may hold its address at an indirect jump"
            todo += [(t // 4, state) for t in targets]
            continue
        if w & 0xFE000000 == 0xD6000000 or w & 0xFC000000 == 0x94000000:            # BLR, RET, BL
            if out or w >> 26 != 0x25 and (w >> 5) & 31 in held:
                return "passes its address to a call or returns it"
            if w & 0xFFFFFC1F != 0xD65F0000:
                todo.append((i + 1, tuple(x for x in state if 19 <= x[0] <= 28)))   # what survives a call
            continue
        rd, rn, rm = w & 31, (w >> 5) & 31, (w >> 16) & 31
        access = _offset_access(w) if rn in held else None
        reads, formed = set(_reads(w)), {}
        if access is not None:
            delta, width, is_add = access
            at = held[rn] + delta
            if is_add:
                if rd == 31:
                    return "forms the stack pointer from it"
                formed[rd] = at
                reads.discard(rn)
            else:
                pair = w & 0x38000000 == 0x28000000
                if not w & 0x400000 and (pair or not w & 0x800000 or w & 0x04000000):
                    return "stores through its address"
                if at < 0 or at + width > size:
                    return "loads from outside it"
                reads.discard(rn)
        elif w & 0xFFE0FFE0 == 0xAA0003E0 and rm in held and rd != 31:              # mov xD, xM
            formed[rd] = held[rm]
            reads.discard(rm)
        if any(r in held for r in reads):
            return "uses its address other than to load from it"
        after = {r: v for r, v in held.items() if r not in _writes(w)}
        after.update(formed)
        state = tuple(sorted(after.items()))
        target = _direct_target(w, 4 * i)
        if target is not None:
            todo.append((target // 4, state))
        if w & 0xFC000000 != 0x14000000:                                            # B: no fall-through
            todo.append((i + 1, state))
    return None


def plain_text(res: FunctionResult, code: bytes, page_off: int, lo_off: int,
               jumps: dict[int, list[int]]) -> bytes | str:
    """The 32-bit text in plain `.rodata` that the adrp at `page_off` and the add at `lo_off` address, whole, or, when
    the reference is not one, why not, in words. Clang keeps the initial value of a local array or struct there (no
    symbol, so no source name) when its bytes are no string literal's. It must be private to the function (no symbol,
    no relocation of its own, pointed into by this function's section alone), be one 32-bit text (_is_text32: a text
    another reference cuts short has no terminator), and the code must do nothing with its address but load from inside
    it (_leaves), so nothing past the bytes compared is read. `code` is the original's, as for value_table_why."""
    page, lo = res.relocs[page_off], res.relocs[lo_off]
    if not res.section.startswith(".text.") or not res.bytes_match:
        return "not in a function section of its own, or its bytes differ"
    if not page.section or page.symbol != ".rodata" or page.type != 275 or lo.type != 277:
        return "not an adrp and add pair into plain read-only data"
    # (each range is listed once, by the first reference to it)
    ranges = [d for d in res.rodata if len(d.via) == 1 and d.via[0] in res.relocs
              and (r := res.relocs[d.via[0]]).section and (r.symbol, r.addend) == (page.symbol, page.addend)]
    if len(ranges) != 1:
        return "our object has no one range of data where the pair points"
    ours = ranges[0]
    if ours.relocs or ours.users != 1:
        return "the data holds relocations, or another section of our object points into it"
    if not _is_text32(ours.data):
        return "the data is no 32-bit text"
    words = struct.unpack(f"<{len(code) // 4}I", code[:len(code) // 4 * 4])
    adrp, add = words[page_off // 4], words[lo_off // 4]
    if adrp & 0x9F000000 != 0x90000000 or add & 0xFFC00000 != 0x91000000 or (add >> 5) & 31 != adrp & 31 \
            or add & 31 == 31:
        return "the pair is not an adrp and an add of its page"
    why = _leaves(words, lo_off // 4 + 1, add & 31, len(ours.data), jumps)
    return ours.data if why is None else f"the code {why}"


def compare_plain_text(text: bytes, res: FunctionResult, original: Original, page_off: int,
                       lo_off: int) -> RelocMismatch | None | str:
    """compare_value_table's three answers for a function's private 32-bit text (plain_text): the original's bytes, at
    the address its adrp + add encode, must be the same whole text in its read-only data, and nothing else of the
    original may reach it."""
    page, lo = (struct.unpack_from("<I", original.function(res.address), o)[0] for o in (page_off, lo_off))
    where = adrp_target(page, res.address + page_off) + lo12_field(lo, 277)
    theirs = original.data_at(where, len(text))
    if theirs != text or where % 4 or original.region(where, len(text)) != "rodata":
        r = res.relocs[page_off]
        return RelocMismatch(page_off, "text", r.symbol, r.addend, None, where,
                             detail=f"32-bit text {_excerpt(text, 'wide')} -> original {_excerpt(theirs, 'wide')}"
                                    + ("" if theirs != text else ", not at a 32-bit character of its read-only data"))
    reaches = getattr(original, "reaches_into", None)
    if reaches is None:
        return "the original cannot say what else reaches its text"
    others = reaches(where, where + len(text), (res.address, res.address + res.orig_size))
    return f"{len(others)} other place(s) of the original may reach its text" if others else None


def _constant(w: int) -> tuple[int, int] | None:
    """(register, value) of an instruction that sets a register to a constant: MOVZ, MOVN, or a move of the zero
    register; else None."""
    if w & 0x7F800000 in (0x52800000, 0x12800000):                      # MOVZ, MOVN
        v = ((w >> 5) & 0xFFFF) << 16 * ((w >> 21) & 3)
        return w & 31, v if w & 0x40000000 else ~v & (1 << (64 if w >> 31 else 32)) - 1
    if w & 0x7FFFFFE0 == 0x2A1F03E0:                                    # MOV wD|xD, wzr|xzr
        return w & 31, 0
    return None


def _add_immediate(w: int, value: int) -> tuple[int, int]:
    """(result, NZCV) of an ADD, ADDS, SUB or SUBS of an immediate to a register holding `value`."""
    bits = 64 if w >> 31 else 32
    mask, imm = (1 << bits) - 1, ((w >> 10) & 0xFFF) << (12 if w & 0x400000 else 0)
    a, b, carry = (value & mask, ~imm & mask, 1) if w & 0x40000000 else (value & mask, imm, 0)
    total = a + b + carry
    out = total & mask
    top = bits - 1
    return out, (out >> top) << 3 | (not out) << 2 | (total >> bits) << 1 | ((a ^ out) & (b ^ out)) >> top


def _condition(cond: int, nzcv: int) -> bool:
    """Whether an AArch64 condition code holds for the flags NZCV."""
    n, z, c, v = nzcv >> 3 & 1, nzcv >> 2 & 1, nzcv >> 1 & 1, nzcv & 1
    holds = (z, c, n, v, c and not z, n == v, n == v and not z, True)[cond >> 1]
    return bool(holds) != bool(cond & 1 and cond != 15)


class Reach:
    """What in a module forms or holds an address (Original.reaches_into, for a value table's third condition): an
    index of its code, built once: every `adrp` by the page it computes, every `adr` and literal load by its target;
    and every relocated cell of its data by the address it holds. `text` is the code segment's bytes at absolute
    address `text_base`; `functions` the (start, end) of each known function, sorted; `cells` (address the cell
    holds, cell's address) of each relocated cell, sorted; `rodata` gives `size` bytes of its read-only data at an
    address, None outside it (jump tables are read there; without it no indirect jump's targets are known)."""

    def __init__(self, text: bytes, text_base: int, functions: list[tuple[int, int]], cells: list[tuple[int, int]],
                 rodata=None):
        self.rodata = rodata
        self._flows: dict[tuple[int, int], tuple[dict[int, list[int]] | None, set[int], set[int]]] = {}
        words = array("I")
        words.frombytes(text[:len(text) // 4 * 4])
        if sys.byteorder != "little":
            words.byteswap()
        self.words, self.base, self.functions, self.cells = words, text_base, functions, cells
        self.starts = [s for s, _e in functions]
        self.pages: dict[int, list[int]] = {}
        direct = []
        for i, w in enumerate(words):
            top = w & 0x9F000000
            if top == 0x90000000:
                pc = text_base + 4 * i
                self.pages.setdefault(adrp_target(w, pc), []).append(pc)
            elif top == 0x10000000:                        # ADR
                pc = text_base + 4 * i
                direct.append((pc + _sext(((w >> 5) & 0x7FFFF) << 2 | (w >> 29) & 3, 21), pc))
            elif w & 0x3B000000 == 0x18000000:             # LDR (literal), PRFM (literal)
                pc = text_base + 4 * i
                direct.append((pc + _sext((w >> 5) & 0x7FFFF, 19) * 4, pc))
        direct.sort()
        self.direct = direct

    def word(self, address: int) -> int:
        return self.words[(address - self.base) // 4]

    def function_of(self, pc: int) -> tuple[int, int]:
        """The known function holding `pc`, or, for code outside every known function (no FDE says its bounds), the
        stretch between the known functions around it, followed like a function."""
        i = bisect.bisect_right(self.starts, pc) - 1
        if i >= 0 and self.functions[i][0] <= pc < self.functions[i][1]:
            return self.functions[i]
        start = self.functions[i][1] if i >= 0 else self.base
        end = self.starts[i + 1] if i + 1 < len(self.starts) else self.base + 4 * len(self.words)
        return start, end

    def references_into(self, lo: int, hi: int, own: tuple[int, int] = (0, 0)) -> list[int]:
        """The addresses of what reaches [lo, hi) from outside [own) (reaches_into), without the reasons."""
        return [address for address, _why in self.reaches_into(lo, hi, own)]

    def reaches_into(self, lo: int, hi: int, own: tuple[int, int] = (0, 0)) -> list[tuple[int, str]]:
        """The instructions outside [own) and the data cells that form or hold an address in [lo, hi), each with why:
        a cell whose relocation, or an `adr` or literal load whose target, lies there; an `adrp` to a page the range
        touches from which the code that follows it may form such an address, or use the page itself another way
        (_page_reaches). Sorted by address."""
        out = []
        for table, why in ((self.direct, "an adr or literal load of an address in it"),
                           (self.cells, "a data cell holding an address in it")):
            i = bisect.bisect_left(table, (lo, -1))
            while i < len(table) and table[i][0] < hi:
                if not own[0] <= table[i][1] < own[1]:
                    out.append((table[i][1], why))
                i += 1
        for page in range(lo & ~0xFFF, hi, 0x1000):
            for pc in self.pages.get(page, ()):
                if own[0] <= pc < own[1]:
                    continue
                why = self._page_reaches(pc, self.function_of(pc), page, lo, hi)
                if why is not None:
                    out.append((pc, why))
        return sorted(out)

    def _flow(self, fn: tuple[int, int]) -> tuple[dict[int, list[int]] | None, set[int], set[int]]:
        """What following `fn` needs: {the offset of each indirect jump: the offsets it may go to}, or None when it has
        one whose jump table does not decode; every offset a branch or such a jump may land on; and its counters, the
        registers that an add or subtract of an immediate steps in place.

        A jump is read as our own function's is (jump_table, over the original's bytes): the table's place is the one
        its adrp and add encode, in read-only data, its length the count the compare before the dispatch allows. As in
        switch_jumps, only loads and stores may stand between that compare and its `b.hi` or `b.hs`, nothing of the
        function may land after the compare up to the `br`, and every entry must lead inside the function."""
        if fn in self._flows:
            return self._flows[fn]
        start, size = fn[0], fn[1] - fn[0]
        words = self.words[(start - self.base) // 4:(fn[1] - self.base) // 4]
        code = struct.pack(f"<{len(words)}I", *words)
        counters = {w & 31 for w in words if w & 0x1F800000 == 0x11000000 and w & 31 == (w >> 5) & 31 != 31}
        lands = {t for i, w in enumerate(words) if (t := _direct_target(w, 4 * i)) is not None}
        found: dict[int, tuple[JumpTable, list[int]]] = {}
        wanted = {4 * i for i, w in enumerate(words) if _indirect_jump(w)}
        for page_off in range(0, size - 7, 4) if wanted and self.rodata else ():
            adrp = words[page_off // 4]
            if adrp & 0x9F000000 != 0x90000000:
                continue
            lo_off = next((o for o in range(page_off + 4, min(size, page_off + 36), 4)
                           if words[o // 4] & 0xFFC003E0 == 0x91000000 | (adrp & 31) << 5), None)
            if lo_off is None or any(adrp & 31 in _writes(words[o // 4]) for o in range(page_off + 4, lo_off, 4)):
                continue
            def table(data: bytes) -> JumpTable | None:
                own = ".rodata.original"
                return jump_table(FunctionResult("original", start, size, size, [],
                                                 {page_off: ObjReloc(275, own, 0, section=True),
                                                  lo_off: ObjReloc(277, own, 0, section=True)},
                                                 (ObjData((page_off,), data, {}, 1),), ".text.original"),
                                  code, page_off, lo_off)
            t = table(b"\0")
            if t is None or t.compare is None or not t.bound:
                continue
            where = adrp_target(adrp, start + page_off) + lo12_field(words[lo_off // 4], 277)
            data = self.rodata(where, t.bound * t.width)
            t = table(data) if data else None
            if t is None:
                continue
            after = (words[o // 4] for o in range(t.compare + 4, t.jump, 4))
            targets = sorted({t.target(e) for e in t.entries()})
            if next((w for w in after if w & 0x0A000000 != 0x08000000), 0) & 0xFF00001F in (0x54000008, 0x54000002) \
                    and all(0 <= o < size for o in targets):
                found[t.jump] = t, targets
        lands.update(o for _t, targets in found.values() for o in targets)
        known = set(found) == wanted and not any(o in lands for t, _targets in found.values()
                                                 for o in range(t.compare + 4, t.jump + 4, 4))
        flow = {o: targets for o, (_t, targets) in found.items()} if known else None, lands, counters
        self._flows[fn] = flow
        return flow

    def _counts_at(self, off: int, fn: tuple[int, int]) -> dict[int, int]:
        """The counters of `fn` (_flow) whose value at offset `off` the straight-line code before it sets: no branch or
        call stands in that code, and nothing lands in it."""
        jumps, lands, counters = self._flow(fn)
        out: dict[int, int] = {}
        open_ = set(counters)
        while jumps is not None and open_ and off >= 4 and off not in lands:
            off -= 4
            w = self.word(fn[0] + off)
            if _is_branch(w):
                break
            constant = _constant(w)
            if constant is not None and constant[0] in open_:
                out[constant[0]] = constant[1]
            open_ -= _writes(w)
        return out

    def _page_reaches(self, pc: int, fn: tuple[int, int], page: int, lo: int, hi: int) -> str | None:
        """Why the page the adrp at `pc` sets may reach [lo, hi), or None (_follow). Code that seems to reach it is
        followed once more with its counters' values, so that a loop over an array runs its own number of rounds and
        not on past the array's end."""
        why = self._follow(pc, fn, page, lo, hi, False)
        return None if why is None or self._follow(pc, fn, page, lo, hi, True) is None else why

    def _follow(self, pc: int, fn: tuple[int, int], page: int, lo: int, hi: int, counted: bool,
                limit: int = 200000) -> str | None:
        """Why the page the adrp at `pc` sets may reach [lo, hi), or None: it is followed through the code of `fn`
        (its function, or the stretch of code without known bounds it lies in) from there, by fall-through and by
        direct branches inside `fn`, each instruction once for each set of values known.

        The values followed are the page and the addresses an add of an immediate forms from a value followed; a
        load or store at an immediate offset from one forms an address too. An address formed in the range counts.
        Any other use of the page itself counts, since what it then forms is not known: a register operand, a copy,
        a store of it, an argument (x0-x7) at a call, a return or a branch out of `fn`, or the page live at an
        indirect jump. Another use of an address formed outside the range does not: what indexes from an object
        stays in that object (an object of the original that a register index or a callee ran past into the table
        would be read past its end). An indirect jump goes where its jump table says, when that decodes (_flow).
        Otherwise an address live at it (a jump table's base, say) counts when any instruction of `fn`, where the jump
        may land, adds to its register, or loads or stores at an offset from it, into the range; past `fn` it is an
        argument like any other.

        With `counted`, the values of the function's counters (_flow) are followed too, from a constant through each
        add or subtract of an immediate. A conditional branch right after a compare or a step of a known counter (loads
        and stores between them leave the flags), and a CBZ or CBNZ of one, then goes the one way its value says. A
        counter that anything else writes, that a call may change, or that one instruction has stepped to more than 256
        values (a loop nothing known ends) is not known any more, and its branches go both ways."""
        reg = self.word(pc) & 31
        if reg == 31:
            return None                                                 # adrp to the zero register
        base, size = fn[0], fn[1] - fn[0]

        def inside(address: int, width: int = 1) -> bool:
            return address < hi and lo < address + width

        jumps, _lands, counters = self._flow(fn)
        start = self._counts_at(pc - base, fn) if counted else {}
        start.pop(reg, None)
        todo = [(pc + 4 - base, ((reg, "page", page),), tuple(start.items()))]
        seen: set = set()
        spread: set = set()
        rounds: dict[tuple[int, int], set[int]] = {}
        steps = 0
        while todo:
            off, frozen, held = todo.pop()
            values = {r: (kind, v) for r, kind, v in frozen}
            counts, flags = dict(held), None
            while values and 0 <= off < size:
                key = (off, tuple(sorted((r, k, v) for r, (k, v) in values.items())), tuple(sorted(counts.items())), flags)
                if key in seen:
                    break
                seen.add(key)
                steps += 1
                if steps > limit:
                    return "too many paths to follow"
                w = self.word(base + off)
                known = _regs(w)
                reads, writes = (_fields(w), _fields(w)) if known is None else known
                rd, rn = w & 31, (w >> 5) & 31
                formed: dict[int, tuple[str, int]] = {}
                handled: set[int] = set()
                access = _offset_access(w) if rn in values else None
                if access is not None:
                    delta, width, is_add = access
                    if inside(values[rn][1] + delta, width):
                        return "forms an address in the table" if is_add else \
                            "loads or stores at an offset into the table"
                    if is_add:                                          # a new address
                        formed[rd] = ("address", values[rn][1] + delta)
                    handled.add(rn)
                uses = set(reads)
                if handled:
                    uses.discard(rn)
                    gp_store = not access[2] and not w & 0x04000000 \
                        and (w >> 22) & (1 if w & 0x38000000 == 0x28000000 else 3) == 0
                    if gp_store and (rd == rn or w & 0x38000000 == 0x28000000 and (w >> 10) & 31 == rn):
                        uses.add(rn)                                    # the value itself stored
                if any(values.get(r, ("", 0))[0] == "page" for r in uses):
                    return "uses the page another way (a register operand, a copy or a store)"
                page_args = any(r <= 7 and k == "page" for r, (k, _v) in values.items())
                if w & 0xFE000000 == 0xD6000000:                        # BR, BLR, RET
                    opc = (w >> 21) & 0xF
                    if opc in (0, 8):                                   # an indirect jump
                        if jumps is not None:                           # its table says where it goes
                            todo += [(t, tuple((r, k, v) for r, (k, v) in values.items()), tuple(counts.items()))
                                     for t in jumps[off]]
                            break
                        if any(k == "page" for k, _v in values.values()):
                            return "the page is live at an indirect jump"
                        for r, (_k, v) in values.items():               # it may land anywhere in fn
                            if (r, v) in spread:
                                continue
                            spread.add((r, v))
                            for o in range(0, size - 3, 4):
                                u = self.word(base + o)
                                access = _offset_access(u) if (u >> 5) & 31 == r else None
                                if access is not None and inside(v + access[0], access[1]):
                                    return "an address live at an indirect jump may reach the table"
                        break
                    if page_args:
                        return "passes the page to a call" if opc in (1, 9) else "returns the page"
                    if opc in (1, 9):                                   # a call: x0-x18 and x30 do not survive
                        values = {r: v for r, v in values.items() if 19 <= r <= 28}
                        counts, flags = {r: v for r, v in counts.items() if 19 <= r <= 28}, None
                        off += 4
                        continue
                    break                                               # a return
                if w & 0xFC000000 == 0x94000000:                        # BL
                    if page_args:
                        return "passes the page to a call"
                    values = {r: v for r, v in values.items() if 19 <= r <= 28}
                    counts, flags = {r: v for r, v in counts.items() if 19 <= r <= 28}, None
                    off += 4
                    continue
                taken = None                                            # a branch whose way the counters say
                if flags is not None and w & 0xFF000010 == 0x54000000:
                    taken = _condition(w & 15, flags)
                elif w & 0x7E000000 == 0x34000000 and rd in counts:     # CBZ, CBNZ
                    taken = (counts[rd] & (1 << (64 if w >> 31 else 32)) - 1 == 0) != bool(w & 0x01000000)
                step = None
                if counts and w & 0x1F800000 == 0x11000000 and rn in counts:      # ADD, SUB, ADDS, SUBS (immediate)
                    step = _add_immediate(w, counts[rn])
                if w & 0x0A000000 != 0x08000000:                        # (loads and stores leave the flags)
                    flags = step[1] if step is not None and w & 0x20000000 else None
                constant = _constant(w) if counted else None
                for r in writes:
                    values.pop(r, None)
                    counts.pop(r, None)
                values.update(formed)
                if constant is not None and constant[0] in counters:
                    counts[constant[0]] = constant[1]
                if step is not None and rd in counters:
                    at = rounds.setdefault((off, rd), set())
                    at.add(step[0])
                    if len(at) <= 256:
                        counts[rd] = step[0]
                target = _direct_target(w, off)
                if target is not None and taken is not False:           # B, B.cond, CBZ/CBNZ, TBZ/TBNZ
                    if not 0 <= target < size:
                        if page_args:
                            return "passes the page on by a branch out of its function"
                    elif values:
                        todo.append((target, tuple((r, k, v) for r, (k, v) in values.items()), tuple(counts.items())))
                    if w & 0xFC000000 == 0x14000000 or taken:           # no fall-through
                        break
                off += 4
        return None


def check_relocs(res: FunctionResult, original: Original, resolve=default_resolve) -> RelocReport:
    """Compare every relocation target in a *matching* function with what the original encodes.

    resolve(symbol) -> the original address of that symbol, or None. The instruction at each
    relocated offset is the same kind on both sides once the bytes match, so the original's
    fields can be decoded by our relocation's type.
    """
    from dread import inline_statics, shared_page   # (here: tools/abi_facts.py loads this file and compares nothing)
    rep = RelocReport()
    orig = original.function(res.address)
    items = sorted(res.relocs.items())
    known = None   # shared_page.at(), once something needs it

    def insn(off: int) -> int:
        return struct.unpack_from("<I", orig, off)[0]

    # Pair each page relocation with the first following lo12 relocation on the same
    # symbol+addend (up to the next page load of that target); the pair checks one address.
    # Grouped by target first, so each scan covers one target's few uses, not the whole function.
    by_target: dict[tuple[str, int, bool], list[tuple[int, ObjReloc]]] = {}
    for off, r in items:
        by_target.setdefault((r.symbol, r.addend, r.section), []).append((off, r))
    partner: dict[int, int] = {}
    paired: set[int] = set()
    for uses in by_target.values():
        for i, (off, r) in enumerate(uses):
            if r.type in ADRP_TYPES or r.type == GOT_PAGE:
                want = set(LO12_SCALE) if r.type in ADRP_TYPES else {GOT_LO12}
                for off2, r2 in uses[i + 1:]:
                    if r2.type == r.type:
                        break
                    if r2.type in want and off2 not in paired:
                        partner[off] = off2
                        paired.update((off, off2))
                        break
    rep.pairs = dict(partner)
    jumps: dict[int, list[int]] | None = None   # switch_jumps(), once something needs it

    def switches() -> dict[int, list[int]]:
        nonlocal jumps
        if jumps is None:
            jumps = switch_jumps(res, orig, original, partner)
        return jumps

    def record(kind: str, r: ObjReloc, off: int, expected: int | None, actual: int | None,
               name: str | None = None, ok: bool | None = None) -> None:
        if ok is None:
            ok = actual == expected
        if ok:
            rep.checked[kind] += 1
            rep.checked_at.add(off)
        else:
            rep.mismatches.append(RelocMismatch(off, kind, r.symbol, r.addend, expected, actual, name))

    in_got = getattr(original, "in_got", None)    # (hand-made test originals may have no GOT bounds)
    region = getattr(original, "region", None)
    got_cell = getattr(original, "got_cell", None) or getattr(original, "got_slot", None)

    def misplaced(r: ObjReloc, address: int) -> str | None:
        """Why the original's object at `address` cannot be the one our object defines for `r` (a different kind
        of memory: REGIONS), or None; None too when our object does not define it or the original has no regions."""
        if not r.home or region is None:
            return None
        part = region(address - r.addend)
        if part in REGIONS.get(r.home, ()):
            return None
        return f"{r.symbol}: ours is in {r.home}, the original's in {part or 'no one part of the module'}"

    def unresolved(off: int, r: ObjReloc, use: str, actual: int | None) -> None:
        rep.unchecked["unresolved"] += 1
        rep.unresolved.append((r.symbol, use))
        rep.unresolved_at.add(off)
        if actual is not None:
            rep.open.append((off, r.symbol, r.addend, use, actual))

    def address_of(off: int) -> int:
        """The absolute address the original's ADRP at `off` and its lo12 partner encode."""
        return adrp_target(insn(off), res.address + off) + lo12_field(insn(partner[off]), res.relocs[partner[off]].type)

    for off, r in items:
        if off in paired and off not in partner:
            continue  # the lo12 half: handled with its page relocation
        pc = res.address + off
        # A plain address (not a GOT load) that lands in the original's GOT names a slot as if it were the object:
        # the mirror of a GOT reference held to the GOT (review of 2026-12-08, R2-14).
        if r.type in ADRP_TYPES and off in partner and in_got is not None and in_got(address_of(off)):
            rep.mismatches.append(RelocMismatch(off, "got-direct", r.symbol, r.addend, None, address_of(off),
                                                detail=f"{r.symbol}: a plain address into the original's GOT"))
            continue
        if r.section and r.data is None and r.wide is None and off in partner and hasattr(original, "region") \
                and hasattr(original, "data_at"):
            table = jump_table(res, orig, off, partner[off])
            if table is not None:
                mismatch = compare_jump_table(table, res, original, off, partner[off])
                if mismatch is None:
                    rep.checked["jumptable"] += 1
                else:
                    rep.mismatches.append(mismatch)
                continue
            values = value_table_why(res, orig, off, partner[off], jumps=switches())
            if isinstance(values, ValueTable):
                verdict = compare_value_table(values, res, original, off, partner[off])
                if verdict is None:
                    rep.checked["valuetable"] += 1
                    continue
                if isinstance(verdict, RelocMismatch):
                    rep.mismatches.append(verdict)
                    continue
                # Another part of the original reaches the table, or nothing says what does: unchecked, as before.
                values = f"decoded ({values.count} entries of {values.width} bytes), but {verdict}"
            else:
                text = plain_text(res, orig, off, partner[off], switches())
                if isinstance(text, bytes):
                    verdict = compare_plain_text(text, res, original, off, partner[off])
                    if verdict is None:
                        rep.checked["text"] += 1
                        continue
                    if isinstance(verdict, RelocMismatch):
                        rep.mismatches.append(verdict)
                        continue
                    values += f"; nor as a 32-bit text: {verdict}"
            not_verified = values
        else:
            not_verified = None
        if r.section:
            kind = "string" if r.symbol.startswith(".rodata.str") else "section"
            read = getattr(original, "data_at", None)
            ours = r.wide if r.data is None else r.data
            if ours is None or read is None or r.type not in ADRP_TYPES or off not in partner:
                rep.unchecked[kind] += 1
                rep.sections.append((r.symbol, kind))
                if kind == "section" and not_verified is not None:
                    rep.notes.append((off, f"not verified as a value table: {not_verified}"))
                continue
            # The content of a string literal or constant-pool entry: the bytes at the address the
            # original's ADRP + lo12 pair encodes must be the ones our object points at.
            where = adrp_target(insn(off), pc) + lo12_field(insn(partner[off]), res.relocs[partner[off]].type)
            theirs = read(where, len(ours))
            kind = "string" if kind == "string" else "const"
            form = kind if r.data is not None else "wide"
            # The same bytes in writable data are another object: the program may change them (R2-14).
            part = region(where, len(ours)) if region is not None else "rodata"
            if theirs == ours and part != "rodata":
                rep.mismatches.append(RelocMismatch(off, kind, r.symbol, r.addend, None, where,
                                                    detail=f"{_excerpt(ours, form)}: ours is read-only data, the "
                                                           f"original's is in {part or 'no one part of the module'}"))
            elif theirs == ours and form == "wide" and where % 4:
                rep.mismatches.append(RelocMismatch(off, kind, r.symbol, r.addend, None, where,
                                                    detail=f"{_excerpt(ours, form)}: the original's address is no "
                                                           "32-bit character's"))
            elif theirs == ours:
                rep.checked[kind] += 1
            else:
                detail = f"{_excerpt(ours, form)} -> original {_excerpt(theirs, form)}"
                rep.mismatches.append(RelocMismatch(off, kind, r.symbol, r.addend, None, where, detail=detail))
            continue
        if r.type in (CONDBR19, TSTBR14):
            rep.unchecked["condbr19" if r.type == CONDBR19 else "tstbr14"] += 1
            continue
        if r.type not in MASKS:
            rep.unchecked["other"] += 1
            continue
        target = resolve(r.symbol)
        expected = None if target is None else target + r.addend

        if r.type in (CALL26, JUMP26):
            kind = "call26" if r.type == CALL26 else "jump26"
            actual = branch_target(insn(off), pc)
            name = original.plt_import(actual)
            if expected is not None and name != r.symbol:
                record(kind, r, off, expected, actual, name)
            elif name is not None:
                record(kind + "-plt", r, off, None, actual, name, ok=name == r.symbol)
            else:
                unresolved(off, r, "call" if r.type == CALL26 else "jump", actual)
        elif r.type == GOT_PAGE:
            if off not in partner:
                rep.unchecked["got-unpaired"] += 1
                continue
            slot = adrp_target(insn(off), pc) + lo12_field(insn(partner[off]), GOT_LO12)
            if in_got is not None and not in_got(slot):
                rep.mismatches.append(RelocMismatch(off, "got", r.symbol, r.addend, expected, slot,
                                                    detail=f"{r.symbol}: the original's cell is not in its GOT"))
                continue
            actual, name = got_cell(slot)
            if actual is not None or name is not None:
                rep.got_slots.append((slot, actual if actual is not None else name))
            if expected is not None and actual == expected and misplaced(r, actual):
                rep.mismatches.append(RelocMismatch(off, "got", r.symbol, r.addend, expected, actual,
                                                    detail=misplaced(r, actual)))
            elif expected is not None:
                record("got", r, off, expected, actual, name)
            elif name is not None:
                record("got-import", r, off, None, actual, name, ok=name == r.symbol)
            elif actual is not None:
                unresolved(off, r, "got", actual)
                if inline_static(r) and not r.addend:
                    rep.statics.append((r.symbol, "got", actual))
                elif local_static(r) and not r.addend:
                    rep.owned.append((off, r.symbol, "got", actual))
            else:
                rep.unchecked["got-unknown"] += 1
        elif r.type == GOT_LO12:
            rep.unchecked["got-unpaired"] += 1
        elif expected is None:
            where = address_of(off) if r.type in ADRP_TYPES and off in partner else None
            if local_static(r) and r.type in LO12_SCALE:   # a later low half on the page load of a static
                known = known or shared_page.at(orig, res.address, res.relocs, switches())
                page = shared_page.page_load(known, orig, res.relocs, off)
                where = None if page is None else page + lo12_field(insn(off), r.type)
            unresolved(off, r, "address", where)
            if where is not None and inline_static(r) and off in partner:
                rep.statics.append((r.symbol, "address", where - r.addend))
            elif where is not None and local_static(r):
                rep.owned.append((off, r.symbol, "address", where - r.addend))
        elif (r.type in ADRP_TYPES or r.type in LO12_SCALE) and in_got is not None and in_got(expected):
            # a plain reference, paired or not, to an address of ours inside the original's GOT (the mirror above,
            # when only a page or only the low bits are encoded here)
            rep.mismatches.append(RelocMismatch(off, "got-direct", r.symbol, r.addend, expected, expected,
                                                detail=f"{r.symbol}: a plain address into the original's GOT"))
        elif r.type in ADRP_TYPES:
            page = adrp_target(insn(off), pc)
            if off in partner:
                r2 = res.relocs[partner[off]]
                actual = page + lo12_field(insn(partner[off]), r2.type)
                if actual == expected and misplaced(r, actual):
                    rep.mismatches.append(RelocMismatch(off, "adrp+lo12", r.symbol, r.addend, expected, actual,
                                                        detail=misplaced(r, actual)))
                else:
                    record("adrp+lo12", r, off, expected, actual)
            else:
                record("adrp", r, off, expected & ~0xFFF, page)
        else:  # an lo12 without its page load (the page was hoisted for another addend)
            record("lo12", r, off, expected & 0xFFF, lo12_field(insn(off), r.type))
    # The statics no relocation names though one names their guards: where the code forms their addresses from another's.
    places = res.layout.places if res.layout is not None else {}
    named = {r.symbol for _off, r in items}
    bare = {inline_statics.guarded(sym): places.get(inline_statics.guarded(sym)) for _off, sym, *_ in rep.owned
            if inline_statics.is_guard(sym)}
    bare = {sym: at for sym, at in bare.items() if at is not None and sym not in named}
    if bare:
        known = known or shared_page.at(orig, res.address, res.relocs, switches())
        for off, sym, addend, where in shared_page.formed(known, res.relocs):
            section, start, _size = places.get(sym, (None, 0, 0))
            for static, (section2, start2, size2) in bare.items():
                if section == section2 and 0 <= start + addend - start2 < size2:
                    rep.owned.append((off, static, "formed", where - (start + addend - start2)))
    return rep


def _excerpt(data: bytes | None, kind: str, limit: int = 48) -> str:
    """A short printable form of a string literal or constant for a RELOC line. A string whose
    bytes do not end at a terminator (the original's goes on past ours) gets `...` after the quote."""
    if data is None:
        return "nothing (outside the image)"
    if kind == "wide":
        chars = struct.unpack(f"<{len(data) // 4}I", data[:len(data) // 4 * 4])
        end = chars.index(0) if 0 in chars else len(chars)
        text = "".join(chr(c) if c <= 0x10FFFF and not 0xD800 <= c < 0xE000 else "?" for c in chars[:end])
        return "U" + json.dumps(text if len(text) <= limit else text[:limit] + "...") + ("" if 0 in chars else "...")
    if kind != "string":
        return data[:16].hex() + ("..." if len(data) > 16 else "")
    text = data.split(b"\0", 1)[0].decode("latin-1")
    more = "" if b"\0" in data else "..."
    text = text if len(text) <= limit else text[:limit] + "..."
    return json.dumps(text) + more


def format_mismatch(m: RelocMismatch, name: str | None = None) -> str:
    """`sym+addend -> original 0x... (kind) +offset`, with the import's name where the original has one;
    for a string or constant whose content differs, `ours -> original theirs  at 0x...  +offset  kind`."""
    if m.detail is not None:
        return f"{m.detail}  at {m.actual:#x}  {m.offset:+#x}  {m.kind}"
    sym = name or m.symbol
    if m.addend:
        sym += f"{m.addend:+#x}"
    if m.actual is not None:
        actual = f"{m.actual:#x}" + (f" ({m.actual_name})" if m.actual_name else "")
    else:
        actual = f"{m.actual_name} (import)" if m.actual_name else "nothing known"
    if m.kind == "lo12":
        actual = f"low bits {m.actual:#x}"
    elif m.kind == "adrp":
        actual = f"page {m.actual:#x}"
    return f"{sym} -> original {actual}  {m.offset:+#x}  {m.kind}"


def reloc_rejects(results: list[FunctionResult], limit: int = 10) -> list[str]:
    """Lines for a generator's log about the byte-identical functions strict mode rejected for a
    wrong relocation target: a count, up to `limit` of them with their first mismatch
    (format_mismatch), then the addresses of the rest. Empty when nothing was rejected."""
    bad = sorted((r for r in results if r.reloc_mismatches), key=lambda r: r.address)
    if not bad:
        return []
    lines = [f"{len(bad)} byte-identical candidate(s) rejected for a wrong relocation target:"]
    for r in bad[:limit]:
        more = f"  (+{len(r.reloc_mismatches) - 1} more)" if len(r.reloc_mismatches) > 1 else ""
        lines.append(f"  reloc  {r.address:#x}  {format_mismatch(r.reloc_mismatches[0])}{more}")
    if len(bad) > limit:
        lines.append(f"  ... and {len(bad) - limit} more: " + " ".join(f"{r.address:x}" for r in bad[limit:]))
    return lines


_COND_BRANCHES = ("cbz", "cbnz", "tbz", "tbnz")


def shape(code: bytes) -> dict[str, int]:
    """Counts of the instructions that make a function's call set and control flow: calls (bl, blr),
    conditional branches, other jumps (b, br) and returns."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    n = {"calls": 0, "branches": 0, "jumps": 0, "returns": 0}
    for i in cs.disasm(code, 0):
        m = i.mnemonic
        if m in ("bl", "blr"):
            n["calls"] += 1
        elif m.startswith("b.") or m in _COND_BRANCHES:
            n["branches"] += 1
        elif m in ("b", "br"):
            n["jumps"] += 1
        elif m == "ret":
            n["returns"] += 1
    return n


def classify(orig: bytes, ours: bytes) -> str:
    """Which kind of difference separates two versions of a function, checked in the order that decides
    what to fix first (a later kind is only meaningful once the earlier ones agree):

    calls        a different number of calls: a missing or extra inline helper, or an incomplete body
    control flow different branch, jump or return counts: guard shape, early returns, loop form; or the
                 same instructions in the same order with a branch inside the function to another place
    conditions   only branch conditions and compares differ: guard polarity, compare operand order, or
                 a bool tested as an int (tbz versus cbz)
    operations   same calls and control flow, different instructions: widths, types, expressions
    order        the same instructions in another order (registers may differ too): statement and
                 declaration order, local lifetimes
    registers    the same instructions in the same order, mnemonic for mnemonic and operand for operand,
                 only which register of the same class and width differs (and not x18, x29, x30, sp), with
                 every branch inside the function to the same place: register allocation alone
                 (tools/dread/renaming.py can prove such a pair equivalent). Since the review of #830 a
                 register of another width (w against x) is an operations difference and another branch
                 target a control-flow one; neither is tier 2.
    match        the bytes are the same (relocation targets are checked separately)

    `order` and `registers` are the two kinds a permuter can help with. Until 2026-12-01 both were
    `registers`; a reordering is not a renaming (a load moved across a call, or a store across a load
    through another pointer, changes what the function does), so they are told apart.
    """
    if orig == ours:
        return "match"
    a, b = shape(orig), shape(ours)
    if a["calls"] != b["calls"]:
        return f"calls (original {a['calls']}, ours {b['calls']})"
    keys = ("branches", "jumps", "returns")
    if any(a[k] != b[k] for k in keys):
        diff = ", ".join(f"{k} {a[k]} vs {b[k]}" for k in keys if a[k] != b[k])
        return f"control flow ({diff}, original first)"
    ma, mb = _register_free(orig), _register_free(ours)
    if ma != mb:
        extra = (Counter(ma) - Counter(mb)) + (Counter(mb) - Counter(ma))
        if all(_is_test(x) for x in extra):
            return "conditions (branch or compare differ: guard polarity, operand order, or a bool tested as an int)"
        return f"operations ({len(ma)} vs {len(mb)} instructions, original first)"
    if _register_free(orig, ordered=True) != _register_free(ours, ordered=True):
        return "order (same instructions in another order)"
    if _register_free(orig, ordered=True, targets=True) != _register_free(ours, ordered=True, targets=True):
        return "control flow (same instructions, a branch to another place, original first)"
    return "registers (same instructions in the same order, other registers)"


def same_instructions(kind: str) -> bool:
    """Whether a classify() result says the two versions have the same instructions (`registers` or `order`):
    the kinds a permuter can help with and tools/equiv_test.py's proofs may raise to tier 2."""
    return kind.split(" ", 1)[0] in ("registers", "order")


_FRAME = re.compile(r"^(?:sub sp, sp, #(0x[0-9a-f]+|\d+)|stp \S+, \S+, \[sp, #-(0x[0-9a-f]+|\d+)\]!)$")
_CALLEE_SAVED = {f"x{n}" for n in range(19, 31)} | {f"d{n}" for n in range(8, 16)}
_SLOT = re.compile(r"\[(sp|x29)(?:, #(-?(?:0x[0-9a-f]+|\d+)))?\]")


def structure(orig: bytes, ours: bytes) -> str:
    """How far apart two versions are in shape, apart from registers and offsets: the share of the
    original's opcode sequence that ours has in the same order (a positional score counts one inserted
    instruction as a difference in every line after it), the stack frame size each sets up, and how
    many distinct stack slots each body reads or writes outside its prologue and epilogue (a gap there
    is a spill or a local that lives in memory on one side only)."""
    import capstone
    from difflib import SequenceMatcher
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)

    def scan(code: bytes):
        insns = list(cs.disasm(code, 0))
        ops = [i.mnemonic for i in insns]
        frame, fp, slots = 0, 0, set()
        for i in insns:
            m = _FRAME.match(f"{i.mnemonic} {i.op_str}")
            if m:
                frame += int(m.group(1) or m.group(2), 0)
                continue
            if i.mnemonic == "add" and i.op_str.startswith("x29, sp, #"):
                fp = int(i.op_str.rsplit("#", 1)[1], 0)
                continue
            regs = [r.strip() for r in i.op_str.split("[", 1)[0].split(",") if r.strip()]
            if i.mnemonic in ("stp", "ldp", "str", "ldr") and regs and all(r in _CALLEE_SAVED for r in regs):
                continue  # saving or restoring a callee-saved register
            for base, off in _SLOT.findall(i.op_str):
                slots.add(int(off or "0", 0) + (fp if base == "x29" else 0))
        return ops, frame, slots

    oa, fa, sa = scan(orig)
    ob, fb, sb = scan(ours)
    same = SequenceMatcher(None, oa, ob, autojunk=False).ratio()
    return (f"opcodes {same:.1%} in the same order; frame {fa:#x} vs {fb:#x}; "
            f"{len(sa)} vs {len(sb)} stack slots used in the body (original first)")


def _is_test(insn: str) -> bool:
    m = insn.split(" ", 1)[0]
    return m.startswith("b.") or m in _COND_BRANCHES or m in ("cmp", "cmn", "tst", "ccmp", "ccmn", "cset", "csel")


_REG = re.compile(r"\b(?:([xwqdsbhv])(\d+)|[xw]zr|w?sp|lr|fp)((?:\.\w+)?)\b")
_FIXED_REGS = {"x18", "w18", "x29", "w29", "x30", "w30"}
_BASE = re.compile(r"\[(\w+)")
_MEM0 = re.compile(r"\[(x|sp|x29|fp)\]")
_IMM = re.compile(r"#-?(?:0x[0-9a-f]+|\d+)")


def _reg_class(m: re.Match) -> str:
    """A register as its class and width only (x, w, s, d, q, b, h, v with its arrangement): the renamings
    classify allows keep both (review of #830: a w register against an x one was `registers`). The zero
    registers, sp and the registers never renamed (x18, x29, x30) stay as they are."""
    tok = m.group(0)
    if not m.group(1) or tok.split(".")[0] in _FIXED_REGS:
        return tok
    return m.group(1) + m.group(3)


def _register_free(code: bytes, ordered: bool = False, targets: bool = False) -> list[str]:
    """The function's instructions with each register reduced to its class and width (_reg_class) and branch
    targets blanked out, sorted (or, `ordered`, in the function's order): equal sorted lists mean the two
    versions differ only in register choice and instruction order, equal ordered lists in register choice
    alone. `targets`: a branch to a place inside the function keeps that place (its offset), so the same
    instructions branching elsewhere differ (review of #830); a call or a branch out of the function stays
    blank (our object leaves it to the linker). Immediates and memory offsets are kept (a different field
    offset or constant is an operations difference), except the low 12 bits of an address an adrp started:
    those are a relocated field in our object, filled in only in the original."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    out = []
    pages: set[str] = set()  # registers holding an adrp page address
    for i in cs.disasm(code, 0):
        m = i.mnemonic
        regs = [r.strip() for r in i.op_str.split(",")]
        base = _BASE.search(i.op_str)
        base = base.group(1) if base else (regs[1] if m == "add" and len(regs) > 2 else None)
        lo12 = base in pages
        if m == "adrp":
            pages.add(regs[0])
        elif regs and regs[0] in pages:
            pages.discard(regs[0])
        ops = "" if (m in ("b", "bl", "adrp", "adr") or m.startswith("b.")) else _REG.sub(_reg_class, i.op_str)
        if lo12:  # ours prints a zero offset as [x8], the original as [x8, #0x120]
            ops = _IMM.sub("#lo12", _MEM0.sub(r"[\1, #0]", ops))
        if m in _COND_BRANCHES:
            ops = ops.rsplit(",", 1)[0]  # drop the branch target, keep the tested bit
        if targets and (m == "b" or m.startswith("b.") or m in _COND_BRANCHES):
            t = re.search(r"#(0x[0-9a-f]+|\d+)$", i.op_str)
            # (a branch to itself is our object's unfilled tail call, which the linker fills: blank)
            if t and int(t.group(1), 0) < len(code) and int(t.group(1), 0) != i.address:
                ops += f" @{int(t.group(1), 0):#x}"
        out.append(f"{m} {ops}")
    return out if ordered else sorted(out)


def print_side_by_side(res: FunctionResult, original: Original, code: bytes) -> None:
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    orig = original.function(res.address)

    def lines(b: bytes, base: int) -> list[str]:
        return [f"{i.mnemonic} {i.op_str}" for i in cs.disasm(b, base)]

    left, right = lines(orig, res.address), lines(code, res.address)
    for i in range(max(len(left), len(right))):
        mark = "  " if i not in res.diff_insns and i < min(len(left), len(right)) else "!!"
        lt = left[i] if i < len(left) else ""
        rt = right[i] if i < len(right) else ""
        print(f"  {mark} {i:3} {lt:40} {rt}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True)
    ap.add_argument("objects", nargs="+", type=Path)
    ap.add_argument("-v", "--verbose", action="store_true", help="print side-by-side disassembly")
    ap.add_argument("--no-reloc", action="store_true", help="skip the relocation target check")
    args = ap.parse_args()
    # check.py's resolution (the data/functions name map on top of the demangled names) when its
    # tools are present; otherwise this module's own demangling, and without llvm-cxxfilt plain
    # fn_/g_unk_ symbol names, all a C-named object needs.
    try:
        import check
        by_name = check.csv_by_name(check.load_csv()[0])
        demangle(["_Z1fv"])
    except Exception as e:  # an import error, or llvm-cxxfilt missing
        check = None
        print(f"note: {e}; resolving fn_/g_unk_ symbol names only", file=sys.stderr)
    original = Original(args.version)
    total = matched = 0
    report = RelocReport()
    for obj in args.objects:
        functions = read_object(obj)
        codes = {f.symbol: f.code for f in functions}
        if check is not None:
            diffs, names, full_names, targets = check.diff_with_targets(functions, original, by_name)
        else:
            diffs, names, full_names = diff_functions(functions, original), {}, {}
            try:
                targets = object_resolver(functions, diffs)
            except OSError:
                targets = default_resolve
        for r in diffs:
            total += 1
            matched += r.matching
            status = "MATCH" if r.matching else f"{r.score:5.1%}"
            print(f"{status:>6}  {names.get(r.symbol, r.symbol)}  orig {r.orig_size} B, ours {r.our_size} B, "
                  f"{len(r.diff_insns)} differing insns")
            if r.matching and not args.no_reloc:
                rep = check_relocs(r, original, targets)
                report.merge(rep)
                for m in rep.mismatches:
                    sym = full_names.get(m.symbol, m.symbol)
                    print(f"  RELOC  {format_mismatch(m, strip_params(sym))}")
                if args.verbose:
                    for off, why in rep.notes:
                        print(f"  UNCHECKED  +{off:#x}  {why}")
            if args.verbose and not r.matching:
                print_side_by_side(r, original, codes[r.symbol])
    print(f"{matched}/{total} functions match")
    if not args.no_reloc:
        print(f"relocations: {sum(report.checked.values())} checked, {len(report.mismatches)} mismatched, "
              f"{sum(report.unchecked.values())} unchecked"
              + (" (" + ", ".join(f"{k} {v}" for k, v in sorted(report.unchecked.items())) + ")"
                 if report.unchecked else ""))
    return 0 if matched == total and not report.mismatches else 1


if __name__ == "__main__":
    sys.exit(main())
