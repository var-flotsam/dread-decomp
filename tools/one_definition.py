#!/usr/bin/env python3
"""One linker name, one body, one type: fail when src/ defines or declares a name the linker sees in two ways.

The second review's R2-12 (issue #1169). Two units defined a global inline `operator*(const CVector3D&, f32)`
with different return types (#1159): one linker name, two bodies. At -O2 both inlined away and nothing showed,
but a linker keeps one weak definition for every caller, and the other unit's callers would have read their
result from the wrong place. The port sweep's definitions report (tools/port_sweep.py) lists strong symbols
defined twice and fn_<addr> functions defined twice, but it reads -O2 objects and is a report, not a check.

This compiles every source under src/ for x86-64 Linux with the port sweep's compiler, headers and flags, but
at -O0, where nothing is inlined, so every inline function, template instance and inline variable a unit uses
is emitted as a weak definition. Each source is compiled to LLVM IR (text) and the IR to an object, so the
frontend runs once and both are read. It fails on:

  STRONG      a strong symbol defined in more than one object (a link error);
  BODIES      one linker name (an inline function, a template instance, an inline variable, a vtable) defined
              with two different bodies: the linker keeps one for every caller. Bodies are compared as their
              bytes with each relocation replaced by what it refers to, in a form that does not depend on where
              the unit put things: a symbol other units see by its name; a string or a constant in a mergeable
              section by its bytes; anything else of the unit's own (a file-static function or object, a local
              array's initial value copied from .rodata, a switch's jump table) by its bytes and, in turn, its
              own relocations, from the place referred to to the end of the object there (the symbol's size;
              else the next symbol or place referred to in that section; else the section's end);
  TYPES       one linker name declared or defined with two types across units, as the IR gives them: a
              function's return and parameter types (so a C++ name whose mangling is the same but whose return
              type differs, and an extern "C" function declared with other parameters), a variable's type (a
              global defined `int` and declared `float` elsewhere; an inline variable of two types; an array of
              one bound and of another; a vtable of three slots and of two). Types are compared as IR types
              with structures' names erased and their sizes kept (x86-64 layout, from each unit's own type
              definitions): scalars, arrays and their bounds, by-value structures in a return or a parameter as
              the ABI passes them (in registers, as a literal structure, or in memory, `sret`/`byval`, by size),
              structures by size, pointers as `ptr` (LLVM's pointers carry no pointee type). Which structure a
              name is (placeholder against real class names, two placeholders for one object) is
              struct_check.py's and the placeholder ratchet's (R2-13), not this check's. A variable of a literal
              structure type (a vtable, `{ [N x ptr] }`; a union's or a padded structure's initializer) is
              compared as a structure of its size. A variable declared as a structure no larger than its
              definition, when that is an aggregate (a structure, a union, an array; with no definition in src/,
              its largest aggregate declaration), matches it: a placeholder naming the members a unit uses,
              which reads nothing past the object's end (which placeholder is the right one is R2-13's); over a
              scalar definition it does not; a vtable, a VTT or a type_info is compared whole. A declaration of an array of unknown bound matches any bound
              of the same element; a structure a unit has opaque (declared, never defined) matches any size; an
              address-only declaration (`[0 x i8]`, an extern byte array of unknown bound) matches any type; and
              src/lifted/'s types are not compared (the semantic lift declares and defines each function and
              global with a generic type; its bodies are compared);
  SIGNATURES  one function address defined under more than one linker name: two signatures of one function,
              which no linker notices (each caller gets its own copy). A function is known by its placeholder
              (fn_<addr>, Unk_fn_<addr>), or by the member function name the function list (data/functions/)
              gives its address, so a placeholder beside the renamed function counts too.

What is not caught: two inline definitions whose machine code and IR types are the same but whose C++ types
differ (a function returning a pointer to one structure in one unit and to another in a second unit, with the
same bytes); a declaration whose IR type is the same as the definition's (`int` and `unsigned`, `T*` and `U*`,
two structures of different names or members but one size; a variable declared as a smaller structure than it
is defined); src/lifted/'s types. decl_check.py's
one-declaration rule covers fn_ and g_unk_ declarations at the source.

The objects that port/sample_duplicates.txt lists are left out, as port/CMakeLists.txt and tools/port_link.py
leave them out of the port: the frozen Phase 3 identification samples that define a function another source
also defines. A listed file that no longer duplicates any definition fails the check (STALE), so the list stays
what it says.

The findings already on main are listed in data/one_definition_known.csv (kind, name, count, sources, reason),
to be fixed in src/ and then deleted. A listed finding passes when the units `sources` lists define its name
exactly `count` ways (bodies, types, signatures or objects), grouped as the row groups them (the units of one
body, type or signature space-separated, the groups separated by ` | `); a listed unit that now defines it
another way, a listed unit gone, or fewer ways fail until the row is corrected or lowered, and a row whose name
is defined once now fails (STALE). A unit the row does not list *joins* the known row and passes, whatever body or
type it brings (JOINED, printed with the finding): while the port is on hold a byte match that inlines a known
name is never held for it (the 2026-12-15 friction audit, package 14; B30: three matches, 4.9 KB, and
0x710059de30 were held so). Add the unit to the row when convenient; nothing fails until then. A name not in the
list still fails, and so does a row that lists no units (it would pass every unit). --base REF compares the list
with REF's and fails when a row was added (a new name: fix the source instead), when the units a row listed at
REF are counted more ways than REF counted them (a listed unit's body or type changed), or when a row's count is
raised by more than the ways the units that joined it bring (a group of their own each); a row that gains units,
with the ways they bring, passes (JOINED), and so does a renamed unit. A revision git cannot read fails, and only
a revision without the file passes as having nothing to compare. With --only, only the files named are compiled,
so the rows' lower counts, missing units and stale rows are not judged (a row whose listed units the subset finds
more ways, or groups otherwise, still fails). A source that does not compile fails the run.

Objects and IR go to build/port/one_definition/<worktree>-<hash of its path>/ (one folder per worktree, so two
worktrees sharing build/ through a junction never read each other's objects; with --objects, elsewhere), the
report to stdout and, with --json, to a file. The default folder (about 550 MB) is removed at the end of a
compiling run unless --keep is given; an --objects folder is never removed. --no-compile checks objects already
built (by a run with --keep, or into --objects); a source with no object or no IR there is NOT COMPILED.

With --reuse (which keeps the folder), a source's IR and object from an earlier --reuse run are taken again, not
compiled, when everything that went into them is the same (reusable), in tools/check.py's way: the content of the
source and of every header it opened, nested and system ones too (clang -MD); where each name they include is found,
so a header added earlier in the search order counts (check.include_key); the commands of both steps; the compiler's
bytes, those of the shared libraries it loads, and what its driver makes of the commands (toolchain); this file's own
bytes; and those of the IR and the object themselves. Anything of that not known or not recorded: the source is
compiled. Only compiles are skipped: every IR and object is read and every name compared again in each run. Without
--reuse nothing is reused or recorded: that is the cold run. One --reuse run at a time holds a folder (a lock); let no
other run compile into it meanwhile, and move or link no folder of headers into place during one (its files keep
their old times, by which a run knows what changed under it). The
target is x86_64-linux-gnu whatever the host, so the objects are ELF on every system; standard library only (it
imports tools/port_sweep.py for the flags), but for --reuse, which needs what tools/check.py imports.

Usage:
  python tools/one_definition.py                         # compile src/ at -O0 and check
  python tools/one_definition.py --jobs 16 --json build/port/one_definition.json
  python tools/one_definition.py --keep                  # the same, keeping the objects
  python tools/one_definition.py --no-compile            # check the objects a run with --keep left
  python tools/one_definition.py --reuse                 # compile only the sources whose inputs changed
  python tools/one_definition.py --base origin/main      # the known list against the base's: no row or unit added
"""

from __future__ import annotations

import argparse
import bisect
import csv
import hashlib
import io
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import port_sweep  # noqa: E402
import changed_paths  # noqa: E402  (unquoted file lists)

ROOT = Path(__file__).resolve().parent.parent
TARGET = "x86_64-linux-gnu"
SAMPLE_DUPLICATES = ROOT / "port" / "sample_duplicates.txt"
FUNCTIONS = ROOT / "data" / "functions"
KNOWN_REL = "data/one_definition_known.csv"
KNOWN = ROOT / KNOWN_REL
KINDS = ("STRONG", "BODIES", "TYPES", "SIGNATURES")


def default_objects(root: Path = ROOT) -> Path:
    """build/port/one_definition/<worktree>-<hash of its path>: build/ is often a junction every worktree shares,
    so each worktree gets a folder of its own."""
    tag = hashlib.sha1(str(root.resolve()).lower().encode()).hexdigest()[:10]
    return root / "build" / "port" / "one_definition" / f"{root.name}-{tag}"


# ELF constants (System V gABI and the x86-64 psABI).
SHT_SYMTAB, SHT_RELA, SHT_NOBITS, SHT_SYMTAB_SHNDX = 2, 4, 8, 18
SHF_ALLOC, SHF_EXECINSTR, SHF_MERGE, SHF_STRINGS = 0x2, 0x4, 0x10, 0x20
STB_LOCAL, STB_GLOBAL, STB_WEAK, STB_GNU_UNIQUE = 0, 1, 2, 10
STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_SECTION, STT_FILE, STT_TLS = 0, 1, 2, 3, 4, 6
SHN_UNDEF, SHN_LORESERVE, SHN_XINDEX = 0, 0xff00, 0xffff
# PC-relative relocations. In an instruction the addend is the target's offset less the distance from the field
# to the end of the instruction (4 for the 32-bit field, more when an immediate follows it); in data, less the
# field's own distance from the start of the object (a jump table's entries).
PC_RELATIVE = {2, 4, 9, 24, 26, 41, 42}  # PC32, PLT32, GOTPCREL, PC64, GOTPC32, GOTPCRELX, REX_GOTPCRELX
DEPTH_LIMIT = 200  # unit-local objects followed from one definition, one inside another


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
    shndx: int  # the section index, SHN_XINDEX already resolved
    value: int
    size: int
    reserved: bool = False  # SHN_ABS, SHN_COMMON and the other reserved indexes

    @property
    def defined(self) -> bool:
        return self.shndx != SHN_UNDEF and not self.reserved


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
        elf = cls(data)
        if not shoff:
            return elf

        def header(i: int) -> tuple:
            return struct.unpack_from("<IIQQQQIIQQ", data, shoff + i * shentsize)

        # More than SHN_LORESERVE sections: the count is in section 0's size and the names' index in its link.
        first = header(0)
        if shnum == 0:
            shnum = first[5]
        if shstrndx == SHN_XINDEX:
            shstrndx = first[6]
        raw = []
        for i in range(shnum):
            name, typ, flags, _addr, off, size, link, info, _align, entsize = header(i)
            raw.append((name, typ, flags, off, size, link, info, entsize))
        strtab = raw[shstrndx]
        for name, typ, flags, off, size, link, info, entsize in raw:
            elf.sections.append(Section(cstring(data, strtab[3] + name), typ, flags, off, size, link, info, entsize))
        # A symbol whose section index is SHN_XINDEX has it in the SHT_SYMTAB_SHNDX section that links its table.
        extended: dict[int, Section] = {sec.link: sec for sec in elf.sections if sec.type == SHT_SYMTAB_SHNDX}
        for k, sec in enumerate(elf.sections):
            if sec.type != SHT_SYMTAB:
                continue
            names = elf.sections[sec.link]
            xsec = extended.get(k)
            for j in range(sec.size // 24):
                st_name, st_info, _other, shndx, value, size = struct.unpack_from("<IBBHQQ", data, sec.offset + j * 24)
                reserved = False
                if shndx == SHN_XINDEX:
                    if xsec is None:
                        raise ValueError(f"symbol {j} has an extended section index and the object has no"
                                         " SHT_SYMTAB_SHNDX section")
                    shndx, = struct.unpack_from("<I", data, xsec.offset + j * 4)
                elif shndx >= SHN_LORESERVE:
                    reserved = True
                elf.symbols.append(Symbol(cstring(data, names.offset + st_name) if st_name else "",
                                          st_info >> 4, st_info & 0xf, shndx, value, size, reserved))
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


def anonymous(sym: Symbol) -> bool:
    """A section's own symbol, or an assembler-local label (.L.str.1, .LCPI4_0: numbered per unit)."""
    return sym.type == STT_SECTION or not sym.name or (sym.bind == STB_LOCAL and sym.name.startswith(".L"))


def immediate_after(code: bytes, field_at: int) -> int:
    """The size of the immediate operand that follows an instruction's RIP-relative 32-bit displacement at
    `field_at` (0 when none): the opcodes the compiler uses with a memory operand and an immediate. Exact for
    those; any other instruction is taken to end with the field."""
    def at(i: int) -> int:
        return code[i] if 0 <= i < len(code) else -1
    modrm, op, esc, esc2 = at(field_at - 1), at(field_at - 2), at(field_at - 3), at(field_at - 4)
    if modrm < 0 or modrm & 0xc7 != 0x05:  # not mod 00, r/m 101: a call or jump's rel32, or no ModRM
        return 0
    if esc2 == 0x0f and esc == 0x3a:  # three-byte 0F 3A opcodes all take an imm8
        return 1
    if esc == 0x0f:
        return 1 if op in (0x70, 0xa4, 0xac, 0xba, 0xc2, 0xc4, 0xc5, 0xc6) else 0
    # One-byte opcodes; the 16-bit operand-size prefix (66, before any REX byte) halves a full immediate.
    rex = 0x40 <= esc <= 0x4f
    wide = 2 if (esc == 0x66 or (rex and esc2 == 0x66)) else 4
    reg = (modrm >> 3) & 7
    if op in (0x80, 0x82, 0x83, 0xc0, 0xc1, 0xc6, 0x6b):
        return 1
    if op in (0x81, 0xc7, 0x69):
        return wide
    if op == 0xf6 and reg in (0, 1):
        return 1
    if op == 0xf7 and reg in (0, 1):
        return wide
    return 0


class Digests:
    """Digests of an object's definitions, each in a form that does not depend on where the unit put things."""

    def __init__(self, elf: Elf):
        self.elf = elf
        self.memo: dict[tuple[int, int, int], str] = {}
        self.cyclic = False
        self.code: dict[int, bytes] = {}
        self.reloc_offsets = {k: [e[0] for e in v] for k, v in elf.relocs.items()}
        # Per section: the named symbols that can enclose a place (sorted by address, globals first at one
        # address), and every boundary an object there can end at.
        named: dict[int, list[Symbol]] = defaultdict(list)
        bounds: dict[int, set[int]] = defaultdict(set)
        for sym in elf.symbols:
            if not sym.defined or sym.type in (STT_SECTION, STT_FILE):
                continue
            bounds[sym.shndx].add(sym.value)
            if sym.name and not sym.name.startswith(".L"):
                named[sym.shndx].append(sym)
        for syms in named.values():
            syms.sort(key=lambda s: (s.value, s.bind == STB_LOCAL, s.name))
        self.named = dict(named)
        self.named_at = {k: [s.value for s in v] for k, v in named.items()}
        for shndx, entries in elf.relocs.items():
            if not 0 <= shndx < len(elf.sections) or not elf.sections[shndx].flags & SHF_ALLOC:
                continue
            for off, rtype, symidx, addend in entries:
                sym = elf.symbols[symidx] if symidx < len(elf.symbols) else None
                if sym is not None and sym.defined and anonymous(sym):
                    bounds[sym.shndx].add(self.place_of(shndx, off, rtype, sym, addend, off))
        self.bounds = {k: sorted(v) for k, v in bounds.items()}

    def place_of(self, shndx: int, off: int, rtype: int, sym: Symbol, addend: int, span_start: int) -> int:
        """The offset a relocation at `off` of section `shndx` refers to in its symbol's section."""
        at = sym.value + addend
        if rtype in PC_RELATIVE:
            sec = self.elf.sections[shndx]
            if sec.flags & SHF_EXECINSTR:
                if shndx not in self.code:
                    self.code[shndx] = self.elf.bytes_at(shndx, 0, sec.size)
                at += 4 + immediate_after(self.code[shndx], off)
            else:
                at -= off - span_start
        return at

    def enclosing(self, shndx: int, at: int) -> Symbol | None:
        """The named symbol `at` lies in: in code, the last function starting at or before it (a label inside a
        function, or a jump table's entry that points into it); in data, the object that covers it."""
        values = self.named_at.get(shndx)
        if not values:
            return None
        i = bisect.bisect_right(values, at) - 1
        if i < 0:
            return None
        while i > 0 and values[i - 1] == values[i]:
            i -= 1
        best = self.named[shndx][i]
        if self.elf.sections[shndx].flags & SHF_EXECINSTR or at < best.value + max(best.size, 1):
            return best
        return None

    def bound_after(self, shndx: int, at: int) -> int:
        size = self.elf.sections[shndx].size
        bounds = self.bounds.get(shndx, ())
        i = bisect.bisect_right(bounds, at)
        return min(bounds[i], size) if i < len(bounds) else size

    def place(self, shndx: int, at: int, stack: list) -> tuple:
        """What lies at offset `at` of a section, as a key that does not depend on the unit's layout."""
        sec = self.elf.sections[shndx]
        if sec.flags & SHF_STRINGS:
            tail = self.elf.bytes_at(shndx, at, sec.size)
            return ("string", sec.name, tail.split(b"\0", 1)[0])
        if sec.flags & SHF_MERGE and sec.entsize:
            return ("constant", sec.name, self.elf.bytes_at(shndx, at, sec.entsize))
        sym = self.enclosing(shndx, at)
        if sym is not None:
            if sym.bind != STB_LOCAL:
                return ("symbol", sym.name, at - sym.value)
            return ("local", at - sym.value, self.of_symbol(sym, stack))
        return ("data", sec.name, self.span(shndx, at, self.bound_after(shndx, at), stack))

    def target(self, shndx: int, off: int, rtype: int, symidx: int, addend: int, span_start: int,
               stack: list) -> tuple:
        sym = self.elf.symbols[symidx]
        if anonymous(sym):
            if not sym.defined:
                return ("section?", addend)
            return self.place(sym.shndx, self.place_of(shndx, off, rtype, sym, addend, span_start), stack)
        if sym.bind == STB_LOCAL:
            if not sym.defined:
                return ("local?", sym.name, addend)
            return ("local", addend, self.of_symbol(sym, stack))
        return ("symbol", sym.name, addend)

    def of_symbol(self, sym: Symbol, stack: list) -> str:
        end = sym.value + sym.size if sym.size else self.bound_after(sym.shndx, sym.value)
        return self.span(sym.shndx, sym.value, end, stack)

    def span(self, shndx: int, start: int, end: int, stack: list) -> str:
        """A digest of a section's bytes from `start` to `end` and of what their relocations refer to, followed
        through the unit's own objects (a cycle by its distance up the chain, so two units agree)."""
        key = (shndx, start, end)
        if key in self.memo:
            return self.memo[key]
        if key in stack:
            self.cyclic = True
            return f"cycle {len(stack) - stack.index(key)}"
        if len(stack) >= DEPTH_LIMIT:
            self.cyclic = True
            return "deep"
        outer, self.cyclic = self.cyclic, False
        stack.append(key)
        entries = self.elf.relocs.get(shndx, ())
        offsets = self.reloc_offsets.get(shndx, ())
        lo, hi = bisect.bisect_left(offsets, start), bisect.bisect_left(offsets, end)
        refs = [(off - start, rtype, self.target(shndx, off, rtype, symidx, addend, start, stack))
                for off, rtype, symidx, addend in entries[lo:hi]]
        stack.pop()
        h = hashlib.sha1()
        h.update(repr((end - start, self.elf.sections[shndx].type == SHT_NOBITS)).encode())
        h.update(self.elf.bytes_at(shndx, start, end - start))
        h.update(repr(refs).encode())
        digest = h.hexdigest()[:16]
        if not self.cyclic:  # a digest that met a cycle depends on where the chain started
            self.memo[key] = digest
        self.cyclic = self.cyclic or outer
        return digest

    def body(self, sym: Symbol) -> str:
        """A digest of a definition: its kind, size, bytes and normalised relocations."""
        h = hashlib.sha1()
        h.update(repr((sym.type, sym.size)).encode())
        h.update(self.span(sym.shndx, sym.value, sym.value + sym.size, []).encode())
        return h.hexdigest()[:16]


def definitions(elf: Elf) -> tuple[dict[str, str], dict[str, str], set[str]]:
    """(strong name -> body, weak name -> body, every function name defined, local ones included)."""
    strong: dict[str, str] = {}
    weak: dict[str, str] = {}
    functions: set[str] = set()
    digests = Digests(elf)
    for sym in elf.symbols:
        if not sym.name or not sym.defined or sym.type not in (STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_TLS):
            continue
        if sym.type == STT_FUNC:
            functions.add(sym.name)
        if sym.bind == STB_GLOBAL:
            strong[sym.name] = digests.body(sym)
        elif sym.bind in (STB_WEAK, STB_GNU_UNIQUE):
            weak[sym.name] = digests.body(sym)
    return strong, weak, functions


# LLVM IR: the type of each name a unit declares or defines.
LOCAL_LINKAGE = {"private", "internal"}
IR_NAME = re.compile(r'@("(?:[^"\\]|\\.)*"|[-a-zA-Z$._0-9]+)')
STRUCT_KEYWORD = re.compile(r'%(")?(?:struct|class|union)\.')
QUOTED_SUFFIX = re.compile(r'%"([^"]*?)(?:\.\d+)+"')
PLAIN_SUFFIX = re.compile(r'%([-a-zA-Z$._][-a-zA-Z$._0-9]*?)(?:\.\d+)+(?![-a-zA-Z$._0-9])')
TYPE_ATTRIBUTES = ("sret(", "byval(", "inalloca(", "preallocated(")
ANY_BOUND = re.compile(r"^\[0 x ")
BOUNDED = re.compile(r"^\[\d+ x ")
ADDRESS_ONLY = "[0 x i8]"
# A structure's name in a normalised type, with the size the unit gives it (`#24`; `#?` when the unit has it
# opaque); the shape keeps the size and erases the name.
STRUCT_NAME = re.compile(r'(?:%"[^"]*"|%[-a-zA-Z$._][-a-zA-Z$._0-9]*)(#(?:\d+|\?))?')
RAW_STRUCT = re.compile(r'%"(?:[^"\\]|\\.)*"|%[-a-zA-Z$._][-a-zA-Z$._0-9]*')
SIZE_MARK = re.compile(r"#(\d+|\?)")
# x86-64 System V: each IR scalar's size and alignment in bytes.
SCALARS = {"i1": (1, 1), "i8": (1, 1), "i16": (2, 2), "i32": (4, 4), "i64": (8, 8), "i128": (16, 16),
           "half": (2, 2), "bfloat": (2, 2), "float": (4, 4), "double": (8, 8), "x86_fp80": (16, 16),
           "fp128": (16, 16), "ptr": (8, 8)}
# The semantic lift's units declare and define each function and global with a generic type (an integer or pointer
# return whatever the function returns, a byte array): scaffolding that shrinks to zero (docs/HANDOFF.md), whose
# about 1,400 disagreements with the hand-written signatures would each be a known row to delete as the lift
# shrinks. Their types are not compared; their bodies are.
LIFTED = "src/lifted/"
VARIABLE_PREFIX = 1 << 16  # characters of a variable's line read: its type comes before any initializer


class Layouts:
    """The size and alignment of each IR type of one module, from its `%name = type ...` lines (x86-64)."""

    def __init__(self, defs: dict[str, str] | None = None):
        self.defs = defs or {}
        self.memo: dict[str, tuple[int, int] | None] = {}

    def of(self, t: str, depth: int = 0) -> tuple[int, int] | None:
        """(size, alignment) of a type; None when it is opaque or not understood."""
        t = t.strip()
        if t in SCALARS:
            return SCALARS[t]
        if t.startswith("ptr"):
            return 8, 8
        if depth > 64:
            return None
        m = re.fullmatch(r"i(\d+)", t)
        if m:
            size = (int(m.group(1)) + 7) // 8
            align = 1
            while align < min(size, 16):
                align *= 2
            return -(-size // align) * align, align
        if t.startswith("%"):
            if t not in self.memo:
                self.memo[t] = None  # a type that contains itself by value has no size
                body_ = self.defs.get(t)
                self.memo[t] = None if body_ is None or body_ == "opaque" else self.of(body_, depth + 1)
            return self.memo[t]
        packed = t.startswith("<{")
        if packed or t.startswith("{"):
            inner = t[2:-2] if packed else t[1:-1]
            off, align = 0, 1
            for f in (split_top(inner) if inner.strip() else []):
                got = self.of(f, depth + 1)
                if got is None:
                    return None
                s, a = got
                if not packed:
                    off = -(-off // a) * a
                    align = max(align, a)
                off += s
            return -(-off // align) * align, align
        m = re.fullmatch(r"([\[<])(\d+) x (.*)[\]>]", t)
        if m:
            got = self.of(m.group(3), depth + 1)
            if got is None:
                return None
            n, (s, a) = int(m.group(2)), got
            if m.group(1) == "[":
                return n * s, a
            size = n * s
            align = 1
            while align < size:
                align *= 2
            return -(-size // align) * align, align
        return None

    def size(self, t: str) -> str:
        got = self.of(t)
        return "?" if got is None else str(got[0])

    def annotate(self, t: str) -> str:
        """`t` with each named structure followed by its size: `%struct.Foo#24`."""
        return RAW_STRUCT.sub(lambda m: f"{m.group(0)}#{self.size(m.group(0))}", t)


def type_definitions(text: str) -> dict[str, str]:
    """A module's named types: `%struct.Foo = type { i32, ptr }` gives `%struct.Foo` -> `{ i32, ptr }`."""
    defs: dict[str, str] = {}
    for line in io.StringIO(text):
        if line.startswith("%") and " = type " in line:
            name, _, body_ = line.rstrip("\n").partition(" = type ")
            defs[name] = body_.strip()
    return defs


def ir_name(token: str) -> str:
    """An IR global's name without its quotes and escapes."""
    if not token.startswith('"'):
        return token
    body_ = token[1:-1]
    return re.sub(r"\\([0-9A-Fa-f]{2})", lambda m: chr(int(m.group(1), 16)), body_)


def top_tokens(text: str) -> list[str]:
    """`text` split at whitespace outside brackets and quotes: `range(i32 0, 2) { i64, i64 }` is two tokens."""
    out, cur, depth, quoted = [], [], 0, False
    for ch in text:
        if quoted:
            cur.append(ch)
            if ch == '"':
                quoted = False
            continue
        if ch == '"':
            quoted = True
        elif ch in "([{<":
            depth += 1
        elif ch in ")]}>":
            depth = max(0, depth - 1)
        elif ch.isspace() and depth == 0:
            if cur:
                out.append("".join(cur))
                cur = []
            continue
        cur.append(ch)
    if cur:
        out.append("".join(cur))
    return out


def split_top(text: str, sep: str = ",") -> list[str]:
    """`text` split at `sep` outside brackets and quotes."""
    out, cur, depth, quoted = [], [], 0, False
    for ch in text:
        if quoted:
            cur.append(ch)
            if ch == '"':
                quoted = False
            continue
        if ch == '"':
            quoted = True
        elif ch in "([{<":
            depth += 1
        elif ch in ")]}>":
            depth = max(0, depth - 1)
        elif ch == sep and depth == 0:
            out.append("".join(cur).strip())
            cur = []
            continue
        cur.append(ch)
    tail = "".join(cur).strip()
    if tail or out:
        out.append(tail)
    return out


def closing(text: str, start: int) -> int:
    """The index of the bracket that closes the one at `start`, quotes skipped; len(text) when none."""
    depth, quoted = 0, False
    for i in range(start, len(text)):
        ch = text[i]
        if quoted:
            quoted = ch != '"'
            continue
        if ch == '"':
            quoted = True
        elif ch in "([{<":
            depth += 1
        elif ch in ")]}>":
            depth -= 1
            if depth == 0:
                return i
    return len(text)


def norm_type(t: str) -> str:
    """An IR type in a form two units agree on: struct, class and union names alike, and without the `.N` the
    IR adds to a name another type in the same unit already has."""
    t = STRUCT_KEYWORD.sub(lambda m: "%" + (m.group(1) or ""), t)
    t = QUOTED_SUFFIX.sub(r'%"\1"', t)
    return PLAIN_SUFFIX.sub(r"%\1", t)


def leading_type(tokens: list[str]) -> str:
    """The type a value's tokens start with (`ptr addrspace(1)` kept together)."""
    if not tokens:
        return ""
    t = tokens[0]
    if len(tokens) > 1 and tokens[1].startswith("addrspace("):
        t += " " + tokens[1]
    return t


def ir_function(line: str, layouts: Layouts | None = None) -> tuple[str, str, bool] | None:
    """(name, type, declared) of a `define` or `declare` line; None for a unit-local function or an LLVM
    intrinsic. With the module's layouts, each structure carries its size (an `sret` or `byval` structure)."""
    m = IR_NAME.search(line)
    if not m:
        return None
    head = top_tokens(line[line.index(" ") + 1:m.start()])
    if LOCAL_LINKAGE & set(head):
        return None
    name = ir_name(m.group(1))
    if name.startswith("llvm."):
        return None
    ret = head[-1] if head else ""
    if ret.startswith("addrspace(") and len(head) > 1:
        ret = head[-2] + " " + ret
    params = []
    if m.end() < len(line) and line[m.end()] == "(":
        inner = line[m.end() + 1:closing(line, m.end())]
        for p in split_top(inner):
            tokens = top_tokens(p)
            if not tokens:
                continue
            kept = [leading_type(tokens)] + [t for t in tokens[1:] if t.startswith(TYPE_ATTRIBUTES)]
            params.append(" ".join(kept))
    t = f"{ret} ({', '.join(params)})"
    return name, norm_type((layouts or Layouts()).annotate(t)), line.startswith("declare ")


def ir_variable(line: str, layouts: Layouts | None = None) -> tuple[str, str, bool] | None:
    """(name, type, declared) of a global variable's line; None for a unit-local one or an alias. A variable of a
    literal structure type (a vtable, `{ [N x ptr] }`; a definition whose initializer is a union's or a padded
    structure's) has no structure name to compare, so it stands as a structure of its size:
    `%"{ [3 x ptr] }"#24`. With the module's layouts, each named structure carries its size."""
    m = IR_NAME.match(line)
    if not m or not line.startswith(" = ", m.end()):
        return None
    tokens = top_tokens(split_top(line[m.end() + 3:VARIABLE_PREFIX])[0])
    if LOCAL_LINKAGE & set(tokens):
        return None
    for i, tok in enumerate(tokens):
        if tok in ("global", "constant"):
            t = leading_type(tokens[i + 1:])
            break
    else:
        return None  # an alias or an ifunc: its target is compared
    name = ir_name(m.group(1))
    if name.startswith("llvm.") or not t:
        return None
    if t[0] in "[{<" and closing(t, 0) != len(t) - 1:
        return None  # a type longer than the part of the line read: not compared
    declared = "external" in tokens[:i] or "extern_weak" in tokens[:i]
    layouts = layouts or Layouts()
    if t.startswith(("{", "<{")):
        literal = norm_type(layouts.annotate(t)).replace('"', "'")
        return name, f'%"{literal}"#{layouts.size(t)}', declared
    return name, norm_type(layouts.annotate(t)), declared


def ir_module(text: str) -> tuple[dict[str, str], set[str]]:
    """Each name an IR module declares or defines that other units can see, to its normalised type; and the
    names of those it only declares."""
    types: dict[str, str] = {}
    declared: set[str] = set()
    layouts = Layouts(type_definitions(text))
    for line in io.StringIO(text):
        if line.startswith(("define ", "declare ")):
            got = ir_function(line.rstrip("\n"), layouts)
        elif line.startswith("@"):
            got = ir_variable(line.rstrip("\n"), layouts)
        else:
            continue
        if got:
            types[got[0]] = got[1]
            if got[2]:
                declared.add(got[0])
    return types, declared


def ir_types(text: str) -> dict[str, str]:
    return ir_module(text)[0]


@dataclass
class Unit:
    source: str
    strong: dict[str, str]
    weak: dict[str, str]
    functions: set[str]
    types: dict[str, str] = field(default_factory=dict)
    declared: set[str] = field(default_factory=set)  # the names of `types` the unit declares and does not define


def ir_path(obj: Path) -> Path:
    return obj.with_suffix(".ll")


def read_unit(source: str, obj: Path, ir: Path | None = None) -> Unit:
    strong, weak, functions = definitions(Elf.parse(obj.read_bytes()))
    ir = ir or ir_path(obj)
    types, declared = ir_module(ir.read_text(encoding="utf-8", errors="replace")) if ir.is_file() else ({}, set())
    return Unit(source, strong, weak, functions, types, declared)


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


def shape(t: str) -> str:
    """A type with every structure's name erased and its size kept: what TYPES compares (which structure a name
    is, placeholder or real, is struct_check.py's and the placeholder ratchet's business; how many bytes it has is
    the linker's)."""
    return STRUCT_NAME.sub(lambda m: "%T" + (m.group(1) or ""), t)


def flexible(k: str) -> bool:
    """A shape that stands for more than one: a structure the unit has opaque (`#?`), an array of unknown bound."""
    return "#?" in k or bool(ANY_BOUND.match(k))


def matches(k: str, u: str) -> bool:
    """Whether shape `k`, read with its unknowns (an opaque structure's size, an array's unknown bound), can be
    shape `u`."""
    head = ""
    if ANY_BOUND.match(k):
        head, k = r"\[\d+ x ", k[len("[0 x "):]
    pattern = head + "".join(r"#(?:\d+|\?)" if p == "#?" else re.escape(p) for p in re.split(r"(#\?)", k))
    return re.fullmatch(pattern, u) is not None


STRUCTURE_SHAPE = re.compile(r"%T#(\d+)")


def shape_size(k: str) -> int | None:
    """The size in bytes of a shape (its structures by their kept sizes); None when it has none."""
    m = STRUCTURE_SHAPE.fullmatch(k)
    if m:
        return int(m.group(1))
    if "#?" in k or " (" in k:
        return None
    sizes = Layouts({f"%T#{n}": f"[{n} x i8]" for n in set(re.findall(r"%T#(\d+)", k))}).of(k)
    return None if sizes is None else sizes[0]


def distinct_types(per: dict[str, list[str]], defined: set[str] | None = None, view: bool = False
                   ) -> dict[str, list[str]]:
    """The types one name has (type -> sources), one entry per shape: types that differ only in structure names
    (of one size) are one entry, shown as `A / B`; an address-only declaration (`[0 x i8]`, the lifted code's
    form for a global it only takes the address of) matches any type; a structure the unit has opaque matches one
    of any size, and a declaration of an array of unknown bound (`[0 x T]`) an array of the same element with a
    bound. With `view` (a variable, not a vtable), a declaration as a structure no larger than an aggregate
    definition (a structure, a union or an array; `defined`: the types some unit defines; with none, the largest
    aggregate declaration) matches it: a placeholder that names the members a unit uses, which reads nothing past
    the object's end. Over a scalar definition it does not."""
    defined = defined or set()
    names: dict[str, set[str]] = defaultdict(set)
    srcs: dict[str, set[str]] = defaultdict(set)
    defs: set[str] = set()
    for t, s in per.items():
        k = shape(t)
        names[k].add(t)
        srcs[k].update(s)
        if t in defined:
            defs.add(k)

    def merge(k: str, into: str) -> None:
        names[into] |= names.pop(k)
        srcs[into] |= srcs.pop(k)
        if k in defs:
            defs.add(into)

    for k in sorted(names, key=lambda k: (k == ADDRESS_ONLY, flexible(k), k), reverse=True):
        if len(names) < 2:
            break
        if k == ADDRESS_ONLY:
            del names[k], srcs[k]
        elif flexible(k):
            others = sorted((u for u in names if u != k and matches(k, u)), key=lambda u: (flexible(u), u))
            if others:
                merge(k, others[0])
    if view and len(names) > 1:
        sized = {k: shape_size(k) for k in names}
        # Only an aggregate (a structure, a union, an array) has members a placeholder can name a part of: a
        # structure declared over a scalar (`int` defined, `struct { float f; }` declared) is two types.
        candidates = [k for k in names if sized[k] is not None and (k in defs or not defs)
                      and (STRUCTURE_SHAPE.fullmatch(k) or k.startswith("["))]
        if candidates:
            ref = max(candidates, key=lambda k: (sized[k], k))
            for k in sorted(names):
                if (k != ref and k not in defs and STRUCTURE_SHAPE.fullmatch(k) and sized[k] <= sized[ref]):
                    merge(k, ref)
    return {" / ".join(sorted(names[k])): sorted(srcs[k]) for k in sorted(names)}


def find(units: list[Unit], demangled: dict[str, str], addresses: dict[str, str] | None = None) -> list[dict]:
    """The findings over a set of units: STRONG, BODIES, TYPES and SIGNATURES, each with the sources involved.
    `addresses` (function_addresses) places functions with real names; without it only fn_<addr> names are."""
    findings: list[dict] = []
    strong_in: dict[str, list[str]] = defaultdict(list)
    bodies: dict[str, dict[str, list[str]]] = defaultdict(lambda: defaultdict(list))
    types: dict[str, dict[str, list[str]]] = defaultdict(lambda: defaultdict(list))
    defined: dict[str, set[str]] = defaultdict(set)
    for u in units:
        for name in u.strong:
            strong_in[name].append(u.source)
        for name, digest in {**u.weak, **u.strong}.items():
            bodies[name][digest].append(u.source)
        if u.source.startswith(LIFTED):
            continue  # no types compared (see LIFTED); its bodies are, above
        for name, t in u.types.items():
            types[name][t].append(u.source)
            if name not in u.declared:
                defined[name].add(t)
    for name, srcs in sorted(strong_in.items()):
        if len(srcs) > 1:
            findings.append({"kind": "STRONG", "name": name, "sources": sorted(srcs)})
    for name, per in sorted(bodies.items()):
        if len(per) > 1 and len(strong_in.get(name, ())) <= 1:
            groups = sorted(sorted(s) for s in per.values())
            findings.append({"kind": "BODIES", "name": name, "sources": sorted(s for g in groups for s in g),
                             "groups": groups})
    for name, per in sorted(types.items()):
        if len(per) > 1:
            # A variable's type has no parameter list; a vtable, a VTT or a type_info (`_ZT`) is compared whole.
            view = not name.startswith("_ZT") and not any(" (" in t for t in per)
            per = distinct_types(per, defined.get(name), view)
        if len(per) > 1:
            findings.append({"kind": "TYPES", "name": name, "sources": sorted({s for v in per.values() for s in v}),
                             "types": {t: sorted(s) for t, s in sorted(per.items())}})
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
    """How many ways a finding defines its name: bodies (BODIES), types (TYPES), signatures (SIGNATURES),
    objects (STRONG)."""
    if finding["kind"] == "BODIES":
        return len(finding["groups"])
    if finding["kind"] == "TYPES":
        return len(finding["types"])
    if finding["kind"] == "SIGNATURES":
        return len(finding["symbols"])
    return len(finding["sources"])


def finding_groups(finding: dict) -> list[frozenset[str]]:
    """A finding's units, grouped by what they agree on: one group per body (BODIES), type (TYPES) or linker name
    (SIGNATURES); all of a STRONG finding's units are one group."""
    if finding["kind"] == "BODIES":
        groups = finding["groups"]
    elif finding["kind"] == "TYPES":
        groups = list(finding["types"].values())
    elif finding["kind"] == "SIGNATURES":
        groups = list(finding["symbols"].values())
    else:
        groups = [finding["sources"]]
    return [frozenset(g) for g in groups]


def format_groups(groups) -> str:
    """The known list's `sources` field: each group's units space-separated, the groups separated by ` | `."""
    return " | ".join(" ".join(sorted(g)) for g in sorted(groups, key=lambda g: sorted(g)))


def parse_known(text: str) -> dict[tuple[str, str], dict]:
    """data/one_definition_known.csv's text: (kind, name) -> {count, sources, groups, reason}. `groups` are the
    units the finding involves, grouped by what they agree on (format_groups); `sources` their union. Both are
    None for a list written before the column. A row that lists no units is refused (SystemExit): every unit would
    join it (judge), so it would pass any finding of its name."""
    out = {}
    for r in csv.DictReader(io.StringIO(text)):
        field_ = r.get("sources")
        groups = None if field_ is None else [frozenset(g.split()) for g in field_.split("|") if g.strip()]
        if groups == []:
            raise SystemExit(f"one definition: {KNOWN_REL}: the row {r['kind']} {r['name']} lists no units; list the "
                             "units that define it (`sources`), or delete the row")
        out[(r["kind"], r["name"])] = {"count": int(r["count"]), "reason": r["reason"], "groups": groups,
                                       "sources": None if groups is None else set().union(*groups)}
    return out


def known(path: Path | None = None) -> dict[tuple[str, str], dict]:
    """data/one_definition_known.csv: (kind, name) -> {count, sources, reason}."""
    path = path or KNOWN
    if not path.is_file():
        return {}
    return parse_known(path.read_text(encoding="utf-8"))


def restricted(kind: str, groups: list[frozenset[str]], units: set[str]) -> tuple[int, list[frozenset[str]]]:
    """(how many ways, their groups) of a finding's or a row's groups seen through `units` alone: what the units a
    known row lists do, whatever units joined it since (a STRONG finding counts its objects)."""
    kept = [g & units for g in groups if g & units]
    return (len(set().union(*kept)) if kind == "STRONG" else len(kept)), kept


def joined(finding: dict, rows: dict[tuple[str, str], dict]) -> list[str]:
    """The units of a finding that its known row does not list: they join the row and pass (none for a name not in
    the list, or a row written before the `sources` column)."""
    row = rows.get((finding["kind"], finding["name"]))
    if row is None or row.get("sources") is None:
        return []
    return sorted(set(finding["sources"]) - row["sources"])


def judge(findings: list[dict], rows: dict[tuple[str, str], dict], partial: bool = False) -> list[str]:
    """Per finding, why it fails ("" when its row in the known list covers it). A row's count is the number of ways
    the units it lists define the name and its groups how they agree; the units it lists defining the name more
    ways, or grouped otherwise, fails, and so do fewer ways or a listed unit gone, so that the row is lowered and no
    slack is left. A unit the row does not list joins it and passes (joined(); the module docstring). `partial` (a
    run over some of the sources) passes fewer. A row written before the `sources` column is judged by its count."""
    out = []
    for f in findings:
        row = rows.get((f["kind"], f["name"]))
        if row is None:
            out.append("not in the known list")
            continue
        if row.get("sources") is None:
            n = count(f)
            out.append(f"{n} now, the known list says {row['count']}" if n > row["count"] else
                       f"{n} now: lower its row's count from {row['count']} to {n}" if n < row["count"] and not partial
                       else "")
            continue
        listed = row["sources"]
        n, groups = restricted(f["kind"], finding_groups(f), listed)
        if not listed:   # parse_known refuses such a row; one built otherwise is no wildcard either
            out.append("its row lists no units: list the units that define it")
        elif n > row["count"]:
            out.append(f"the units its row lists define it {n} ways now, the known list says {row['count']}")
        elif listed - set(f["sources"]) and not partial:
            out.append("take off its row: " + " ".join(sorted(listed - set(f["sources"]))))
        elif n < row["count"] and not partial:
            out.append(f"{n} now: lower its row's count from {row['count']} to {n}")
        elif row.get("groups") is not None and not grouped_alike(groups, row["groups"], partial):
            out.append("its listed units are grouped otherwise now: " + format_groups(groups))
        else:
            out.append("")
    return out


def grouped_alike(found: list[frozenset[str]], listed: list[frozenset[str]], partial: bool) -> bool:
    """Whether a finding groups its units as its row does: the same groups, or in a partial run each found group
    inside its own listed group."""
    if not partial:
        return set(found) == set(listed)
    homes = []
    for g in found:
        home = next((i for i, h in enumerate(listed) if g <= h), None)
        if home is None:
            return False
        homes.append(home)
    return len(set(homes)) == len(homes)


def stale_rows(rows: dict[tuple[str, str], dict], findings: list[dict], partial: bool = False) -> list[tuple[str, str]]:
    """The known list's rows no finding has (none in a partial run, which may leave a row's sources out)."""
    if partial:
        return []
    found = {(f["kind"], f["name"]) for f in findings}
    return sorted(key for key in rows if key not in found)


def brought(kind: str, groups: list[frozenset[str]], listed: set[str]) -> int:
    """How many ways the units a row gained bring to it: its groups with none of the units it `listed` before
    (a body, type or signature of their own), or for a STRONG row its objects beyond the listed ones."""
    if kind == "STRONG":
        return len(set().union(*groups) - listed)
    return sum(1 for g in groups if not g & listed)


def ratchet(base: dict[tuple[str, str], dict], head: dict[tuple[str, str], dict]) -> tuple[list[str], list[str]]:
    """(failures, joins) of the known list against the base's. A new row fails (a new name: fix the source instead),
    and so does a row whose units the base's row listed are counted more ways now than the base counted them (one
    of them defines the name another way), or whose count is above the base's by more than the ways its joining
    units bring (brought(); the count is read as written, never only from the groups). A row that gains units, with
    whatever ways they bring, is a join and passes: a renamed unit is one too (the module docstring). A row on
    either side written before the `sources` column is judged by its count."""
    failures, joins = [], []
    for key, row in sorted(head.items()):
        old = base.get(key)
        if old is None:
            failures.append(f"{key[0]} {key[1]}: a new row ({row['count']}); fix the source instead")
            continue
        if old.get("sources") is None or row.get("sources") is None:
            if row["count"] > old["count"]:
                failures.append(f"{key[0]} {key[1]}: count raised from {old['count']} to {row['count']}")
            continue
        ways, _ = restricted(key[0], row["groups"] or [], old["sources"])
        allowed = old["count"] + brought(key[0], row["groups"] or [], old["sources"])
        if ways > old["count"]:
            failures.append(f"{key[0]} {key[1]}: the units it listed are counted {ways} ways now, {old['count']} at "
                            "the base (one of them defines it another way)")
        elif row["count"] > allowed:
            failures.append(f"{key[0]} {key[1]}: count raised from {old['count']} to {row['count']}, and the units "
                            f"that joined it bring {allowed - old['count']} ways (at most {allowed})")
        added = sorted(row["sources"] - old["sources"])
        if added:
            joins.append(f"{key[0]} {key[1]}: joined by {' '.join(added)}"
                         + (f" (count {old['count']} -> {row['count']})" if row["count"] != old["count"] else ""))
    return failures, joins


def _git(*args: str) -> subprocess.CompletedProcess:
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, encoding="utf-8")


def known_at(ref: str) -> str | None:
    """The known list's text at a git revision; None when the revision does not have the file. Any other git
    failure stops the run."""
    try:   # listed unquoted (tools/changed_paths.py), as every other file list is
        listed = changed_paths.files(ROOT, ref, (KNOWN_REL,))
    except RuntimeError as e:
        raise SystemExit(f"one definition --base: git ls-tree {ref} failed: {e}")
    if KNOWN_REL not in listed:
        return None
    r = _git("show", f"{ref}:{KNOWN_REL}")
    if r.returncode != 0:
        raise SystemExit(f"one definition --base: git show {ref}:{KNOWN_REL} failed: {r.stderr.strip()}")
    return r.stdout


def base_check(ref: str) -> int:
    """--base: the working tree's known list against the merge base of `ref` and HEAD (`ref` itself when git
    cannot find one, as in a shallow clone)."""
    if _git("rev-parse", "--verify", "--quiet", f"{ref}^{{commit}}").returncode != 0:
        raise SystemExit(f"one definition --base: no commit {ref}")
    mb = _git("merge-base", ref, "HEAD")
    fork = mb.stdout.strip() if mb.returncode == 0 and mb.stdout.strip() else ref
    base_text = known_at(fork)
    head = known()
    if base_text is None:
        print(f"one definition --base: {KNOWN_REL} is new against {fork[:12]} ({len(head)} rows): nothing to compare")
        return 0
    base = parse_known(base_text)
    failures, joins = ratchet(base, head)
    for line in failures:
        print("RAISED     " + line)
    for line in joins:
        print("JOINED     " + line)
    lowered = sum(1 for k, r in base.items() if k not in head or head[k]["count"] < r["count"])
    print(f"one definition --base: {len(head)} rows, {len(failures)} added or raised, {len(joins)} joined, {lowered} "
          f"lowered or removed, against {fork[:12]}")
    return 1 if failures else 0


def rel(path: Path) -> str:
    return port_sweep.rel(path)


def demangle_all(units: list[Unit]) -> dict[str, str]:
    """Every mangled name the units define or declare, demangled by llvm-cxxfilt (else c++filt). SIGNATURES
    needs it, so a run with neither stops instead of reporting each constructor's variants as two signatures."""
    import hostenv  # noqa: E402
    names = {n for u in units for n in (*u.strong, *u.weak, *u.functions, *u.types) if n.startswith("_Z")}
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
    """The port sweep's flags for x86-64 Linux, with -O0 for -O2, writing LLVM IR (text) instead of an object."""
    host = ["-O0" if f == "-O2" else f for f in port_sweep.HOST_FLAGS if f != "-c"]
    out = [f"--target={TARGET}", *host, "-S", "-emit-llvm", *port_sweep.DIAG_FLAGS, "-ferror-limit=1"]
    out += port_sweep.stdlib_flags("project", TARGET)
    out += port_sweep.project_includes()
    if port_sweep.RUNTIME_INCLUDE.is_dir():
        out += ["-I", str(port_sweep.RUNTIME_INCLUDE)]
    return out


# The IR to an object: code generation only, so only the target, the optimisation level and the relocation model;
# and each function and object in a section of its own, so that every call and reference between two of a unit's
# own functions is a relocation the digest follows (within one section the assembler resolves a call itself and
# leaves only a distance, which says nothing of the callee's content).
CODEGEN_FLAGS = [f"--target={TARGET}", "-O0", "-fPIC", "-ffunction-sections", "-fdata-sections", "-c", "-w",
                 "-Wno-override-module"]


REUSED = "reused"   # compile_one's messages for a source it did not compile


def toolchain(cxx: str, fl: list[str]) -> str | None:
    """--reuse: what goes into every compile besides its inputs, as a digest: both steps' commands as the driver
    expands them (`-###`: its version, a configuration file's flags, the folders of CPATH and the like); the bytes
    of the compiler, of the program its driver runs and, where `ldd` lists them (not on Windows, whose LLVM is one
    file), of the shared libraries that loads; and the bytes of this file and of the two it takes the flags and the
    records from. None (nothing is reused or recorded) when any of it cannot be read."""
    import check  # noqa: E402  (its compile cache's key; only --reuse needs it and what it imports)
    h = hashlib.sha256()
    files = {__file__, port_sweep.__file__, check.__file__, shutil.which(cxx) or cxx}
    try:
        for step in ([*fl, "-x", "c++"], [*CODEGEN_FLAGS, "-x", "ir"]):
            r = subprocess.run([cxx, *step, "-###", "-o", os.devnull, "-"], capture_output=True, text=True, cwd=ROOT,
                               stdin=subprocess.DEVNULL)
            run = re.findall(r'^ "([^"]+)" "-cc1"', r.stderr, re.M)
            if r.returncode != 0 or len(run) != 1:
                return None
            files.add(run[0].replace("\\\\", "\\"))
            h.update(r.stderr.encode() + b"\0")
            if sys.platform != "win32":
                r = subprocess.run(["ldd", run[0]], capture_output=True, text=True)
                if r.returncode != 0 or "not found" in r.stdout:
                    return None
                files.update(re.findall(r"(/\S+) \(0x", r.stdout))
    except OSError:
        return None
    for f in sorted(files):
        d = check.digest(Path(f))
        if d is None:
            return None
        h.update(f"{f}\n{d}\n".encode())
    return h.hexdigest()


def record_path(obj: Path) -> Path:
    return obj.with_name(obj.name + ".inputs.json")


def reusable(cmd: list[str], tools: str, src: Path, obj: Path) -> bool:
    """--reuse: whether the IR and the object at `obj` are what compiling `src` now would give (record's file)."""
    import check  # noqa: E402
    try:
        m = json.loads(record_path(obj).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return False
    return (m.get("cmd") == cmd and m.get("tools") == tools and check.key_path(str(src)) in m["inputs"]
            and check.digest(obj) == m["object"] and check.digest(ir_path(obj)) == m["ir"]
            and all(d is not None and check.input_digest(check.input_file(p)) == d for p, d in m["inputs"].items())
            and check.include_key(cmd, m["inputs"]) == m["includes"])


def record(cmd: list[str], tools: str, obj: Path, dep: Path, start_ns: int) -> None:
    """--reuse: writes down what went into the IR and the object at `obj`, for reusable. Nothing when an input or a
    lookup of one cannot be recorded, or when an input or a file such a lookup finds was changed or added after the
    run's start (`start_ns`, less a second for a file system's coarse clock): the compile may have seen it otherwise
    than this does."""
    import check  # noqa: E402
    try:
        inputs = {check.key_path(p) for p in check.depfile_inputs(dep.read_text(encoding="utf-8"))}
        dep.unlink()
        # Read first, dated after: a change in between has a new time.
        digests = {p: check.input_digest(check.input_file(p)) for p in inputs}
        includes = check.include_key(cmd, inputs)
        if not inputs or includes is None:
            return
        found = {f for p in inputs for line in check.found_by(p, check.search_path(cmd))[0].split("\n")
                 for f in line.split("\t")[1:]}
        for f in inputs | found:
            st = os.stat(check.input_file(f))
            if max(st.st_mtime_ns, st.st_ctime_ns) >= start_ns - 10**9:
                return
    except OSError:
        return
    m = {"cmd": cmd, "tools": tools, "inputs": digests, "includes": includes, "object": check.digest(obj),
         "ir": check.digest(ir_path(obj))}
    if None not in (*digests.values(), m["object"], m["ir"]):
        check.write_json(record_path(obj), m)


def compile_one(cxx: str, fl: list[str], src: Path, obj_dir: Path, time_limit: float | None,
                tools: str | None = None, start_ns: int = 0) -> tuple[Path, int, str]:
    """A source to IR (port_sweep.compile_one with the IR flags), then the IR to an object. With `tools` (--reuse:
    toolchain's digest), neither when what is there is reusable: REUSED for the messages."""
    obj = port_sweep.obj_path(src, obj_dir)
    ll = ir_path(obj)
    if tools and reusable([cxx, *fl], tools, src, obj):
        return src, 0, REUSED
    for stale in (record_path(obj), obj, ll):
        if stale.is_file():
            stale.unlink()
    obj.parent.mkdir(parents=True, exist_ok=True)
    dep = obj.with_suffix(".d")
    cmd = [cxx, *fl, rel(src), "-o", str(ll), *(["-MD", "-MF", str(dep)] if tools else [])]
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace", cwd=ROOT,
                           timeout=time_limit)
        if r.returncode != 0:
            return src, r.returncode, r.stderr
        r = subprocess.run([cxx, *CODEGEN_FLAGS, str(ll), "-o", str(obj)], capture_output=True, text=True,
                           encoding="utf-8", errors="replace", cwd=ROOT, timeout=time_limit)
    except subprocess.TimeoutExpired:
        return src, 1, f"{rel(src)}:1: fatal error: the compiler did not finish in {time_limit:g} s"
    except OSError as e:
        return src, 1, f"{rel(src)}:1: fatal error: cannot run the compiler: {e}"
    if tools and r.returncode == 0:
        record([cxx, *fl], tools, obj, dep, start_ns)
    return src, r.returncode, r.stderr


def first_error(stderr: str) -> str:
    for line in stderr.splitlines():
        if "error" in line:
            return line.strip()[:200]
    lines = [ln.strip() for ln in stderr.splitlines() if ln.strip()]
    return lines[0][:200] if lines else "no output"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--cxx", default=None, help="clang++ (default: as the port sweep, $CXX or clang++ on PATH)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4, help="parallel compiles")
    ap.add_argument("--objects", default=None,
                    help="object directory (default build/port/one_definition/<worktree>-<hash>)")
    ap.add_argument("--no-compile", action="store_true",
                    help="check the objects already in --objects (or the default folder of a run with --keep)")
    ap.add_argument("--keep", action="store_true",
                    help="keep the default object folder after a compiling run (it is removed otherwise)")
    ap.add_argument("--reuse", action="store_true",
                    help="keep the objects and compile only the sources whose inputs changed since an earlier --reuse"
                         " run (without it, a cold run)")
    ap.add_argument("--only", action="append", default=[],
                    help="regex on the source path (repeatable); the known list's lower counts and stale rows are not"
                         " judged")
    ap.add_argument("--json", default=None, help="write the findings here too")
    ap.add_argument("--time-limit", type=float, default=600, help="seconds one compile step may take (default 600)")
    ap.add_argument("--base", default=None,
                    help="only compare data/one_definition_known.csv with REF's: fail on a row added, or on the units a"
                         " row listed counted more ways; a unit added to a row joins it and passes")
    args = ap.parse_args()

    if args.base:
        return base_check(args.base)
    if not args.reuse:
        return run(args)
    from dread import runlock  # noqa: E402
    try:
        with runlock.RunLock(Path(args.objects) if args.objects else default_objects(), "one_definition.py --reuse",
                             wait=0, worktree=ROOT, name="one_definition.lock", export=False):
            return run(args)
    except runlock.Busy as e:
        print(e, flush=True)
        return runlock.EXIT_BUSY


def run(args: argparse.Namespace) -> int:
    partial = bool(args.only)
    srcs = port_sweep.sources(args.only)
    obj_dir = Path(args.objects) if args.objects else default_objects()
    failed: dict[str, str] = {}
    if not args.no_compile:
        start_ns = time.time_ns()
        cxx = args.cxx or port_sweep.host_cxx()
        cxx = shutil.which(cxx) or cxx   # (a full path: check.py's key takes a bare name for a file of the repository)
        fl = flags()
        tools = toolchain(cxx, fl) if args.reuse else None
        print(f"one definition: {len(srcs)} sources at -O0, target {TARGET}, {port_sweep.compiler_version(cxx)},"
              f" {args.jobs} jobs, objects in {obj_dir}", flush=True)
        with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
            results = list(pool.map(lambda s: compile_one(cxx, fl, s, obj_dir, args.time_limit or None, tools, start_ns),
                                    srcs))
        if args.reuse:
            print(f"one definition: {sum(1 for _, code, err in results if err is REUSED)} sources reused, the rest"
                  " compiled" + ("" if tools else " (the compiler could not be identified)"), flush=True)
        failed = {port_sweep.rel(s): first_error(err) for s, code, err in results if code != 0}
    units: list[Unit] = []
    for s in srcs:
        source = port_sweep.rel(s)
        obj = port_sweep.obj_path(s, obj_dir)
        if source in failed:
            continue
        if not obj.is_file():
            failed[source] = f"no object at {obj}"
            continue
        if not ir_path(obj).is_file():
            failed[source] = f"no IR at {ir_path(obj)}"
            continue
        units.append(read_unit(source, obj))
    demangled = demangle_all(units)
    listed = sample_duplicates()
    left_out = set(listed)
    addresses = function_addresses()
    findings = find([u for u in units if u.source not in left_out], demangled, addresses)
    stale = [] if partial else stale_samples(units, listed, demangled, addresses)

    rows = known()
    verdicts = judge(findings, rows, partial)

    print(f"{len(units)} objects read, {len(failed)} sources not compiled,"
          f" {len(left_out & {u.source for u in units})} left out as port/sample_duplicates.txt lists"
          + ("; a partial run (--only): lower counts and stale rows not judged" if partial else ""))
    for src, why in sorted(failed.items()):
        print(f"NOT COMPILED {src}: {why}")
    for f, verdict in zip(findings, verdicts):
        joins = [] if verdict else joined(f, rows)
        label = f["kind"] if verdict else "joined" if joins else "known"
        print(f"{label:10s} {f['kind'] + ' ' if not verdict else ''}{f['name']}  {demangled.get(f['name'], f['name'])}"
              + (f"  ({verdict})" if verdict else "")
              + (f"  (units its row does not list, which join it: {' '.join(joins)})" if joins else ""))
        if f["kind"] == "BODIES":
            for i, group in enumerate(f["groups"], 1):
                print(f"             body {i}: " + "  ".join(group))
        elif f["kind"] == "TYPES":
            for t, srcs_ in f["types"].items():
                print(f"             {t}: " + "  ".join(srcs_))
        elif f["kind"] == "SIGNATURES":
            for sym, srcs_ in f["symbols"].items():
                print(f"             {demangled.get(sym, sym)}: " + "  ".join(srcs_))
        else:
            print("             " + "  ".join(f["sources"]))
    gone = stale_rows(rows, findings, partial)
    for kind, name in gone:
        print(f"STALE      {kind} {name}  is in {rel(KNOWN)} but defined once now: delete its row")
    for src in stale:
        print(f"STALE      {src}  is listed in port/sample_duplicates.txt but duplicates no definition: take it off the list")
    failing = [f for f, v in zip(findings, verdicts) if v]
    counts = {k: sum(1 for f in failing if f["kind"] == k) for k in KINDS}
    joins = sum(1 for f, v in zip(findings, verdicts) if not v and joined(f, rows))
    print("one definition: " + ", ".join(f"{k} {v}" for k, v in counts.items())
          + f", STALE {len(stale) + len(gone)}, NOT COMPILED {len(failed)};"
            f" {len(findings) - len(failing)} known ({rel(KNOWN)}), {joins} of them joined by units their row does"
            " not list")
    if args.json:
        out = Path(args.json)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(json.dumps({"objects": len(units), "not_compiled": failed, "left_out": sorted(left_out),
                                   "partial": partial,
                                   "findings": [dict(f, verdict=v, joined=[] if v else joined(f, rows))
                                                for f, v in zip(findings, verdicts)],
                                   "stale_samples": stale, "stale_known": [list(k) for k in gone], "counts": counts},
                                  indent=1) + "\n", encoding="utf-8")
    if not args.no_compile and not args.keep and not args.reuse and not args.objects:
        # The default folder holds about 550 MB of IR and objects per worktree, under a build/ often shared.
        shutil.rmtree(obj_dir, ignore_errors=True)
        print(f"one definition: removed {obj_dir} (--keep keeps it for --no-compile)")
    return 1 if failing or stale or gone or failed else 0


if __name__ == "__main__":
    sys.exit(main())
