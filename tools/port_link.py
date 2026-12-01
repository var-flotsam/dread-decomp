#!/usr/bin/env python3
"""Link every object of the port into one relocatable file and report what is missing.

Milestone M1 of docs/PORT_PLAN.md starts with the whole-program link: the objects of the compile-only
sweep (tools/port_sweep.py, build/port/sweep/) and of the vendored libraries main links statically
(lib/lua and lib/dlmalloc, compiled here as C++ with buildcfg.LUA_FLAGS, as the matching build and
tools/sigmatch.py compile them), linked with `ld.lld -r` into one relocatable object,
build/port/link/dread_game.o. The link succeeds (a duplicate symbol is a real problem and fails the
run) and leaves a set of undefined symbols, which this tool sorts by what each one needs:

  FUNCTION ALIAS   the address is defined under another symbol: a different parameter list (the
                   declaration debt of hand-written files), a namespace (gen_lift declares callees
                   as callee::fn_<addr>; gen_clones, gen_statics and hand files use others), or a
                   real name (a template instantiation tagged with the address). A --defsym alias
                   resolves it. Whether the reference is called or only has its address taken comes
                   from its relocations (a PLT32 is a call; a GOT or absolute entry is an address);
                   for the calls, the parameter lists of the reference and the definition are
                   compared by x86-64 argument class (integer or pointer against float or double by
                   value, which travel in different registers): the sub-classes say which aliases
                   are safe and which need the declaration fixed. A called alias whose classes
                   differ (class_mismatch) is not emitted: the call gets a trap of its own
                   (dread_port_mismatched_call) so it fails at the call instead of computing with
                   the wrong register; --alias-mismatch emits the alias anyway. When several
                   templates carry one address's tag, one returning a class by value (an inline
                   helper Clang 18 kept out of line, such as refl_MakePrimitiveType<G> beside the
                   getter refl_GetPrimitiveType<G>) is taken last: its hidden result pointer would
                   take the caller's first argument register.
  MISSING FUNCTION an address in data/functions/ with no definition at all, by status: the lifter's
                   coverage work (U) and the matching queue. Each gets a trap thunk that reports the
                   address (port/runtime/src/missing.cpp).
  IMPORT           an SDK or C library function `main` imports (`<EXTERNAL>::` in the CSV),
                   referenced through its 4-byte thunk's fn_<addr> name: an nn:: name aliases to the
                   runtime's function when port/runtime defines one (else a trap, listed under
                   "runtime stub needed"); a C library name becomes a jump to the host's function.
  DATA             g_unk_<addr>/unk_<addr> globals and those data/global_names.csv names: the game's
                   .data, .rodata and .bss, which the port maps from the user's dump at their
                   original addresses; each is defined as
                   that absolute address. The ones referenced PC-relatively (R_X86_64_PC32: the
                   declarations with visibility("hidden")) are counted, since they tie the final
                   image to within 2 GB of the game's addresses.
  VTABLE           vtables, VTTs and typeinfo of classes whose virtual functions are not all defined.
  STANDARD LIBRARY std::, operator new/delete, __cxa_*, compiler-rt builtins and C names: the host's,
                   even where data/functions/ lists the copy statically linked into main (status L).
                   That includes the L functions reached by address whose CSV name is a C library
                   or allocation operator name (fn_7100083c00 = operator delete, free, ...), and the
                   ones HOST_BY_ADDRESS lists from the sources (fn_7100000250 = __cxa_atexit): a
                   jump to the host's function, not a trap.
  NN RUNTIME       nn:: functions called by their real name (the sources that include the SDK
                   headers): the runtime defines them, or has to.
  NAMED WITHOUT ADDRESS  a name that resolves to no address (UnkIdTable::UnkIdTable(), ...): it
                   needs an fn_<addr> name or a data/functions/ name before anything can resolve it.

Symbols resolve to addresses as tools/check.py does. A definition: fn_<addr> anywhere in the mangled
symbol (asmdiff.NAME_RE; this is how a template instantiation tagged UnkRefl_fn_<addr> counts as
that function), else its demangled name unique in data/functions/. A reference: the demangled name
without its parameter list (asmdiff.strip_params) when it is fn_/g_unk_/unk_<addr> in any namespace
(asmdiff.TARGET_RE) or a global's name in data/global_names.csv (asmdiff.name_address), else a name
unique in data/functions/ (check.csv_by_name). A symbol whose only mention of the address is a
function pointer (`&fn_<addr>` in a template argument) defines nothing at that address: it is neither
an alias target nor coverage of the boot slice.

The boot slice (tools/callgraph.py: every function reachable from nnMain by direct calls, imports
apart) is reported by coverage: defined, defined but reached through an alias only, host (the
standard library's by address, above), or none, by status and bytes. <out>/boot_missing.csv lists the
functions without a definition by callers in the slice: the lifter's coverage worklist and the
matching queue.

With --lifted <dir> (tools/port_lift.py's output, build/port/lifted/), the semantic lifts join the
game: link 1L, <out>/dread_game_lifted.o = dread_game.o + <dir>/obj/fn_<addr>.o, leaving out any lift
whose address the sources now define (a stale lift: the tool says so, and also when the manifest's
generator sources differ from the checked-out ones). A lift the manifest marks `"overrides":
"src/lifted/<file>.cpp"` replaces that byte-identical lift instead, which on AArch64 relies on argument registers
an x86-64 compile drops: link 1L then takes the sweep's objects again with a copy of that file's
object (<out>/overrides/) where the address's definitions are local (llvm-objcopy), so references
to the address are aliased to the semantic lift. The boot slice is reported twice, without the
lifts (boot_missing.csv, still the lifter's worklist) and with them (a `lifted` column;
<out>/boot_unlifted.csv lists what is still missing), and everything after it (aliases, traps, the
second link) works on the lifted link. Semantic lifts never count as matching: tools/check.py and
tools/progress.py never see them.

A second relocatable link, <out>/dread_whole.o, takes dread_game.o, the runtime's objects (compiled
here with the sweep's flags, so the tool does not depend on the CMake build), the trap thunks
(<out>/traps.s) and the aliases (<out>/aliases.rsp). Its residue, the undefined symbols left, is
what the port still has to provide outside this mechanism: vtables, the host's standard library,
names without an address, runtime stubs not written yet.

Names without an address in them come from two places: tools/port_addresses.py (--addresses: the
address the byte-matching callers reach each name at) and port/bindings.tsv (--bindings: the
constructors and destructors it cannot place, by hand; read_bindings, merge_bindings).

Outputs under <out> (default build/port/link/): runtime/*.o, lib/*.o, objects.rsp, dread_game.o, aliases.rsp,
traps.s, traps.o, dread_whole.o, boot_missing.csv and link.json (everything the report prints, with
the full lists); with --lifted also objects_lifted.rsp, dread_game_lifted.o and boot_unlifted.csv, and
with overrides objects_overridden.rsp and overrides/ (the patched objects). Every output is rebuilt on every run. Exit status 0 unless a link fails (1).
Standard library plus the project's own tools: port_sweep (flags, sources, own_name), asmdiff
(demangle, strip_params, NAME_RE, TARGET_RE), check (load_csv, csv_by_name), callgraph (the boot
slice). Needs clang++, ld.lld and llvm-nm (next to the compiler, or on PATH; llvm-objdump there too
for the call/address split), llvm-cxxfilt (tools/hostenv.py) and build/ghidra_export/<version>/
for the slice.

Usage:
  python tools/port_link.py --version 2.1.0                      # build/port/sweep -> build/port/link
  python tools/port_link.py --version 2.1.0 --objects build/port/sweep --out build/port/link
  python tools/port_link.py --version 2.1.0 --cxx /usr/bin/clang++ --target x86_64-linux-gnu --system-stdlib
  python tools/port_link.py --version 2.1.0 --alias-mismatch     # emit the class_mismatch aliases instead of traps
  python tools/port_link.py --version 2.1.0 --no-libraries       # without lib/lua and lib/dlmalloc (the first M1 run)
  python tools/port_link.py --version 2.1.0 --lifted build/port/lifted   # with tools/port_lift.py's semantic lifts
"""

from __future__ import annotations

import argparse
import bisect
import csv
import hashlib
import json
import re
import shutil
import subprocess
import sys
import time
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import asmdiff  # noqa: E402
import build_libvpx  # noqa: E402
import buildcfg  # noqa: E402
import callgraph  # noqa: E402
import check  # noqa: E402
import hostenv  # noqa: E402
import port_sweep  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
SAMPLE_DUPLICATES = ROOT / "port" / "sample_duplicates.txt"  # shared with port/CMakeLists.txt
TU_MAP = ROOT / "data" / "tu_map.csv"  # tools/tu_map.py: the units and their static initialisers
RUNTIME_SRC = ROOT / "port" / "runtime" / "src"
NVN_DIR = ROOT / "port" / "nvn"  # the NVN shim over Vulkan (M2), linked with --nvn
ADDRESSES = ROOT / "build" / "port" / "addresses.json"  # tools/port_addresses.py
ABI_ARGS = ROOT / "build" / "port" / "abi_args.json"  # tools/abi_facts.py --export-json
BINDINGS = ROOT / "port" / "bindings.tsv"  # constructors and destructors placed by hand (read_bindings)
# The executable's base. The compiled game code reaches 5,467 data symbols PC-relatively, from
# 0x71015af379 to 0x7172a112e8, so its code must lie within 2 GB of both ends: between about
# 0x70f2a12000 and the image's start at 0x7100000000 (214 MiB), or above the .bss (235 MiB). Above:
# Linux starts the brk heap a random distance after the executable, and below the image it landed
# inside it (0x7116e6c000), which the data loader then could not map.
IMAGE_BASE = 0x7173000000
MAIN_SRC = ROOT / "port" / "main.cpp"
RUNTIME_INCLUDE = port_sweep.RUNTIME_INCLUDE
# The vendored libraries main links statically (status L in data/functions/), as tools/sigmatch.py's
# LIBRARIES lists them: all of lib/lua (built as C++, as the game builds Lua) and dlmalloc through
# mspace.c (the game's settings; it includes malloc.c). port/CMakeLists.txt compiles the same files.
LIBRARY_SOURCES = [*sorted((ROOT / "lib" / "lua").glob("*.c")), ROOT / "lib" / "dlmalloc" / "mspace.c"]
LIBRARY_FLAGS = ["-x", "c++", *buildcfg.LUA_FLAGS]
TRAP = "dread_port_missing_function"  # port/runtime/src/missing.cpp, declared in dread_port.h
MISMATCH_TRAP = "dread_port_mismatched_call"  # same file: a called alias whose argument classes differ
# Library code the port stands in for silently (the owner's decision, 2026-10-28): every function in
# the range that src/ does not define (status L or U) becomes a stub that returns zero (integer and
# float results; a function returning through x8 leaves the caller's buffer as it was) instead of a
# trap. A semantic lift in the range is left out, so the library never runs half real, half stubbed.
# nn::atk, the statically linked sound middleware, so the game runs without sound until M4.
SILENT_RANGES = ((0x71012046C0, 0x7101238000, "nn::atk"),)
SILENT_BODY = ["\txorl\t%eax, %eax", "\txorps\t%xmm0, %xmm0", "\tret"]


def silent_range(addr: int | None) -> str:
    """The SILENT_RANGES library `addr` lies in, or ''."""
    for lo, hi, name in SILENT_RANGES:
        if addr is not None and lo <= addr < hi:
            return name
    return ""
IMPORT_PREFIX = callgraph.IMPORT_PREFIX

# llvm-nm symbol kinds. Uppercase W/V are weak definitions; lowercase w/v are weak undefined.
CODE_KINDS = frozenset("TtW")
DATA_KINDS = frozenset("DdBbRrVGgSsu")
UNDEF_KINDS = frozenset("Uwv")
# Relocation types against a symbol: a call (or tail jump) through the PLT, or its address (a GOT
# entry under -fPIC, a PC-relative reference to a hidden symbol, an absolute word in data).
CALL_RELOCS = frozenset({"R_X86_64_PLT32"})
ADDRESS_RELOCS = frozenset({"R_X86_64_REX_GOTPCRELX", "R_X86_64_GOTPCRELX", "R_X86_64_GOTPCREL", "R_X86_64_64",
                            "R_X86_64_PC32", "R_X86_64_32", "R_X86_64_32S", "R_X86_64_PC64", "R_X86_64_GOTPC32"})
DATA_NAME = re.compile(r"(?:^|::)(?:g_unk|unk)_[0-9a-f]{10}$")


def is_data_name(name: str) -> bool:
    """A global's name: g_unk_/unk_<addr> in any namespace, or a name data/global_names.csv gives."""
    return bool(DATA_NAME.search(name)) or asmdiff.global_names.address(name) is not None

C_IDENT = re.compile(r"^[A-Za-z_]\w*$")
VTABLE_PREFIXES = ("vtable for ", "VTT for ", "construction vtable for ", "typeinfo for ", "typeinfo name for ")
STDLIB_PREFIXES = ("std::", "operator new", "operator delete", "__cxa_", "__cxxabiv1::", "__gxx_personality",
                   "__stack_chk", "__dso_handle", "__tls_get_addr")
# C library names the game's code calls directly or through import thunks. An unmangled name that
# resolves to nothing, or to a copy statically linked into main (status L), is the host's when it
# is listed here or starts with `__` (a C runtime or compiler-rt builtin). `_setjmp`/`_longjmp` are what
# glibc's setjmp macro expands to in the natively built lib/lua (its error handling).
C_LIBRARY = frozenset("""
abort exit atexit free malloc calloc realloc posix_memalign aligned_alloc
memcpy memmove memset memcmp memchr strlen strnlen strcmp strncmp strcpy strncpy strcat strncat strchr strrchr
strstr strtok strdup strerror strtol strtoul strtoll strtoull strtod strtof atoi atol atof
wcslen wcscpy wcsncpy wcscmp wcsncmp wcscat wmemcpy wmemset wmemmove wcschr wcsstr
printf fprintf sprintf snprintf vprintf vfprintf vsnprintf swprintf puts putchar fputs fputc fwrite fread fopen fclose
fflush fseek ftell sscanf vsscanf qsort bsearch rand srand abs labs llabs
toupper tolower isalpha isdigit isalnum isspace isupper islower isprint isxdigit setjmp longjmp _setjmp _longjmp getenv
sinf cosf tanf asinf acosf atanf atan2f sinhf coshf tanhf expf exp2f logf log2f log10f powf sqrtf cbrtf fmodf
floorf ceilf roundf truncf fabsf fminf fmaxf hypotf ldexpf frexpf modff copysignf sincosf nanf
sin cos tan asin acos atan atan2 sinh cosh tanh exp exp2 log log2 log10 pow sqrt cbrt fmod floor ceil round
trunc fabs fmin fmax hypot ldexp frexp modf copysign sincos nan
pthread_mutex_lock pthread_mutex_unlock pthread_mutex_init pthread_mutex_destroy pthread_self pthread_create
pthread_join pthread_detach pthread_key_create pthread_getspecific pthread_setspecific sched_yield
clock_gettime gettimeofday time localtime localtime_r gmtime mktime nanosleep usleep sleep bcmp mmap munmap mprotect
fseeko ftello
sigaction sigaltstack sigemptyset signal raise strsignal backtrace backtrace_symbols_fd
stdin stdout stderr errno environ
clearerr feof ferror fgets freopen fscanf getc ungetc setvbuf tmpfile tmpnam remove rename system
clock difftime strftime setlocale localeconv strcoll strcspn strpbrk iscntrl ispunct
""".split())
# A status-L function reached by its fn_<addr> name whose CSV name is one of these is the host's
# too (a jump thunk, as for an import): the allocation operators by their Itanium mangled names
# (operator new(unsigned long), operator new[](unsigned long), operator delete(void*),
# operator delete[](void*)), and any C_LIBRARY name as itself.
HOST_OPERATORS = {"operator new": "_Znwm", "operator new[]": "_Znam",
                  "operator delete": "_ZdlPv", "operator delete[]": "_ZdaPv"}
# Status-L functions the CSV still names fn_<addr> but the sources identify as a C or C++ runtime
# function, with the header that says so: the same jump to the host's function.
HOST_BY_ADDRESS = {
    0x7100000250: ("__cxa_atexit", "C++"),  # include/base/UnkAtExit.h: every static initialiser registers through it
}
PC_RELATIVE = "R_X86_64_PC32"  # a PC-relative reference to a hidden symbol (no GOT)
# A by-value parameter that goes in an integer register (or is a pointer, reference, array or
# function pointer). Anything else named by value is an aggregate or enum: its class is unknown
# without the type's definition.
SCALAR_RE = re.compile(
    r"^(?:const |volatile )*(?:(?:un)?signed(?: (?:char|short|int|long|long long|__int128))?|bool|char|short|int"
    r"|long|long long|wchar_t|char8_t|char16_t|char32_t|__int128|decltype\(nullptr\)|std::nullptr_t)"
    r"(?: const| volatile)*$")
FLOAT_RE = re.compile(r"^(?:const |volatile )*(?:float|double)(?: const| volatile)*$")
SIGNATURE_ORDER = ["same", "same_with_this", "ref_more_args", "ref_fewer_args", "unmangled_definition", "class_mismatch"]
ABI_ORDER = ["address_taken_only", *SIGNATURE_ORDER]
ABI_NOTE = {
    "address_taken_only": "the reference only takes the address (tables, function pointers), never calls: the signature is not involved",
    "same": "same count and class per position: safe",
    "same_with_this": "the reference passes the object as its first argument, the definition is a member: safe",
    "ref_more_args": "the reference passes extra arguments, which the definition ignores: safe",
    "ref_fewer_args": "the definition reads arguments the reference does not pass: check",
    "unmangled_definition": "the definition is an unmangled (extern \"C\" or asm alias) name: unknown",
    "class_mismatch": "a float or double argument against an integer or pointer one: wrong register, unsafe"
                      " (trapped unless --alias-mismatch)",
}
CLASS_ORDER = ["function_alias", "missing_function", "import", "data", "vtable", "stdlib", "nn_runtime",
               "named_without_address"]
CLASS_TITLE = {
    "function_alias": "FUNCTION ALIAS (defined under another symbol)",
    "missing_function": "MISSING FUNCTION (no definition at all)",
    "import": "IMPORT (<EXTERNAL>:: in data/functions/)",
    "data": "DATA (g_unk_/unk_ globals: the dump's segments)",
    "vtable": "VTABLE / VTT / typeinfo",
    "stdlib": "STANDARD LIBRARY (the host's)",
    "nn_runtime": "NN RUNTIME (nn:: by name)",
    "named_without_address": "NAMED WITHOUT ADDRESS",
}


@dataclass
class Definition:
    kind: str  # llvm-nm kind
    symbol: str
    demangled: str
    rule: str  # fn_in_symbol | csv_name
    tag: str  # own (the symbol's own name is fn_<addr>) | tag (an identifier carries it) | pointer (&fn_<addr> only)


@dataclass
class Entry:
    """One undefined symbol and what it needs."""
    symbol: str
    demangled: str
    cls: str
    sub: str = ""
    signature: str = ""  # function_alias: the signature verdict (SIGNATURE_ORDER), also when only the address is taken
    address: int | None = None
    status: str = ""
    name: str = ""
    size: int = 0
    target: str = ""  # --defsym target: a mangled symbol or 0x<address> (a function alias keeps it for the report even when trapped)
    trap: int | None = None  # a trap thunk with this address
    trap_fn: str = TRAP  # the runtime function the trap thunk jumps to
    jump: str = ""  # a jump thunk to this host symbol (a C name, or a mangled allocation operator)
    flags: list[str] = field(default_factory=list)
    candidates: int = 0  # distinct definitions the alias chose from
    pc_relative: int = 0  # data: R_X86_64_PC32 relocations against the symbol
    silent: bool = False  # a trapped function in SILENT_RANGES: the thunk returns zero instead


def rel(path: Path | str) -> str:
    return port_sweep.rel(path)


def port_lift_blob(path: str) -> str:
    """Git's blob hash of a repository file (tools/port_lift.py records its sources' in the manifest)."""
    data = (ROOT / path).read_bytes()
    return hashlib.sha1(b"blob %d\0" % len(data) + data).hexdigest()


def find_tool(cxx: str, name: str) -> str | None:
    """A binutil next to the compiler (as named, or where its symlink leads: /usr/bin/clang++ is
    /usr/lib/llvm-18/bin's on Ubuntu, which holds all of LLVM's tools), else on PATH."""
    exe = Path(shutil.which(cxx) or cxx)
    for d in dict.fromkeys((exe.parent, exe.resolve().parent)):
        cand = d / (name + exe.suffix)
        if cand.is_file():
            return str(cand)
    return shutil.which(name)


def quote(path: Path) -> str:
    """A path for a response file: forward slashes (no escaping in either quoting style), quoted."""
    return '"' + path.as_posix() + '"'


def read_sample_duplicates() -> list[str]:
    """port/sample_duplicates.txt: repository-relative sources left out of the link (and of
    dread_game in port/CMakeLists.txt); blank lines and # comments ignored."""
    if not SAMPLE_DUPLICATES.is_file():
        return []
    out = []
    for line in SAMPLE_DUPLICATES.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line and not line.startswith("#"):
            out.append(line)
    return out


def read_bindings(path: Path) -> dict[str, int]:
    """port/bindings.tsv: mangled symbol -> address, for the constructors and destructors
    tools/port_addresses.py cannot place. Blank lines and # comments ignored; a malformed row or a
    symbol listed twice is an error."""
    out: dict[str, int] = {}
    for n, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        cols = line.split("\t")
        if len(cols) < 2 or not cols[0].startswith("_Z") or not re.fullmatch(r"0x[0-9a-fA-F]+", cols[1]):
            raise SystemExit(f"{rel(path)}:{n}: expected <mangled symbol>\\t0x<address>\\t<what>")
        if cols[0] in out:
            raise SystemExit(f"{rel(path)}:{n}: {cols[0]} is listed twice")
        out[cols[0]] = int(cols[1], 16)
    return out


def merge_bindings(known: dict[str, int], bindings: dict[str, int], rows: dict[str, dict]
                   ) -> tuple[dict[str, int], dict[str, list[str]]]:
    """`known` with the bindings added. A binding tools/port_addresses.py already places at the same
    address is redundant; one it places elsewhere is left out (the matched code wins); one whose
    address starts no function in data/functions/ is left out. Returns (merged, symbols by reason)."""
    merged = dict(known)
    notes: dict[str, list[str]] = defaultdict(list)
    for sym, a in sorted(bindings.items()):
        if sym in known:
            notes["redundant" if known[sym] == a else "placed elsewhere by matched code"].append(sym)
            continue
        if f"0x{a:010x}" not in rows:
            notes["not a function start"].append(sym)
            continue
        merged[sym] = a
        notes["bound"].append(sym)
    return merged, notes


def collect_objects(objects_dir: Path, duplicates: list[str]) -> tuple[list[Path], list[str], list[str]]:
    """The sweep object of every src/**/*.cpp: (objects, sources without one, duplicates left out)."""
    objs, missing, skipped = [], [], []
    dups = set(duplicates)
    for src in port_sweep.sources([]):
        r = rel(src)
        if r in dups:
            skipped.append(r)
            continue
        obj = port_sweep.obj_path(src, objects_dir)
        if obj.is_file():
            objs.append(obj)
        else:
            missing.append(r)
    return objs, missing, skipped


def compile_runtime(cxx: str, flags: list[str], out_dir: Path) -> list[Path]:
    out_dir.mkdir(parents=True, exist_ok=True)
    objs = []
    for src in sorted(RUNTIME_SRC.glob("*.cpp")):
        obj = out_dir / (src.stem + ".o")
        r = subprocess.run([cxx, *flags, str(src), "-o", str(obj)], capture_output=True, text=True,
                           encoding="utf-8", errors="replace", cwd=ROOT)
        if r.returncode != 0:
            raise SystemExit(f"runtime: {rel(src)} does not compile:\n{r.stderr}")
        objs.append(obj)
    return objs


def vulkan_include(given: str | None) -> Path | None:
    """The Khronos Vulkan headers the NVN shim compiles against: `given`, else the newest pinned copy
    tools/fetch_toolchains.py fetched (vulkan-headers-<ver> in the tool cache, as port/CMakeLists.txt
    finds it), else None."""
    if given:
        return Path(given)
    found = sorted((hostenv.cache_dir() / "tools").glob("vulkan-headers-*/include"),
                   key=lambda p: [int(x) for x in re.findall(r"\d+", p.parent.name)])
    found = [p for p in found if re.fullmatch(r"vulkan-headers-[\d.]+", p.parent.name)]
    return found[-1] if found else None


def compile_nvn(cxx: str, flags: list[str], vk_include: Path, out_dir: Path) -> list[Path]:
    """The NVN shim (port/nvn/src) with the runtime's flags, its own headers and the Vulkan headers.
    Its `nvnBootstrapLoader` is the game's one NVN import; the executable then links the system's
    Vulkan loader (-lvulkan), which the port's Vulkan image has (port/docker/vulkan)."""
    out_dir.mkdir(parents=True, exist_ok=True)
    inc = ["-I", str(NVN_DIR / "include"), "-isystem", str(vk_include)]
    objs = []
    for src in sorted((NVN_DIR / "src").glob("*.cpp")):
        obj = out_dir / (src.stem + ".o")
        r = subprocess.run([cxx, *flags, *inc, str(src), "-o", str(obj)], capture_output=True, text=True,
                           encoding="utf-8", errors="replace", cwd=ROOT)
        if r.returncode != 0:
            raise SystemExit(f"nvn: {rel(src)} does not compile:\n{r.stderr}")
        objs.append(obj)
    return objs


def compile_libraries(cxx: str, flags: list[str], out_dir: Path) -> list[Path]:
    """The vendored libraries (LIBRARY_SOURCES) with the sweep's flags plus LIBRARY_FLAGS, one object
    per source, named <library>_<stem>.o."""
    out_dir.mkdir(parents=True, exist_ok=True)
    objs = []
    for src in LIBRARY_SOURCES:
        obj = out_dir / f"{src.parent.name}_{src.stem}.o"
        r = subprocess.run([cxx, *flags, *LIBRARY_FLAGS, str(src), "-o", str(obj)], capture_output=True,
                           text=True, encoding="utf-8", errors="replace", cwd=ROOT)
        if r.returncode != 0:
            raise SystemExit(f"library: {rel(src)} does not compile:\n{r.stderr}")
        objs.append(obj)
    return objs


def nm_symbols(nm: str, path: Path) -> list[tuple[str, str]]:
    """(kind, mangled name) for every symbol of one object, as llvm-nm lists them."""
    r = subprocess.run([nm, str(path)], capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0:
        raise SystemExit(f"{nm} {rel(path)} failed:\n{r.stderr}")
    out = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) == 2:  # undefined: no value column
            out.append((parts[0], parts[1]))
        elif len(parts) >= 3:
            out.append((parts[1], parts[2]))
    return out


def relocations(objdump: str | None, path: Path) -> dict[str, Counter[str]] | None:
    """Symbol -> relocation type -> how many the object applies against it (llvm-objdump -r), or
    None without llvm-objdump. Section symbols are left out."""
    if not objdump:
        return None
    r = subprocess.run([objdump, "-r", str(path)], capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0:
        raise SystemExit(f"{objdump} -r {rel(path)} failed:\n{r.stderr}")
    counts: dict[str, Counter[str]] = defaultdict(Counter)
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) < 3 or not parts[1].startswith("R_"):
            continue
        sym = re.split(r"[+-]", parts[2], 1)[0]
        if sym and not sym.startswith("."):
            counts[sym][parts[1]] += 1
    return counts


def manifest_overrides(manifest: dict, lift_addrs: set[int]) -> dict[int, str]:
    """Address -> the src/lifted file whose definition an accepted semantic lift replaces (the
    manifest's "overrides", tools/port_lift.py), for the lifts that have an object."""
    out = {}
    for key, f in manifest.get("functions", {}).items():
        if isinstance(f, dict) and f.get("outcome") == "accepted" and f.get("overrides"):
            a = int(key, 16)
            if a in lift_addrs:
                out[a] = f["overrides"]
    return out


def referenced_in_object(objdump: str, path: Path, syms: set[str]) -> set[str]:
    """The symbols of `syms` that code of the object refers to from outside their own body. A call
    within one section carries no relocation (the assembler resolves it), so this reads the
    disassembly (`<sym>` and `<sym+0x..>` operands) as well as the relocations by name."""
    found = {s for s in (relocations(objdump, path) or {}) if s in syms}
    r = subprocess.run([objdump, "-d", "--no-show-raw-insn", str(path)], capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    if r.returncode != 0:
        raise SystemExit(f"{objdump} -d {rel(path)} failed:\n{r.stderr}")
    current = None
    for line in r.stdout.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
        if m:
            current = m.group(1)
            continue
        for t in re.findall(r"<([^<>+]+)(?:\+0x[0-9a-f]+)?>", line):
            if t in syms and t != current:
                found.add(t)
    return found


def override_objects(objcopy: str | None, nm: str, objdump: str | None, overrides: dict[int, str],
                     objects_dir: Path, resolver: "Resolver", out_dir: Path
                     ) -> tuple[dict[Path, Path], set[int], dict[str, list[int]]]:
    """Copies of the sweep objects named by `overrides` with those addresses' definitions made local
    (llvm-objcopy --localize-symbol): the address then has no global definition, so its lift is
    linked and every reference to the address is aliased to the lift. A lifted file calls its own
    functions through `callee::` names, so the local body is left unreferenced; an override whose
    symbol its own object does reference stays as it is, as does one the file no longer defines (a
    stale manifest, or a hand-written source took the address over). Returns (object -> patched
    copy, the addresses replaced, the addresses left as they are by reason)."""
    patched: dict[Path, Path] = {}
    replaced: set[int] = set()
    left: dict[str, list[int]] = defaultdict(list)
    if not overrides:
        return patched, replaced, left
    if not objcopy or not objdump:
        left["no llvm-objcopy or llvm-objdump next to the compiler"] = sorted(overrides)
        return patched, replaced, left
    by_file: dict[str, list[int]] = defaultdict(list)
    for a, f in overrides.items():
        by_file[f].append(a)
    out_dir.mkdir(parents=True, exist_ok=True)
    for f, addrs in sorted(by_file.items()):
        obj = port_sweep.obj_path(ROOT / f, objects_dir)
        if not obj.is_file():
            left["no object for the named file"] += addrs
            continue
        defs = [(k, s) for k, s in nm_symbols(nm, obj) if k in "TW"]
        dem = asmdiff.demangle([s for _, s in defs], strip=False)
        by_addr: dict[int, list[str]] = defaultdict(list)
        for _, s in defs:
            a, _ = resolver.definition(s, dem.get(s, s))
            if a is not None:
                by_addr[a].append(s)
        refs = referenced_in_object(objdump, obj, {s for a in addrs for s in by_addr.get(a, ())})
        local = []
        for a in sorted(addrs):
            syms = by_addr.get(a)
            if not syms:
                left["the named file does not define it"].append(a)
            elif any(s in refs for s in syms):
                left["referenced inside its own object"].append(a)
            else:
                local += syms
                replaced.add(a)
        if not local:
            continue
        copy = out_dir / rel(obj).replace("/", "_")
        rsp = copy.with_suffix(".rsp")
        rsp.write_text("".join(f"--localize-symbol={s}\n" for s in local), encoding="utf-8")
        r = subprocess.run([objcopy, f"@{rsp.as_posix()}", str(obj), str(copy)], capture_output=True, text=True,
                           encoding="utf-8", errors="replace")
        if r.returncode != 0:
            raise SystemExit(f"{objcopy} {rel(obj)} failed:\n{r.stderr}")
        patched[obj] = copy
    return patched, replaced, left


def link(lld: str, output: Path, inputs: list[str]) -> tuple[subprocess.CompletedProcess, float]:
    t = time.time()
    r = subprocess.run([lld, "-r", "-o", str(output), *inputs], capture_output=True, text=True,
                       encoding="utf-8", errors="replace", cwd=ROOT)
    return r, time.time() - t


# --- names and addresses -------------------------------------------------------------------------

def split_top(s: str, sep: str) -> list[str]:
    """Split at `sep` outside <>, () and []."""
    out, depth, cur = [], 0, []
    for ch in s:
        if ch in "<([":
            depth += 1
        elif ch in ">)]":
            depth -= 1
        if ch == sep and depth == 0:
            out.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    out.append("".join(cur).strip())
    return out


def param_list(demangled: str) -> list[str] | None:
    """The parameter types of a demangled function name; None when it carries none (an
    unmangled name, a data symbol)."""
    name = asmdiff.strip_params(demangled)
    if name == demangled:
        return None
    tail = asmdiff.QUALIFIERS.sub("", demangled[len(name):])
    if not (tail.startswith("(") and tail.endswith(")")):
        return None
    inner = tail[1:-1].strip()
    if not inner:
        return []
    return split_top(inner, ",")


VA_LIST_RE = re.compile(r"__va_list_tag|\bva_list\b|std::__va_list|__builtin_va_list")


def takes_va_list(demangled: str) -> bool:
    """Whether a demangled C++ function takes a va_list (the host's: __va_list_tag* on x86-64)."""
    return any(VA_LIST_RE.search(p) for p in param_list(demangled) or [])


def undefined_by_object(nm: str, paths: list[Path], batch: int = 200) -> dict[Path, list[str]]:
    """Each object's undefined symbols (llvm-nm -u, many objects per call)."""
    out: dict[Path, list[str]] = {}
    for k in range(0, len(paths), batch):
        chunk = paths[k:k + batch]
        r = subprocess.run([nm, "-u", *map(str, chunk)], capture_output=True, text=True, encoding="utf-8",
                           errors="replace")
        if r.returncode != 0:
            raise SystemExit(f"{nm} -u failed:\n{r.stderr}")
        by_name = {str(p): p for p in chunk}
        current = chunk[0] if len(chunk) == 1 else None
        for line in r.stdout.splitlines():
            if line.endswith(":") and line[:-1] in by_name:
                current = by_name[line[:-1]]
                continue
            parts = line.split()
            if current is not None and len(parts) == 2:
                out.setdefault(current, []).append(parts[1])
    return out


def va_list_handoffs(nm: str, lk: "Link", lifted_objs: list[Path]) -> list[dict]:
    """Calls from lifted code to a definition that takes a va_list. A lifted variadic function
    builds the AArch64 va_list (gr_top, vr_top and offsets) in its frame, which a host-compiled
    definition reads as the host's va_list (fn_71010c0b40 -> fn_71010bf400): the callee has to be
    lifted too, or the caller hand-written. Lifted code never names a va_list itself, so any of
    its references that resolve to such a definition is one of these. (C definitions carry no
    parameter types and are not seen.)"""
    hosts = {a: [d for d in defs if takes_va_list(d.demangled)] for a, defs in lk.code_defs.items()}
    hosts = {a: d for a, d in hosts.items() if d}
    if not hosts:
        return []
    out = []
    for obj, syms in sorted(undefined_by_object(nm, lifted_objs).items()):
        for sym in syms:
            dem = lk.demangled.get(sym, sym)
            if not asmdiff.TARGET_RE.match(asmdiff.strip_params(dem)):
                continue
            a, _ = lk.resolver.reference(dem)
            if a in hosts:
                out.append({"object": rel(obj), "reference": dem, "callee": f"0x{a:x}",
                            "definition": hosts[a][0].demangled})
    return out


def arg_class(param: str) -> str:
    """x86-64 SysV class of one by-value parameter from its spelling: I (integer register:
    integers, pointers, references, arrays, function pointers), F (float or double), V (...),
    A (a named type by value: aggregate or enum, unknown without the definition)."""
    p = param.strip()
    if p == "...":
        return "V"
    if FLOAT_RE.match(p):
        return "F"
    if p.endswith(("*", "&", ")", "]")) or SCALAR_RE.match(p):
        return "I"
    return "A"


def class_qualified(demangled: str) -> bool:
    """Whether a definition's own name sits in a class scope (so a call carries a hidden `this`
    or it is a constructor): the scope's last component is capitalised, as the game's classes
    are (CActor, UnkFoo), while namespaces (callee, base::reflection, std) are not."""
    own = port_sweep.own_name(demangled)
    if "::" not in own:
        return False
    scope = own.rsplit("::", 1)[0].rsplit("::", 1)[-1]
    return scope[:1].isupper()


def returns_class_by_value(demangled: str) -> bool:
    """Whether a demangled template function's return type (which only template names spell) is
    a class by value: on x86-64 that is usually a hidden result pointer in rdi (AArch64 uses x8),
    so a caller that expects a register result or passes arguments from rdi writes the object over
    whatever its first argument pointed to. Pointers, references, void and scalars are not."""
    own = port_sweep.own_name(demangled)
    if " " not in own:
        return False
    ret, name = own.rsplit(" ", 1)
    if name.rsplit("::", 1)[-1].startswith("operator") or ret.endswith("operator"):
        return False  # operator new, operator delete: the space is the name's own
    ret = ret.strip()
    return not (ret == "void" or ret.endswith(("*", "&")) or SCALAR_RE.match(ret) or FLOAT_RE.match(ret))


def signature_class(ref: list[str] | None, dfn: list[str] | None, dfn_qualified: bool,
                    reads: tuple[int, int, int] | None = None) -> tuple[str, list[str]]:
    """How a call through the reference's signature lands on the definition's (ABI_NOTE).
    `reads` is what the definition's original reads (tools/abi_facts.py: integer and float argument
    registers, stack slots): a call whose classes interleave differently from the definition's
    declaration is still safe when the caller sets every register the function reads ("covered by
    facts"): a lifted definition declares registers it only passes on (an indirect call's x0-x7, a
    variadic callee's d0). Not for by-value aggregates, which x86-64 packs unlike AArch64, nor for
    a function that reads stack arguments."""
    flags: list[str] = []
    if ref is None or dfn is None:
        return "unmangled_definition", flags
    cr = [arg_class(p) for p in ref]
    cd = [arg_class(p) for p in dfn]
    if "V" in cr or "V" in cd:
        flags.append("variadic")
        cr = [c for c in cr if c != "V"]
        cd = [c for c in cd if c != "V"]
    if "A" in cr or "A" in cd:
        flags.append("aggregate")

    def agree(a: list[str], b: list[str]) -> bool:
        return all(x == y or "A" in (x, y) for x, y in zip(a, b))

    if len(cr) == len(cd) and agree(cr, cd):
        return "same", flags
    if dfn_qualified and len(cr) == len(cd) + 1 and cr[0] in "IA" and agree(cr[1:], cd):
        return "same_with_this", flags
    n = min(len(cr), len(cd))
    if not agree(cr[:n], cd[:n]):
        # Integer and float arguments take their own registers in order (rdi, rsi, ... and xmm0,
        # xmm1, ...; x0-x7 and s0-s7 on AArch64), so (int, float, bool) lands as (ptr, ptr, float)
        # does: what counts is each class's own sequence. Integers past the sixth go to the stack in
        # their own order too, wherever the floats sit, as long as every float has a register (the
        # variadic lifts' eight integers, a word and eight doubles, against a caller's mix).
        if "A" in cr or "A" in cd:
            return "class_mismatch", flags
        ri, rf, di, df = cr.count("I"), cr.count("F"), cd.count("I"), cd.count("F")
        if max(rf, df) > 8:
            return "class_mismatch", flags
        flags.append("interleaved_classes")
        if (ri, rf) == (di, df):
            return "same", flags
        if ri >= di and rf >= df:
            return "ref_more_args", flags
        if ri <= di and rf <= df:
            return "ref_fewer_args", flags
        if reads is not None and reads[2] == 0 and ri >= reads[0] and rf >= reads[1]:
            flags.append("covered_by_facts")
            return "ref_more_args", flags
        return "class_mismatch", flags
    return ("ref_more_args" if len(cr) > len(cd) else "ref_fewer_args"), flags


def own_tail(demangled: str) -> str:
    """The last component of a symbol's own name, without a destructor's tilde."""
    return port_sweep.own_name(demangled).rsplit("::", 1)[-1].lstrip("~")


def address_tag(demangled: str, addr: int) -> str:
    """How a demangled definition mentions fn_<addr>: `own` when that is its own name, `tag` when
    an identifier carries it (UnkRefl_fn_<addr>, Unk_fn_<addr>::Unk_fn_<addr>), `pointer` when it
    only appears as a function pointer (&fn_<addr>) or with a suffix (fn_<addr>_alloc)."""
    needle = f"fn_{addr:010x}"
    if own_tail(demangled) == needle:
        return "own"
    for m in re.finditer(re.escape(needle), demangled):
        end = m.end()
        if end < len(demangled) and (demangled[end].isalnum() or demangled[end] == "_"):
            continue  # a suffix: fn_<addr>_alloc
        start = m.start()
        while start > 0 and (demangled[start - 1].isalnum() or demangled[start - 1] == "_"):
            start -= 1
        if start > 0 and demangled[start - 1] == "&":
            continue  # a function pointer argument
        return "tag"
    return "pointer"


class Resolver:
    """Symbol -> address, the two ways tools/check.py does it."""

    def __init__(self, rows: dict[str, dict]):
        self.rows = rows
        self.by_name = check.csv_by_name(rows)

    def unique(self, name: str) -> int | None:
        hits = self.by_name.get(name, [])
        return hits[0] if len(hits) == 1 else None

    def row(self, addr: int) -> dict | None:
        return self.rows.get(f"0x{addr:010x}")

    def definition(self, symbol: str, demangled: str) -> tuple[int | None, str]:
        """check.py's rule for a compiled function (asmdiff.diff_functions, check.resolver)."""
        m = asmdiff.NAME_RE.search(symbol)
        if m:
            return int(m.group(1), 16), "fn_in_symbol"
        a = self.unique(demangled.split("(")[0])
        return (a, "csv_name") if a is not None else (None, "")

    def reference(self, demangled: str) -> tuple[int | None, str]:
        """check.py's rule for a relocation target (asmdiff.target_resolver with the CSV fallback)."""
        name = asmdiff.strip_params(demangled)
        m = asmdiff.TARGET_RE.match(name)
        if m:
            return int(m.group(1), 16), "target_re"
        a = asmdiff.global_names.address(name)
        if a is not None:
            return a, "global_name"
        a = self.unique(name)
        return (a, "csv_name") if a is not None else (None, "")


def import_group(csv_name: str) -> tuple[str, str]:
    """(group, name) of an <EXTERNAL>:: row: ('nn', 'nn::os' for nn::os::LockMutex), ('c', 'strlen'),
    ('cxx', 'std' or an operator), ('other', 'movie')."""
    inner = csv_name[len(IMPORT_PREFIX):]
    if inner.startswith("operator") or "(" in inner:
        return "cxx", inner
    if "::" not in inner:
        return "c", inner
    top = inner.split("::")[0]
    if top == "nn":
        return "nn", "::".join(inner.split("::")[:2])
    if top == "std":
        return "cxx", "std"
    return "other", top


def is_stdlib(symbol: str, demangled: str) -> str:
    """'C++' or 'C' when the name is the host standard library's, else ''."""
    if demangled.startswith(STDLIB_PREFIXES) or symbol in HOST_ABI_IMPORTS:
        return "C++"
    if not symbol.startswith("_Z") and C_IDENT.match(symbol) and (symbol in C_LIBRARY or symbol.startswith("__")):
        return "C"
    return ""


# --- classification -------------------------------------------------------------------------------

class Link:
    """The symbols of one relocatable link, resolved to addresses."""

    def __init__(self, symbols: list[tuple[str, str]], demangled: dict[str, str], resolver: Resolver,
                 relocs: dict[str, Counter[str]] | None, known: dict[str, int] | None = None):
        # `known` (tools/port_addresses.py): a global definition whose name gives no address (a
        # constructor or destructor under its mangled C1/D1 name, which Clang 9 aliased to fn_<addr>)
        # takes the address the byte-matching callers reach it at.
        known = known or {}
        self.resolver = resolver
        self.demangled = demangled
        self.relocs = relocs
        self.undefined: list[str] = []
        self.defined_entries = 0  # symbol-table entries (a local name such as .L.str repeats across objects)
        self.code_defs: dict[int, list[Definition]] = defaultdict(list)  # own and tagged definitions only
        self.pointer_only: dict[int, list[Definition]] = defaultdict(list)  # &fn_<addr> in a template argument: no definition
        self.data_defs: dict[int, list[tuple[str, str]]] = defaultdict(list)
        self.defined_symbols: set[str] = set()
        self.def_rules: Counter[str] = Counter()
        self.unresolved_code: list[str] = []  # global functions that map to no address (anchors, pads)
        self.vtables_defined = 0
        for kind, sym in symbols:
            dem = demangled.get(sym, sym)
            if kind in UNDEF_KINDS:
                self.undefined.append(sym)
                continue
            self.defined_entries += 1
            self.defined_symbols.add(sym)
            if kind in CODE_KINDS:
                a, rule = resolver.definition(sym, dem)
                if a is None and kind in "TW" and sym in known:
                    a, rule = known[sym], "matched_callers"
                if a is None:
                    self.def_rules["none"] += 1
                    if kind != "t":
                        self.unresolved_code.append(dem)
                    continue
                tag = address_tag(dem, a) if rule == "fn_in_symbol" else "own"
                self.def_rules[f"{rule}/{tag}"] += 1
                d = Definition(kind, sym, dem, rule, tag)
                (self.pointer_only if tag == "pointer" else self.code_defs)[a].append(d)
            elif kind in DATA_KINDS:
                if dem.startswith("vtable for "):
                    self.vtables_defined += 1
                a, _ = resolver.reference(dem)
                if a is not None and is_data_name(asmdiff.strip_params(dem)):
                    self.data_defs[a].append((kind, sym))

    def alias_candidates(self, addr: int) -> list[Definition]:
        """Global definitions of `addr` an alias may point at (a local one cannot be named)."""
        return [d for d in self.code_defs.get(addr, []) if d.kind in "TW"]

    def use(self, sym: str) -> tuple[bool, bool]:
        """(called, address taken) from the relocations against `sym`; (True, True) when unknown."""
        if self.relocs is None:
            return True, True
        kinds = set(self.relocs.get(sym, ()))
        return bool(kinds & CALL_RELOCS), bool(kinds & ADDRESS_RELOCS)

    def pc_relative(self, sym: str) -> int:
        """R_X86_64_PC32 relocations against `sym` (0 when relocations are unknown)."""
        return self.relocs.get(sym, Counter())[PC_RELATIVE] if self.relocs is not None else 0


def host_symbol(row: dict) -> tuple[str, str]:
    """(host symbol, 'C' or 'C++') when a row's address is in HOST_BY_ADDRESS (whatever its status:
    __cxa_atexit is U since gen_functions_csv stopped inferring runtime? as library), or a status-L
    row's name is the host standard library's (HOST_OPERATORS, C_LIBRARY), else ('', '')."""
    by_address = HOST_BY_ADDRESS.get(int(row["address"], 16))
    if by_address:
        return by_address
    if row["status"] != "L":
        return "", ""
    name = row["name"]
    if name in HOST_OPERATORS:
        return HOST_OPERATORS[name], "C++"
    if name in C_LIBRARY:
        return name, "C"
    return "", ""


def runtime_overload(candidates: list[str], reference: str, demangled: dict[str, str],
                     imported: str | None = None) -> str:
    """The runtime definition an import's reference lands on when the runtime overloads the name
    (nn::diag::detail::AbortImpl has a 4-argument and a 6-argument form, both imported).
    `imported` is the console's own name for that import, demangled (import_names): the
    definition with exactly its parameters, `long long` read as `long` (an LLP64 definition), is
    the one. Without it, or with no such definition: the one whose parameters fit the
    reference's best, by the alias ranking (SIGNATURE_ORDER); a reference without parameters, or
    a tie, keeps the first in name order. The ranking alone cannot tell movie::Buffer's copy
    constructor from Buffer(u64), and a lifted call passes `this` as an argument of its own."""
    if len(candidates) == 1:
        return candidates[0]
    if imported:
        exact = [s for s in candidates if demangled.get(s, s).replace("long long", "long") == imported]
        if exact:
            return exact[0]
    ref = param_list(reference)

    def rank(sym: str) -> tuple:
        dem = demangled.get(sym, sym)
        sig, _ = signature_class(ref, param_list(dem), class_qualified(dem))
        return SIGNATURE_ORDER.index(sig), sym
    return min(candidates, key=rank)


def load_abi_reads(path: Path) -> dict[int, tuple[int, int, int]]:
    """address -> (integer, float argument registers, stack slots) its original reads, from
    tools/abi_facts.py --export-json (run on the host: the Docker image has no capstone). Empty
    without the file."""
    if not path.is_file():
        return {}
    data = json.loads(path.read_text(encoding="utf-8"))
    return {int(a, 16): tuple(v) for a, v in data["functions"].items()}


def import_mangled(version: str, addresses: list[int]) -> dict[int, str]:
    """address -> the console's mangled name of each import PLT stub in `addresses` (the dump's GOT
    slot and dynamic symbol table, asmdiff.Original.plt_import). Empty without the dump."""
    if not addresses:
        return {}
    try:
        original = asmdiff.Original(version)
    except (OSError, ValueError) as e:
        print(f"imports: the dump's import names are not readable ({e})")
        return {}
    mangled = {a: original.plt_import(a) for a in addresses}
    return {a: m for a, m in mangled.items() if m}


def host_cxx_exports(cxx: str, target: str, nm: str) -> set[str]:
    """The dynamic symbols the host's libc++ (and libc++abi) define, for the executable's link (the
    same libraries `-stdlib=libc++` links). Empty off Linux or when they are not found."""
    if "linux" not in target:
        return set()
    names: set[str] = set()
    for lib in ("libc++.so.1", "libc++abi.so.1"):
        r = subprocess.run([cxx, f"--target={target}", f"-print-file-name={lib}"], capture_output=True, text=True)
        path = Path(r.stdout.strip())
        if not path.is_absolute() or not path.is_file():
            continue
        r = subprocess.run([nm, "-D", "--defined-only", "--format=just-symbols", str(path)],
                           capture_output=True, text=True, encoding="utf-8", errors="replace")
        names.update(line.split("@")[0] for line in r.stdout.split())
    return names


def host_cxx_imports(version: str, rows: dict, exports: set[str]) -> dict[int, str]:
    """address -> the host's libc++ symbol for each import of the C++ library (std::) whose console
    name (import_mangled) the host defines: the console's libc++ and the host's share the std::__1
    ABI, and the matched sources are compiled against libc++ 9's headers (port_sweep.py, libcxx9).
    The rest stay traps (mangled_name_needed)."""
    addrs = [int(a, 16) for a, r in rows.items() if r["name"].startswith(IMPORT_PREFIX)
             and import_group(r["name"])[0] == "cxx"]
    if not addrs or not exports:
        return {}
    return {a: m for a, m in import_mangled(version, addrs).items() if m in exports}


def cxx_by_address(version: str, rows: dict, runtime_symbols: set[str]) -> dict[int, str]:
    """address -> the runtime's definition of each status-L function the dump's dynamic symbol table
    names with a std::__1 symbol the runtime defines: the C++ library's templates `main`
    instantiates in its own code (port/runtime/src/cxx_instances.cpp). Empty without the dump."""
    try:
        original = asmdiff.Original(version)
    except (OSError, ValueError):
        return {}
    out = {}
    for name, sym in original.dynsym.items():
        addr = sym["value"]
        # The C++ library's own names only (std::__1, its thunks): the game's operator new and
        # delete are its allocator's, which the link routes by address on purpose.
        if not addr or "St3__1" not in name or name not in runtime_symbols:
            continue
        addr = addr if addr >= 0x7100000000 else 0x7100000000 + addr  # the dump's symbols are module-relative
        row = rows.get(f"0x{addr:010x}")
        if row and row["status"] == "L":
            out[addr] = name
    return out


def host_cxx_data_imports(version: str, exports: set[str]) -> set[str]:
    """The C++ library names `main` imports (undefined in its dynamic symbol table) that the host's
    libc++ defines, for the data loader: its relocations name them too (the string buffer's
    xsputn in the game's own vtables). Empty without the dump."""
    if not exports:
        return set()
    try:
        original = asmdiff.Original(version)
    except (OSError, ValueError):
        return set()
    return {name for name, sym in original.dynsym.items()
            if sym["shndx"] == 0 and "St3__1" in name and name in exports}


def import_names(version: str, addresses: list[int]) -> dict[int, str]:
    """address -> the console's demangled name, parameters included, of each import PLT stub in
    `addresses` (data/functions/ names them without parameters), from the dump's GOT slot and
    dynamic symbol table (asmdiff.Original.plt_import). Empty when the dump or the recon output
    it reads is not there; runtime_overload then ranks by the reference's parameters."""
    mangled = import_mangled(version, addresses)
    if not mangled:
        return {}
    demangled = asmdiff.demangle(sorted(set(mangled.values())), strip=False)
    return {a: demangled.get(m, m) for a, m in mangled.items()}


def classify(lk: Link, runtime_by_name: dict[str, list[str]], runtime_symbols: set[str],
             alias_mismatch: bool = False, known: dict[str, int] | None = None,
             imported: dict[int, str] | None = None, host_cxx: dict[int, str] | None = None,
             abi_reads: dict[int, tuple[int, int, int]] | None = None) -> list[Entry]:
    """One Entry per undefined symbol of `lk`. A called function alias with a class_mismatch
    verdict is trapped unless `alias_mismatch`. `known` (tools/port_addresses.py) gives the
    original address of a vtable or a name without one: the vtable becomes an absolute symbol
    there, the name a reference to that address like any fn_<addr>. `imported` (import_names)
    gives the console's demangled name of an import whose runtime name is overloaded. `host_cxx`
    (host_cxx_imports) the host's libc++ symbol for an import of the C++ library: a jump to it.
    `abi_reads` (load_abi_reads) what each function's original reads, for signature_class."""
    known = known or {}
    abi_reads = abi_reads or {}
    imported = imported or {}
    host_cxx = host_cxx or {}
    res = lk.resolver
    out: list[Entry] = []
    for sym in lk.undefined:
        dem = lk.demangled.get(sym, sym)
        e = Entry(sym, dem, "")
        name = asmdiff.strip_params(dem)
        addr: int | None = None
        if asmdiff.name_address(name) is not None:
            addr, _ = res.reference(dem)
        elif dem.startswith(VTABLE_PREFIXES):
            e.cls, e.sub = "vtable", dem.split(" for ")[0]
            if sym in known:
                e.sub, e.address, e.target = "game vtable (address from matched code)", known[sym], f"0x{known[sym]:x}"
                e.flags.append("address_from_matched_code")
        elif is_stdlib(sym, dem):
            e.cls, e.sub = "stdlib", is_stdlib(sym, dem)
        elif dem.startswith("nn::"):
            e.cls = "nn_runtime"
            e.sub = "defined by the runtime" if sym in runtime_symbols else "stub needed"
        else:
            addr, _ = res.reference(dem)  # a real name unique in data/functions/ (Lua, ...)
            if addr is None and sym in known and sym not in runtime_symbols:  # never an import the runtime defines
                addr = known[sym]
                e.flags.append("address_from_matched_code")
            if addr is None:
                e.cls = "named_without_address"
        if e.cls:
            out.append(e)
            continue
        assert addr is not None
        e.address = addr
        if is_data_name(name):
            e.cls = "data"
            defs = lk.data_defs.get(addr)
            e.sub = "namespaced" if "::" in name else "plain"
            e.target = defs[0][1] if defs else f"0x{addr:x}"
            e.pc_relative = lk.pc_relative(sym)
            if e.pc_relative:
                e.flags.append("pc_relative")
            if defs:
                e.flags.append("defined_in_link")
            if res.row(addr):
                e.flags.append("address_is_a_function")
            out.append(e)
            continue
        called, taken = lk.use(sym)
        e.flags.append("called" if called else "address_taken_only" if taken else "unreferenced")
        row = res.row(addr)
        if row:
            e.status, e.name, e.size = row["status"], row["name"], int(row["size"])
        cands = lk.alias_candidates(addr)
        if cands:
            e.cls = "function_alias"
            ref_params = param_list(dem)
            ranked = []
            for d in cands:
                sig, flags = signature_class(ref_params, param_list(d.demangled), class_qualified(d.demangled),
                                             abi_reads.get(addr))
                by_value = len(cands) > 1 and d.tag == "tag" and returns_class_by_value(d.demangled)
                ranked.append((sig == "class_mismatch", by_value, SIGNATURE_ORDER.index(sig), 0 if d.kind == "T" else 1,
                               d.symbol, sig, flags, d))
            ranked.sort(key=lambda t: t[:5])
            *_, e.signature, flags, best = ranked[0]
            e.flags += flags
            e.sub = e.signature if called else "address_taken_only"
            e.target = best.symbol
            e.candidates = len({d.demangled for d in cands})
            if best.tag == "tag":
                e.flags.append("tagged_template")
            if e.sub == "class_mismatch" and not alias_mismatch:
                e.trap, e.trap_fn = addr, MISMATCH_TRAP  # the alias stays in the report, not in aliases.rsp
                e.flags.append("trapped")
        elif lk.code_defs.get(addr):
            e.cls, e.sub, e.trap = "missing_function", "local definition only", addr
        elif row and host_symbol(row)[0]:
            e.jump, kind = host_symbol(row)
            e.cls, e.sub = "stdlib", f"{kind} (status L, by address)"
        elif row and row["status"] == "L" and addr in host_cxx:
            e.jump = host_cxx[addr]
            e.cls, e.sub = "stdlib", "C++ (status L, the runtime's instance)"
        elif row and row["name"].startswith(IMPORT_PREFIX):
            e.cls = "import"
            group, gname = import_group(row["name"])
            if group in ("nn", "other"):
                e.sub = gname  # nn::<namespace>, or movie, nv and any other SDK namespace
                rt = runtime_by_name.get(row["name"][len(IMPORT_PREFIX):])
                if rt:
                    e.target = runtime_overload(rt, dem, lk.demangled, imported.get(addr))
                    e.flags.append("runtime")
                    if len(rt) > 1:
                        e.flags.append("overload_by_arguments")
                else:
                    e.trap = addr
                    e.flags.append("stub_needed")
            elif group == "c":
                e.sub, e.jump = "C library", gname
            elif addr in host_cxx:
                e.sub, e.jump = "host C++ library", host_cxx[addr]
                e.flags.append("by_mangled_name")
            else:
                e.sub, e.trap = "host C++ library", addr
                e.flags.append("mangled_name_needed")
        elif row:
            e.cls, e.sub, e.trap = "missing_function", row["status"], addr
        else:
            e.cls, e.sub, e.status, e.trap = "missing_function", "not a function start", "-", addr
        out.append(e)
    return out


# --- outputs --------------------------------------------------------------------------------------

def write_rsp(path: Path, lines: list[str]) -> None:
    path.write_text("\n".join(lines) + ("\n" if lines else ""), encoding="utf-8", newline="\n")


CAPTURE_FN = "dread_port_capture"  # port/runtime/src/capture.cpp

# A capture thunk: the argument registers, xmm0-xmm7 and the entry rsp saved in the frame (rsp stays
# 16-byte aligned for the call), dread_port_capture(address, saved), then the missing-function trap.
CAPTURE_BODY = ["\tsubq\t$0x108, %rsp",
                *[f"\tmovq\t%{r}, 0x{8 * i:x}(%rsp)" for i, r in enumerate(("rdi", "rsi", "rdx", "rcx", "r8", "r9"))],
                *[f"\tmovdqu\t%xmm{i}, 0x{0x30 + 16 * i:x}(%rsp)" for i in range(8)],
                "\tleaq\t0x108(%rsp), %rax", "\tmovq\t%rax, 0xb0(%rsp)"]


def capturable(reads: tuple | None) -> str | None:
    """Why a function's entry state cannot be captured from the x86-64 registers (None: it can): its
    arguments must all be in x0-x5 and v0-v7 (rdi..r9, xmm0-xmm7), none on the stack and no result
    through x8 (which takes rdi on x86-64)."""
    if reads is None:
        return "no ABI facts (tools/abi_facts.py --export-json)"
    ints, floats, stack = reads[0], reads[1], reads[2]
    if len(reads) > 3 and reads[3]:
        return "it returns its result through x8"
    if ints > 6 or floats > 8 or stack:
        return "it takes arguments beyond rdi..r9 and xmm0-xmm7"
    return None


def write_traps(path: Path, entries: list[Entry], silent_extra: list[tuple[str, int]] = (),
                capture: set[int] = frozenset()) -> tuple[int, int]:
    """traps.s: a thunk per trapped symbol (loads the address, jumps to the runtime's trap: the
    missing-function one, or the mismatched-call one for a refused alias) and per host-library
    function reached by an fn_<addr> name (jumps to the host's symbol). A silent entry
    (SILENT_RANGES) returns zero instead, and `silent_extra` adds such a stub for each library
    address no name reaches (the data loader translates the game's code pointers to them). A
    missing function in `capture` first saves its entry state (CAPTURE_BODY, dread_port_capture).
    Returns (traps, jumps)."""
    lines = ["# Generated by tools/port_link.py. One thunk per function the link has no definition for.",
             "\t.text"]
    traps = jumps = 0
    for sym, _ in silent_extra:
        lines += [f"\t.globl\t{sym}", f"\t.type\t{sym},@function", f"{sym}:", *SILENT_BODY,
                  f"\t.size\t{sym}, .-{sym}"]
    for e in entries:
        if e.trap is None and not e.jump:
            continue
        lines += [f"\t.globl\t{e.symbol}", f"\t.type\t{e.symbol},@function", f"{e.symbol}:"]
        if e.silent:
            lines += SILENT_BODY
        elif e.jump:
            lines.append(f"\tjmp\t{e.jump}")
            jumps += 1
        else:
            if e.trap in capture and e.trap_fn == TRAP:
                lines += CAPTURE_BODY + [f"\tmovabsq\t$0x{e.trap:x}, %rdi", "\tmovq\t%rsp, %rsi",
                                         f"\tcall\t{CAPTURE_FN}", "\taddq\t$0x108, %rsp"]
            lines += [f"\tmovabsq\t$0x{e.trap:x}, %rdi", f"\tjmp\t{e.trap_fn}"]
            traps += 1
        lines.append(f"\t.size\t{e.symbol}, .-{e.symbol}")
    lines.append('\t.section\t.note.GNU-stack,"",@progbits')
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    return traps, jumps


# Names the game's data imports that the host's C++ ABI library defines: pure virtual slots in the
# game's vtables, and the vtables of the type-info objects its RTTI points at (data loader).
HOST_ABI_IMPORTS = ("__cxa_pure_virtual", "_ZTVN10__cxxabiv117__class_type_infoE",
                    "_ZTVN10__cxxabiv120__si_class_type_infoE", "_ZTVN10__cxxabiv121__vmi_class_type_infoE")


def symbol_sizes(nm: str, path: Path) -> dict[str, int]:
    """Defined symbol -> its size (llvm-nm -S)."""
    r = subprocess.run([nm, "-S", "--defined-only", str(path)], capture_output=True, text=True, encoding="utf-8",
                       errors="replace")
    if r.returncode != 0:
        raise SystemExit(f"{nm} -S {rel(path)} failed:\n{r.stderr}")
    sizes = {}
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 4:
            sizes[parts[3]] = int(parts[1], 16)
    return sizes


SPLIT_STATIC = "a static of a non-inline function, which the link cannot bind (it splits from the image's)"


def bound_vtables(symbols: list[tuple[str, str]], known: dict[str, int]) -> list[tuple[str, int]]:
    """The vtables to bind to the image: a class with an inline constructor and no key function has
    its vtable emitted as a weak object in every object that constructs it, so the link would keep
    that copy, whose slots name the placeholder methods the source declares (vf_0x0, Delete, ...)
    and no source defines (traps), while lifted code and the image construct the same objects with
    the original's. A vtable tools/port_addresses.py placed is bound there with --defsym, which
    overrides the weak copy: the image's slots are translated to the port's functions by address
    (unk_handle::UnkHandle: its Delete trapped on every boot)."""
    return sorted((s, known[s]) for k, s in symbols if k == "V" and s.startswith("_ZTV") and s in known)


def bound_statics(symbols: list[tuple[str, str]], sizes: dict[str, int], known: dict[str, int],
                  data_addresses: set[int]) -> tuple[list[tuple[str, int]], dict[str, list[str]]]:
    """The function-local statics of inline functions (and their guard variables) to bind to the
    image: a header-inline function's static is a weak object in every object that uses it, so the
    link would hold one copy in the executable while lifted code and `g_unk_` users reach the
    image's. A static that tools/port_addresses.py placed is bound with --defsym (which overrides
    the weak definition), together with its guard: both or neither, or the static could be
    constructed twice. One whose size reaches past the next known image address is left as it is
    (a placeholder type larger than the original's object would overwrite its neighbours).
    A placed static that the object defines as a local symbol (the static of a function that is not
    inline) cannot be bound at all: the executable keeps its own copy while lifted code and `g_unk_`
    users reach the image's, and the two split (fn_7100de8f78's id registry). Those are left under
    SPLIT_STATIC; the fix is in the source (make the function inline on the port, or keep the
    object in the image off __aarch64__).
    Returns ((symbol, address) to bind, the ones left as they are by reason)."""
    weak = {s for k, s in symbols if k in "Vu"}
    local = sorted({s for k, s in symbols if k in "bdrs" and s.startswith(("_ZZ", "_ZGVZ")) and s in known})
    cand = {s for s in weak if s.startswith(("_ZZ", "_ZGVZ"))}
    left: dict[str, list[str]] = defaultdict(list)
    if local:
        left[SPLIT_STATIC] = local
    static_bounds = sorted({a for s, a in known.items() if s.startswith(("_ZZ", "_ZGVZ"))})
    bounds = sorted(data_addresses | set(static_bounds))
    groups: dict[str, list[str]] = defaultdict(list)  # the static's name -> it and its guard
    for s in cand:
        groups["_Z" + s[len("_ZGV"):] if s.startswith("_ZGVZ") else s].append(s)
    out = []
    for key, members in sorted(groups.items()):
        if any(m not in known for m in members):
            left["not placed by tools/port_addresses.py (or only one of static and guard)"] += members
            continue
        blocked = []
        for m in members:
            a, size = known[m], sizes.get(m, 0)
            # A class getter's descriptor has CClass's real size (asserted against the .bss stride
            # in base/reflection/CClass.h), so a data name inside it is one of its fields, not a
            # neighbour; only another static or guard there means a wrong placement.
            exact = (m.startswith("_ZZ13fn_71") and m.endswith("vE7s_class")) \
                or m.endswith("13refl_GetClassEvE7s_class")  # base/reflection/ReflectedClass.h
            bs = static_bounds if exact else bounds
            i = bisect.bisect_right(bs, a)
            if i < len(bs) and a + size > bs[i]:
                blocked.append(f"{m} (0x{a:x}, 0x{size:x} bytes; next known address 0x{bs[i]:x})")
        if blocked:
            left["larger than the gap to the next known image address"] += blocked
            continue
        out += [(m, known[m]) for m in sorted(members)]
    return out, left


def write_image_tables(path: Path, lk: "Link", entries: list[Entry], runtime_globals: set[str],
                       demangled: dict[str, str], rows: dict[str, dict], statics: tuple = (),
                       silent_extra: list[tuple[str, int]] = (), bound: dict[int, str] | None = None,
                       host_imports: set[str] = frozenset()) -> dict:
    """image_tables.s: the tables the data loader (port/runtime/include/dread_port_loader.h) maps the
    dump with, from the link's own definitions (no game bytes):
      dread_port_functions        {address, code} for every function address the link can name: a
                                  global definition (its own fn_<addr> symbol first), else the alias
                                  target, the runtime function or the trap or jump thunk the link made
                                  for that address; sorted by address. The loader translates the
                                  game's code pointers (vtables, callbacks) through it.
      dread_port_imports          {name, code}: the runtime's nn::, nv:: and movie:: functions by mangled name, the C
                                  library names main imports, HOST_ABI_IMPORTS. The loader resolves
                                  the dump's symbol relocations through it.
      dread_port_data_references  every data address the link defines as an absolute symbol, sorted;
                                  the loader checks each lies in the mapped image.
      dread_port_initialisers     {address, code or 0}: main's .init_array in order (data/tu_map.csv),
                                  each static initialiser with the port's definition; the port's
                                  main runs them before nnMain, as the SDK does.
    Returns the counts."""
    def rank(d) -> tuple:
        return (d.tag != "own", d.kind != "T", d.symbol)

    functions: dict[int, str] = {}
    for addr in lk.code_defs:
        cands = lk.alias_candidates(addr)
        if cands:
            functions[addr] = min(cands, key=rank).symbol
    defined = dict(functions)  # real definitions only (no trap, jump or alias thunk)
    by_entry = 0
    for e in entries:
        if e.address is None or e.address in functions or e.cls not in ("function_alias", "import", "missing_function", "stdlib"):
            continue
        if (e.trap is not None and e.trap_fn == TRAP) or e.jump:
            functions[e.address] = e.symbol  # the thunk traps.s defines under the reference's name
        elif e.target and e.trap is None and not e.target.startswith("0x"):
            functions[e.address] = e.target
        else:
            continue
        by_entry += 1
    for sym, addr in silent_extra:
        functions.setdefault(addr, sym)
    # `bound` (cxx_by_address): a status-L function the runtime instantiates, reached only through
    # the game's code pointers (the string buffer's virtual functions in the game's own vtables).
    for addr, sym in sorted((bound or {}).items()):
        functions.setdefault(addr, sym)
    imports: dict[str, str] = {}
    for sym in sorted(runtime_globals):
        if demangled.get(sym, sym).startswith(("nn::", "nv::", "movie::")):
            imports[sym] = sym
    for row in rows.values():
        if row["name"].startswith(IMPORT_PREFIX):
            group, gname = import_group(row["name"])
            if group == "c" and (gname in C_LIBRARY or gname in runtime_globals):
                imports.setdefault(gname, gname)  # a C library name, or the NVN shim's nvnBootstrapLoader
    for name in HOST_ABI_IMPORTS:
        imports.setdefault(name, name)
    for name in sorted(host_imports):  # host_cxx_data_imports: the host's libc++
        imports.setdefault(name, name)
    data = sorted({e.address for e in entries if e.cls == "data" and e.address is not None} | {a for _, a in statics})
    # main's .init_array in its order (address order: data/tu_map.csv, one initialiser per unit),
    # with the port's definition of each or 0. On the console the SDK runs them before nnMain; the
    # port's main does (port/runtime/src/image.cpp), skipping the ones without a definition.
    with TU_MAP.open(encoding="utf-8", newline="") as fh:
        inits = sorted({int(r["init_fn"], 16) for r in csv.DictReader(fh) if r.get("init_fn")})

    def q(sym: str) -> str:
        return f'"{sym}"'
    lines = ["# Generated by tools/port_link.py: the data loader's tables (port/runtime/include/dread_port_loader.h).",
             '\t.section\t.data.rel.ro,"aw",@progbits', "\t.p2align\t3"]
    for name, count, body in (
            ("dread_port_functions", len(functions),
             [f"\t.quad\t0x{a:x}, {q(functions[a])}" for a in sorted(functions)]),
            ("dread_port_imports", len(imports),
             [f"\t.quad\t.Limport{i}, {q(sym)}" for i, sym in enumerate(imports.values())]),
            ("dread_port_data_references", len(data), [f"\t.quad\t0x{a:x}" for a in data]),
            ("dread_port_initialisers", len(inits),
             [f"\t.quad\t0x{a:x}, {q(defined[a]) if a in defined else 0}" for a in inits])):
        lines += [f"\t.globl\t{name}", f"{name}:", *body,
                  f"\t.globl\t{COUNT_NAME[name]}", f"{COUNT_NAME[name]}:", f"\t.quad\t{count}"]
    lines.append('\t.section\t.rodata.str1.1,"aMS",@progbits,1')
    lines += [f".Limport{i}:\n\t.asciz\t{q(n)}" for i, n in enumerate(imports)]
    lines.append('\t.section\t.note.GNU-stack,"",@progbits')
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    return {"functions": len(functions), "functions_from_references": by_entry, "imports": len(imports),
            "initialisers": len(inits), "initialisers_defined": sum(1 for a in inits if a in defined),
            "data_references": len(data)}


COUNT_NAME = {"dread_port_functions": "dread_port_function_count", "dread_port_imports": "dread_port_import_count",
              "dread_port_data_references": "dread_port_data_reference_count",
              "dread_port_initialisers": "dread_port_initialiser_count"}


VULKAN_NAME = re.compile(r"^vk[A-Z]\w*$")  # the Vulkan loader's C functions (--nvn links -lvulkan)
# Names a host library defines, or nothing does on purpose: libvpx's (the movie runtime links it when
# tools/build_libvpx.py built it) and the NVN shim's frame-texture access, which the movie runtime
# references weakly (null without --nvn). Not trapped.
HOST_NAMES = re.compile(r"^(vpx_\w*|dread_nvn_texture_\w+)$")


def host_pattern(nvn: bool) -> re.Pattern:
    """The names write_residue_traps leaves to the host: HOST_NAMES, and the Vulkan loader's with --nvn."""
    return re.compile(f"{HOST_NAMES.pattern}|{VULKAN_NAME.pattern}") if nvn else HOST_NAMES


def vpx_for(target: str) -> tuple[Path, Path] | None:
    """(libvpx.a, its include directory) built by tools/build_libvpx.py for `target`, or None."""
    triple = "x86_64-w64-mingw32" if ("mingw" in target or "windows" in target) else "x86_64-linux-gnu"
    lib = build_libvpx.library(triple)
    return (lib, build_libvpx.include_dir(triple)) if lib else None


def write_residue_traps(path: Path, residue: list[Entry], host: re.Pattern | None = None,
                        host_names: set[str] = frozenset()) -> dict:
    """residue.s, for the executable: a definition for every name link 2 leaves undefined that the
    host does not provide, so that the program links and fails only if it reaches one. A function
    (a named function without an address, an nn:: function no stub defines) is a thunk that passes
    its name to dread_port_missing_import; a vtable is two zero words (offset to top, type info) and
    64 slots of one such thunk; a data name is 0x100 zero bytes. Names `host` matches, and the
    `host_names` the host's libc++ defines (the C++ library's imports jump to them), are left to the
    host libraries the executable links. Returns the counts."""
    lines = ["# Generated by tools/port_link.py --executable: traps for the names link 2 leaves undefined.",
             "\t.text"]
    data, strings = [], ['\t.section\t.rodata.str1.1,"aMS",@progbits,1']
    counts: Counter[str] = Counter()
    for i, e in enumerate(r for r in residue if r.cls in ("vtable", "named_without_address", "nn_runtime")
                          and not (host and host.match(r.symbol)) and r.symbol not in host_names):
        label = f".Lresidue{i}"
        strings += [f"{label}:", f'\t.asciz\t"{e.demangled}"']
        thunk = f".Ltrap{i}"
        lines += [f"{thunk}:", f"\tleaq\t{label}(%rip), %rdi", "\tjmp\tdread_port_missing_import"]
        if e.cls == "vtable":
            data += ["\t.p2align\t3", f'\t.globl\t"{e.symbol}"', f'"{e.symbol}":', "\t.quad\t0, 0",
                     *[f"\t.quad\t{thunk}"] * 64]
            counts["vtable"] += 1
        elif "(" not in e.demangled and e.demangled.startswith("g_"):  # a data name (g_unk_..._target)
            data += ["\t.p2align\t4", f'\t.globl\t"{e.symbol}"', f'"{e.symbol}":', "\t.zero\t0x100"]
            counts["data"] += 1
        else:
            lines += [f'\t.globl\t"{e.symbol}"', f'\t.set\t"{e.symbol}", {thunk}']
            counts["function"] += 1
    lines += ["\t.data", *data, *strings, '\t.section\t.note.GNU-stack,"",@progbits']
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    return dict(counts)


def link_executable(cxx: str, target: str, flags: list[str], out: Path, whole_o: Path, residue: list[Entry],
                    image_base: int, libs: tuple[str, ...] = (), host: re.Pattern | None = None,
                    host_names: set[str] = frozenset()) -> dict | None:
    """<out>/dread: port/main.cpp, link 2's dread_whole.o and residue.s, linked by lld at a fixed
    base (no PIE: the game's data sit at fixed addresses and the code must stay within 2 GB of
    them) against the host's libc++ and C library. None (after printing why) when it fails."""
    if "linux" not in target:
        print(f"executable: not for {target} (ELF on Linux only so far)")
        return None
    residue_s, residue_o, main_o, exe = out / "residue.s", out / "residue.o", out / "main.o", out / "dread"
    counts = write_residue_traps(residue_s, residue, host, host_names)
    for cmd in ([cxx, f"--target={target}", "-c", str(residue_s), "-o", str(residue_o)],
                [cxx, *flags, str(MAIN_SRC), "-o", str(main_o)]):
        r = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace", cwd=ROOT)
        if r.returncode != 0:
            print(f"EXECUTABLE FAILED: {' '.join(cmd[-3:])}\n" + "\n".join(r.stderr.splitlines()[:20]))
            return None
    # Not PIE, but with the position-independent start files: the plain crtbegin.o addresses its
    # tables with 32-bit absolute relocations, which no base above 4 GB satisfies.
    crt = {}
    for name in ("Scrt1.o", "crti.o", "crtbeginS.o", "crtendS.o", "crtn.o"):
        r = subprocess.run([cxx, f"--target={target}", f"-print-file-name={name}"], capture_output=True, text=True)
        crt[name] = r.stdout.strip()
    # --no-relax: lld turns a GOT-relative `add sym@GOTPCREL(%rip), %reg` into `add $sym, %reg` in a
    # non-PIE program, a sign-extended 32-bit immediate that cannot hold an address above 2 GB; the
    # executable lives at 0x7173000000, so unk_prop::Key's table address came out truncated.
    cmd = [cxx, f"--target={target}", "-fuse-ld=lld", "-stdlib=libc++", "-no-pie", "-nostartfiles", "-Wl,--no-relax",
           f"-Wl,--image-base=0x{image_base:x}", "-o", str(exe), crt["Scrt1.o"], crt["crti.o"], crt["crtbeginS.o"],
           str(main_o), str(whole_o), str(residue_o), *libs, "-lpthread", "-lm", crt["crtendS.o"], crt["crtn.o"]]
    t0 = time.time()
    r = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace", cwd=ROOT)
    dt = time.time() - t0
    if r.returncode != 0:
        errs = r.stderr.splitlines()
        print(f"EXECUTABLE FAILED ({rel(exe)}, {len(errs)} lines):")
        print("\n".join(errs[:40]))
        return None
    print(f"executable: {rel(exe)} in {dt:.1f} s ({exe.stat().st_size / 1e6:.1f} MB), base 0x{image_base:x};"
          f" residue traps: {', '.join(f'{k} {v}' for k, v in sorted(counts.items()))}")
    return {"output": rel(exe), "bytes": exe.stat().st_size, "seconds": round(dt, 2),
            "image_base": f"0x{image_base:x}", "residue_traps": counts, "command": cmd}


def summarize(entries: list[Entry], examples: int, keep_empty: bool) -> dict:
    """Counts per class and sub-class, with examples, for the report and the JSON."""
    out: dict = {}
    for cls in CLASS_ORDER:
        es = [e for e in entries if e.cls == cls]
        if not es and not keep_empty:
            continue
        d: dict = {"symbols": len(es)}
        addrs = {e.address for e in es if e.address is not None}
        if addrs:
            d["addresses"] = len(addrs)
        subs = Counter(e.sub for e in es)
        d["flags"] = dict(sorted(Counter(f for e in es for f in e.flags).items()))
        if cls == "function_alias":
            d["abi"] = {s: {"symbols": subs.get(s, 0), "note": ABI_NOTE[s],
                            "examples": [{"reference": e.demangled, "definition": e.target}
                                         for e in es if e.sub == s][:examples]}
                        for s in ABI_ORDER}
            d["signature_when_called_or_not"] = dict(sorted(Counter(e.signature for e in es).items()))
            multi = [e for e in es if e.candidates > 1]
            d["several_definitions"] = {"aliases": len(multi), "addresses": len({e.address for e in multi})}
            d["trapped"] = sum(1 for e in es if e.trap is not None)
        elif cls == "missing_function":
            by_status: dict = {}
            for st in sorted(subs):
                sel = [e for e in es if e.sub == st]
                sel_addrs = {e.address: e for e in sel}
                by_status[st] = {"symbols": len(sel), "addresses": len(sel_addrs),
                                 "called": sum(1 for e in sel if "called" in e.flags),
                                 "bytes": sum(e.size for e in sel_addrs.values()),
                                 "examples": [e.demangled for e in sel[:examples]]}
            d["by_status"] = by_status
        elif cls == "import":
            d["by_group"] = {s: {"symbols": subs[s], "addresses": len({e.address for e in es if e.sub == s}),
                                 "flags": dict(sorted(Counter(f for e in es if e.sub == s for f in e.flags).items())),
                                 "examples": [e.demangled for e in es if e.sub == s][:examples]}
                             for s in sorted(subs)}
        elif cls == "data":
            d["namespaced_references"] = subs.get("namespaced", 0)
            pc = [e for e in es if e.pc_relative]
            d["pc_relative"] = {"symbols": len(pc), "addresses": len({e.address for e in pc}),
                                "relocations": sum(e.pc_relative for e in pc),
                                "note": f"{PC_RELATIVE} relocations: the declarations with visibility(\"hidden\"); the final"
                                        " image must sit within 2 GB of the game's addresses"}
            d["examples"] = [e.demangled for e in es[:examples]]
        else:
            d["by_kind"] = dict(sorted(subs.items()))
            d["names"] = sorted(e.demangled + (f" -> {e.jump}" if e.jump else "") for e in es)
        out[cls] = d
    return out


def flags_text(flags: dict) -> str:
    return ", ".join(f"{k} {v}" for k, v in flags.items())


def print_summary(title: str, summary: dict, examples: int) -> None:
    total = sum(d["symbols"] for d in summary.values())
    print(f"{title}: {total} undefined symbols")
    for cls, d in summary.items():
        line = f"  {d['symbols']:6d} symbols"
        if "addresses" in d:
            line += f" {d['addresses']:6d} addresses"
        print(f"{line}  {CLASS_TITLE[cls]}")
        if cls == "function_alias":
            for s in ABI_ORDER:
                a = d["abi"][s]
                if a["symbols"]:
                    print(f"           {a['symbols']:6d}  {s}: {a['note']}")
                    for ex in a["examples"][:examples]:
                        print(f"                   ref {ex['reference']}")
                        print(f"                   def {ex['definition']}")
            print(f"           signature verdict over all {d['symbols']} (called or not): "
                  + flags_text(d["signature_when_called_or_not"]))
            sd = d["several_definitions"]
            print(f"           flags: {flags_text(d['flags'])}; several distinct definitions (chosen by signature):"
                  f" {sd['aliases']} aliases ({sd['addresses']} addresses); trapped instead of aliased: {d['trapped']}")
        elif cls == "missing_function":
            for st, s in d["by_status"].items():
                print(f"           {s['symbols']:6d} symbols {s['addresses']:6d} addresses {s['bytes']:10,d} bytes"
                      f"  status {st} (called {s['called']})"
                      + (f"  e.g. {', '.join(s['examples'][:examples])}" if s["examples"] else ""))
        elif cls == "import":
            for g, s in d["by_group"].items():
                fl = flags_text(s["flags"])
                print(f"           {s['symbols']:6d} symbols {s['addresses']:6d} addresses  {g}" + (f"  [{fl}]" if fl else "")
                      + f"  e.g. {', '.join(s['examples'][:examples])}")
        elif cls == "data":
            pc = d["pc_relative"]
            print(f"           namespaced references {d['namespaced_references']}"
                  + (f", flags: {flags_text(d['flags'])}" if d["flags"] else "")
                  + f"  e.g. {', '.join(d['examples'][:examples])}")
            print(f"           PC-relative ({PC_RELATIVE}, the hidden declarations): {pc['relocations']} relocations"
                  f" against {pc['symbols']} symbols ({pc['addresses']} addresses)")
        else:
            print(f"           {flags_text(d['by_kind'])}  e.g. {', '.join(d['names'][:examples])}")


def boot_slice(version: str, lk: Link, entries: list[Entry], runtime_by_name: dict[str, list[str]],
               out_csv: Path, lifted: frozenset = frozenset(), title: str = "") -> dict | None:
    """Coverage of every function reachable from nnMain; writes out_csv (the ones without a definition).
    `lifted`: addresses only the semantic lifts define (--lifted), counted in their own column."""
    try:
        g = callgraph.CallGraph(version)
    except SystemExit as e:
        print(f"boot slice: skipped ({e})")
        return None
    reach = g.reachable(callgraph.NNMAIN)
    imports = {a for a in reach if callgraph.is_import(g.funcs[a])}
    funcs = reach - imports
    aliased = {e.address for e in entries if e.cls == "function_alias"}
    hosted = {e.address for e in entries if e.cls == "stdlib" and e.address is not None}  # the host's by address
    _, callers = g.collapsed()
    table: dict[str, Counter] = defaultdict(Counter)
    bytes_none: Counter = Counter()
    missing_rows = []
    for a in funcs:
        row = g.funcs[a]
        if a in lifted:
            cover = "lifted"
        elif a in lk.code_defs:
            cover = "aliased" if a in aliased else "defined"
        elif a in hosted:
            cover = "host"
        else:
            cover = "none"
            bytes_none[row["status"]] += row["size"]
            missing_rows.append((a, row, len(set(callers[a]) & reach)))
        table[row["status"]][cover] += 1
    missing_rows.sort(key=lambda t: (-t[2], t[0]))
    with out_csv.open("w", newline="", encoding="utf-8") as fh:
        w = csv.writer(fh, lineterminator="\n")
        w.writerow(["address", "size", "name", "status", "callers_in_slice"])
        for a, row, n in missing_rows:
            w.writerow([f"0x{a:x}", row["size"], row["name"], row["status"], n])
    imp: dict[str, Counter] = defaultdict(Counter)
    for a in imports:
        group, name = import_group(g.funcs[a]["name"])
        key = name if group == "nn" else {"c": "C library", "cxx": "host C++ library"}.get(group, name)
        imp[key]["reached"] += 1
        if group in ("nn", "other") and g.funcs[a]["name"][len(IMPORT_PREFIX):] in runtime_by_name:
            imp[key]["runtime"] += 1
    covers = ("defined", "aliased", "host", "lifted", "none") if lifted else ("defined", "aliased", "host", "none")
    result = {
        "root": f"0x{callgraph.NNMAIN:x}", "reachable": len(reach), "imports_reached": len(imports),
        "functions": len(funcs),
        "by_status": {st: {"functions": sum(c.values()), **{k: c[k] for k in covers}, "bytes_none": bytes_none[st]}
                      for st, c in sorted(table.items())},
        "totals": {k: sum(c[k] for c in table.values()) for k in covers},
        "bytes_none": sum(bytes_none.values()),
        "imports": {k: dict(v) for k, v in sorted(imp.items())},
        "missing_csv": rel(out_csv),
        "caveat": callgraph.CAVEAT,
    }
    print(f"boot slice{title} (reachable from nnMain, 0x{callgraph.NNMAIN:x}): {len(reach)} functions,"
          f" {len(imports)} imports, {len(funcs)} game functions")
    print("  status  functions" + "".join(f"{k:>10s}" for k in covers) + "   bytes(none)")
    for st, c in result["by_status"].items():
        print(f"  {st:6s} {c['functions']:10d}" + "".join(f"{c[k]:10d}" for k in covers) + f" {c['bytes_none']:13,d}")
    t = result["totals"]
    print(f"  {'all':6s} {len(funcs):10d}" + "".join(f"{t[k]:10d}" for k in covers) + f" {result['bytes_none']:13,d}")
    print("  imports reached: " + ", ".join(f"{k} {v['reached']}" + (f" (runtime {v['runtime']})" if v.get("runtime") else "")
                                           for k, v in result["imports"].items()))
    print(f"  worklist: {rel(out_csv)} ({len(missing_rows)} functions without a definition, by callers in the slice)")
    print(f"  {callgraph.CAVEAT}")
    return result


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True, help="game version (data/functions/, the Ghidra export)")
    ap.add_argument("--objects", default=str(ROOT / "build" / "port" / "sweep"), help="the sweep's objects")
    ap.add_argument("--out", default=str(ROOT / "build" / "port" / "link"), help="output directory")
    ap.add_argument("--cxx", default=None, help="host clang++ (default: $CXX, the LLVM install, PATH)")
    ap.add_argument("--target", default=None, help="target triple (default: as tools/port_sweep.py)")
    ap.add_argument("--stdlib", choices=port_sweep.STDLIBS, default="project",
                    help="standard library headers for the runtime and library objects, as the sweep's option"
                         " (use the one the sweep's objects were built with)")
    ap.add_argument("--system-stdlib", action="store_true", help="the same as --stdlib host")
    ap.add_argument("--examples", type=int, default=3, help="examples printed per class (default 3)")
    ap.add_argument("--alias-mismatch", action="store_true",
                    help="emit the --defsym for a called alias whose argument classes differ (default: a trap at the call)")
    ap.add_argument("--lifted", help="a tools/port_lift.py output directory (build/port/lifted): link its objects too "
                                     "and report the boot slice with and without them")
    ap.add_argument("--no-libraries", action="store_true",
                    help="leave lib/lua and lib/dlmalloc out of the link (their status-L functions become missing)")
    ap.add_argument("--addresses", default=str(ADDRESSES),
                    help="tools/port_addresses.py's output: original addresses of vtables and names without one"
                         " (default build/port/addresses.json, used when present)")
    ap.add_argument("--no-addresses", action="store_true", help="ignore --addresses")
    ap.add_argument("--capture", default="",
                    help="ADDR[,ADDR...]: missing functions whose trap first writes their entry state to $DREAD_SNAPSHOTS"
                         " (port/runtime/src/capture.cpp), for tools/port_lift.py's oracle (needs --abi-args)")
    ap.add_argument("--abi-args", default=str(ABI_ARGS),
                    help="tools/abi_facts.py --export-json's output: the argument registers each function reads, which"
                         " clears a call whose classes interleave unlike its lifted definition's (default"
                         " build/port/abi_args.json, used when present)")
    ap.add_argument("--bindings", default=str(BINDINGS),
                    help="constructors and destructors placed by hand (default port/bindings.tsv, used when present)")
    ap.add_argument("--no-bindings", action="store_true", help="ignore --bindings")
    ap.add_argument("--executable", action="store_true",
                    help="after link 2, link <out>/dread: port/main.cpp, dread_whole.o and a trap for every name"
                         " still undefined that is not the host's (an ELF target only; see write_residue_traps)")
    ap.add_argument("--nvn", action="store_true",
                    help="link the NVN shim (port/nvn) as the game's NVN and the system's Vulkan loader: run it in"
                         " the Vulkan image (DREAD_PORT_IMAGE=dread-port-linux-vulkan); without it the game's"
                         " nvnBootstrapLoader is a trap")
    ap.add_argument("--no-vpx", action="store_true",
                    help="build the movie runtime without libvpx even when tools/build_libvpx.py built it")
    ap.add_argument("--vulkan-include", help="Vulkan headers for --nvn (default: the pinned copy in the tool cache,"
                                             " python tools/fetch_toolchains.py vulkan-headers-1.4.328)")
    ap.add_argument("--image-base", default=f"0x{IMAGE_BASE:x}",
                    help=f"the executable's fixed base (default 0x{IMAGE_BASE:x}: within 2 GB of all the"
                         " game's PC-relative data, above the image's .bss)")
    args = ap.parse_args()
    known: dict[str, int] = {}
    abi_reads = load_abi_reads(Path(args.abi_args))
    if abi_reads:
        print(f"abi args: {len(abi_reads)} functions ({rel(Path(args.abi_args))})")
    if not args.no_addresses and Path(args.addresses).is_file():
        placed = json.loads(Path(args.addresses).read_text(encoding="utf-8"))
        known = {sym: int(e["address"], 16) for sym, e in placed.get("resolved", {}).items()}
        print(f"addresses: {len(known)} symbols placed from matched code ({rel(Path(args.addresses))};"
              f" {len(placed.get('conflicts', {}))} left out: their uses disagree)")
    rows, _ = check.load_csv()
    if not args.no_bindings and Path(args.bindings).is_file():
        known, notes = merge_bindings(known, read_bindings(Path(args.bindings)), rows)
        print(f"bindings: {len(notes.get('bound', []))} constructors and destructors placed by {rel(Path(args.bindings))}"
              + "".join(f"; {len(v)} {k}" for k, v in sorted(notes.items()) if k != "bound"))
        for k, v in sorted(notes.items()):
            if k not in ("bound", "redundant"):
                for sym in v:
                    print(f"  {k}: {sym}")

    cxx = args.cxx or port_sweep.host_cxx()
    target = args.target or port_sweep.default_target(cxx)
    lld, nm, objdump = find_tool(cxx, "ld.lld"), find_tool(cxx, "llvm-nm"), find_tool(cxx, "llvm-objdump")
    if not lld or not nm:
        raise SystemExit(f"ld.lld and llvm-nm are needed next to {cxx} or on PATH (found: lld={lld}, nm={nm})")
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    flags = [f"--target={target}", *port_sweep.HOST_FLAGS, "-w"]
    flags += port_sweep.stdlib_flags(port_sweep.stdlib_mode(args))
    flags += [*port_sweep.project_includes(), "-I", str(RUNTIME_INCLUDE)]
    print(f"port link: target {target}, {port_sweep.compiler_version(cxx)}, {Path(lld).name}, {Path(nm).name}"
          + (f", {Path(objdump).name}" if objdump else ", no llvm-objdump (calls and address takes not told apart)"))

    # a. the runtime, compiled as the sweep compiles, the vendored libraries and the sweep's objects.
    # With libvpx built for the target the movie runtime decodes (port/runtime/src/movie.cpp).
    vpx = None if args.no_vpx else vpx_for(target)
    runtime_flags = [*flags, "-DDREAD_PORT_VPX", "-isystem", str(vpx[1])] if vpx else flags
    print(f"movie: libvpx {rel(vpx[0]) if vpx and vpx[0].is_relative_to(ROOT) else vpx[0] if vpx else 'not built'}"
          + ("" if vpx else " (movies have no tracks; python tools/build_libvpx.py in the port's container)"))
    runtime_objs = compile_runtime(cxx, runtime_flags, out / "runtime")
    if args.nvn:
        vk = vulkan_include(args.vulkan_include)
        if not vk or not (vk / "vulkan" / "vulkan_core.h").is_file():
            raise SystemExit("--nvn needs the Vulkan headers: python tools/fetch_toolchains.py vulkan-headers-1.4.328"
                             " or --vulkan-include")
        nvn_objs = compile_nvn(cxx, flags, vk, out / "nvn")
        print(f"nvn: {len(nvn_objs)} objects of the NVN shim compiled to {rel(out / 'nvn')} (Vulkan headers {vk})")
        runtime_objs += nvn_objs
    lib_objs = [] if args.no_libraries else compile_libraries(cxx, flags, out / "lib")
    objs, missing_objs, skipped = collect_objects(Path(args.objects), read_sample_duplicates())
    if not objs:
        raise SystemExit(f"no objects under {rel(Path(args.objects))}: run tools/port_sweep.py --version {args.version} first")
    print(f"objects: {len(objs)} from {rel(Path(args.objects))}, {len(skipped)} sample duplicates left out"
          f" ({rel(SAMPLE_DUPLICATES)}), {len(runtime_objs)} runtime objects compiled to {rel(out / 'runtime')}, "
          + (f"{len(lib_objs)} library objects (lib/lua, lib/dlmalloc) compiled to {rel(out / 'lib')}" if lib_objs
             else "no library objects (--no-libraries)"))
    if missing_objs:
        print(f"  {len(missing_objs)} sources have no object (the sweep must run first; continuing without them):")
        for m in missing_objs[:10]:
            print(f"    {m}")

    # b. the relocatable link of the game (the libraries are part of it: main links them statically)
    objects_rsp = out / "objects.rsp"
    write_rsp(objects_rsp, [quote(o) for o in [*objs, *lib_objs]])
    game_o = out / "dread_game.o"
    r, dt1 = link(lld, game_o, [f"@{objects_rsp.as_posix()}"])
    if r.returncode != 0:
        print(f"LINK FAILED ({rel(game_o)}):")
        print("\n".join(r.stderr.splitlines()[:40]))
        return 1
    print(f"link 1: {rel(game_o)} in {dt1:.1f} s ({game_o.stat().st_size / 1e6:.1f} MB), no duplicate symbols")

    # c. symbols, demangled once, resolved to addresses
    symbols = nm_symbols(nm, game_o)
    rt_symbols = [(obj, nm_symbols(nm, obj)) for obj in runtime_objs]
    names = sorted({s for _, s in symbols} | {s for _, syms in rt_symbols for _, s in syms})
    try:
        demangled = asmdiff.demangle(names, strip=False)
    except OSError as e:
        raise SystemExit(f"llvm-cxxfilt is needed ({asmdiff.cxxfilt()}): {e}")
    resolver = Resolver(rows)
    lk = Link(symbols, demangled, resolver, relocations(objdump, game_o), known)
    lk1 = lk  # (link 1, before any semantic lifts)
    runtime_symbols = {s for _, syms in rt_symbols for k, s in syms if k in CODE_KINDS}
    runtime_by_name: dict[str, list[str]] = defaultdict(list)
    for s in sorted(runtime_symbols):
        runtime_by_name[asmdiff.strip_params(demangled.get(s, s))].append(s)
    overloaded = [int(a, 16) for a, r in rows.items() if r["name"].startswith(IMPORT_PREFIX)
                  and len(runtime_by_name.get(r["name"][len(IMPORT_PREFIX):], ())) > 1]
    imported = import_names(args.version, overloaded)
    host_exports = host_cxx_exports(cxx, target, nm) if args.executable else set()
    host_cxx = host_cxx_imports(args.version, rows, host_exports)
    host_data = host_cxx_data_imports(args.version, host_exports)
    if host_cxx:
        print(f"imports: {len(host_cxx)} of the C++ library's jump to the host's libc++ by their console names,"
              f" {len(host_data)} of its names the data loader binds to the host's")
    instances = cxx_by_address(args.version, rows, runtime_symbols)
    if instances:
        print(f"C++ library: {len(instances)} status-L functions bound to the runtime's instances")
        host_cxx = {**host_cxx, **instances}
    print(f"symbols: {lk.defined_entries} defined entries ({len(lk.defined_symbols)} distinct names),"
          f" {len(lk.undefined)} undefined;"
          f" {len(lk.code_defs)} addresses have a function definition"
          f" ({', '.join(f'{k} {v}' for k, v in sorted(lk.def_rules.items()))};"
          f" a pointer-only mention defines nothing: {len(lk.pointer_only)} addresses),"
          f" {len(lk.unresolved_code)} global functions resolve to no address (anchors, pads, statics' users),"
          f" {lk.vtables_defined} vtables defined;"
          f" runtime: {len(runtime_symbols)} functions")

    # d. classification
    entries = classify(lk, runtime_by_name, runtime_symbols, args.alias_mismatch, known, imported, host_cxx,
                       abi_reads)
    summary = summarize(entries, args.examples, keep_empty=True)
    assert sum(d["symbols"] for d in summary.values()) == len(entries) == len(lk.undefined)
    print()
    print_summary("classification", summary, args.examples)

    # e. the boot slice
    print()
    slice_ = boot_slice(args.version, lk, entries, runtime_by_name, out / "boot_missing.csv")

    # e2. with the semantic lifts (tools/port_lift.py): a second first link, the slice again, and the
    # lifted link is the one the aliases, traps and residue below are computed on
    lifted_report = None
    if args.lifted:
        ldir = Path(args.lifted)
        manifest = json.loads((ldir / "manifest.json").read_text(encoding="utf-8")) \
            if (ldir / "manifest.json").is_file() else {}
        stale = [s for s, h in manifest.get("sources", {}).items()
                 if (ROOT / s).is_file() and port_lift_blob(s) != h]
        lobjs, kept, dropped, silenced = sorted((ldir / "obj").glob("fn_*.o")), [], [], []
        overrides = manifest_overrides(manifest, {int(o.stem[3:], 16) for o in lobjs})
        patched, replaced, left = override_objects(find_tool(cxx, "llvm-objcopy"), nm, objdump, overrides,
                                                   Path(args.objects), resolver, out / "overrides")
        for o in lobjs:
            a = int(o.stem[3:], 16)
            if silent_range(a) and a not in lk.code_defs:
                silenced.append(a)  # a library the port stands in for silently: never half lifted
                continue
            (dropped if a in lk.code_defs and a not in replaced else kept).append((a, o))
        print()
        print(f"lifted: {len(lobjs)} semantic lifts in {rel(ldir)} ({manifest.get('generator', 'no manifest')}"
              + (f"; generated by older versions of {', '.join(stale)}: rerun tools/port_lift.py" if stale else "")
              + f"); {len(dropped)} left out because the sources now define them"
              + (f", {len(silenced)} because they are in a silent range ({', '.join(sorted({silent_range(a) for a in silenced}))})"
                 if silenced else ""))
        if overrides:
            print(f"overrides: {len(replaced)} of {len(overrides)} lifts replace their src/lifted definition"
                  f" ({len(patched)} objects patched under {rel(out / 'overrides')})"
                  + "".join(f"; {len(v)} left as they are, {k}" for k, v in sorted(left.items())))
        lifted_rsp = out / "objects_lifted.rsp"
        write_rsp(lifted_rsp, [quote(o) for _, o in kept])
        lifted_o = out / "dread_game_lifted.o"
        if patched:
            # the game again, with the patched copies in place of the objects they replace
            game_rsp = out / "objects_overridden.rsp"
            write_rsp(game_rsp, [quote(patched.get(o, o)) for o in [*objs, *lib_objs]])
            inputs = [f"@{game_rsp.as_posix()}", f"@{lifted_rsp.as_posix()}"]
        else:
            inputs = [str(game_o), f"@{lifted_rsp.as_posix()}"]
        r, dtl = link(lld, lifted_o, inputs)
        if r.returncode != 0:
            print(f"LINK FAILED ({rel(lifted_o)}):")
            print("\n".join(r.stderr.splitlines()[:40]))
            return 1
        print(f"link 1L: {rel(lifted_o)} in {dtl:.1f} s, no duplicate symbols")
        lsyms = nm_symbols(nm, lifted_o)
        new_names = sorted({s for _, s in lsyms} - set(demangled))
        if new_names:
            demangled.update(asmdiff.demangle(new_names, strip=False))
        lk = Link(lsyms, demangled, resolver, relocations(objdump, lifted_o), known)
        entries = classify(lk, runtime_by_name, runtime_symbols, args.alias_mismatch, known, imported, host_cxx,
                       abi_reads)
        game_o = lifted_o
        print()
        lifted_slice = boot_slice(args.version, lk, entries, runtime_by_name, out / "boot_unlifted.csv",
                                  frozenset(a for a, _ in kept), " with the semantic lifts")
        lifted_report = {"dir": rel(ldir), "generator": manifest.get("generator"), "stale_sources": stale,
                         "objects": len(lobjs), "linked": len(kept),
                         "left_out_defined_in_sources": [f"0x{a:x}" for a, _ in dropped],
                         "overrides": {"requested": len(overrides), "replaced": [f"0x{a:x}" for a in sorted(replaced)],
                                       "left": {k: [f"0x{a:x}" for a in v] for k, v in sorted(left.items())}},
                         "link": {"output": rel(lifted_o), "seconds": round(dtl, 2), "undefined": len(lk.undefined)},
                         "boot_slice": lifted_slice}

    # e3. lifted code passing its AArch64 va_list to a host definition (va_list_handoffs)
    objects_dir = Path(args.objects)
    lifted_objs = [o for o in objs if o.relative_to(objects_dir).parts[0] == "lifted"]
    if args.lifted:
        lifted_objs += [o for _, o in kept]
    handoffs = va_list_handoffs(nm, lk, lifted_objs)
    print()
    print(f"va_list: {len(handoffs)} references from lifted code to a definition that takes a va_list"
          + (" (lift the callee too, or hand-write the caller):" if handoffs else ""))
    for h in handoffs[:args.examples]:
        print(f"    {h['object']}: {h['reference']} -> {h['definition']}")

    # f. aliases, traps, the second link
    aliases = [e for e in entries if e.target and e.trap is None
               and e.cls in ("function_alias", "data", "import", "vtable")]
    statics, statics_left = bound_statics(nm_symbols(nm, game_o), symbol_sizes(nm, game_o), known,
                                          {e.address for e in entries if e.cls == "data" and e.address is not None})
    vtables = bound_vtables(nm_symbols(nm, game_o), known)
    aliases_rsp = out / "aliases.rsp"
    write_rsp(aliases_rsp, [f"--defsym={e.symbol}={e.target}" for e in aliases]
              + [f"--defsym={s}=0x{a:x}" for s, a in statics]
              + [f"--defsym={s}=0x{a:x}" for s, a in vtables])
    traps_s, traps_o = out / "traps.s", out / "traps.o"
    for e in entries:
        if e.trap is not None and e.trap_fn == TRAP and e.trap == e.address and silent_range(e.address):
            e.silent = True
    named = {e.address for e in entries if e.address is not None}
    silent_extra = [(f"dread_silent_{int(r['address'], 16):x}", int(r["address"], 16)) for r in rows.values()
                    if r["status"] in ("L", "U") and silent_range(int(r["address"], 16))
                    and not r["name"].startswith(IMPORT_PREFIX) and int(r["address"], 16) not in named
                    and not lk.alias_candidates(int(r["address"], 16))]
    capture: set[int] = set()
    for a in (int(x, 16) for x in args.capture.split(",") if x):
        why = capturable(abi_reads.get(a))
        if why:
            print(f"capture: fn_{a:x} left out: {why}")
        else:
            capture.add(a)
    traps, jumps = write_traps(traps_s, entries, silent_extra, capture)
    if capture:
        print(f"capture: {len(capture)} missing functions save their entry state ($DREAD_SNAPSHOTS,"
              f" port/runtime/src/capture.cpp)")
    r = subprocess.run([cxx, f"--target={target}", "-c", str(traps_s), "-o", str(traps_o)],
                       capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0:
        print(f"LINK FAILED: {rel(traps_s)} does not assemble:\n" + "\n".join(r.stderr.splitlines()[:20]))
        return 1
    tables_s, tables_o = out / "image_tables.s", out / "image_tables.o"
    # a local one cannot be named; data too (an SDK data import such as nn::hid's sampling interval)
    runtime_globals = {s for _, syms in rt_symbols for k, s in syms if k in "TWDR"}
    tables = write_image_tables(tables_s, lk, entries, runtime_globals, demangled, rows, tuple(statics),
                                silent_extra, instances, host_data)
    r = subprocess.run([cxx, f"--target={target}", "-c", str(tables_s), "-o", str(tables_o)],
                       capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0:
        print(f"LINK FAILED: {rel(tables_s)} does not assemble:\n" + "\n".join(r.stderr.splitlines()[:20]))
        return 1
    alias_counts = Counter(e.cls for e in aliases)
    print()
    print(f"link inputs: {rel(aliases_rsp)} with {len(aliases)} --defsym"
          f" (function {alias_counts['function_alias']}, data {alias_counts['data']}, import {alias_counts['import']});"
          f" {rel(traps_s)} with {traps} traps and {jumps} jumps to the host's library;"
          f" {rel(tables_s)} with the data loader's tables: {tables['functions']} functions"
          f" ({tables['functions_from_references']} through an alias, the runtime or a thunk),"
          f" {tables['imports']} imports, {tables['data_references']} data references,"
          f" {tables['initialisers_defined']} of {tables['initialisers']} static initialisers defined")
    silent_named = sum(1 for e in entries if e.silent)
    print(f"silent: {silent_named + len(silent_extra)} nn::atk functions return zero ({silent_named} named, {len(silent_extra)} reached only through the game's code pointers)")
    print(f"statics: {len(statics)} function-local statics and guards of inline functions bound to the image"
          + "".join(f"; {len(v)} left in the executable, {k}" for k, v in sorted(statics_left.items())))
    print(f"vtables: {len(vtables)} weak vtable copies replaced by the image's (address from matched code)")
    # Every split static (the risky class: the game and the port each keep their own copy), once:
    # a guard only when its static is not listed too.
    split = statics_left.get(SPLIT_STATIC, ())
    for s in split:
        if s.startswith("_ZGVZ") and "_ZZ" + s[len("_ZGVZ"):] in split:
            continue
        print(f"    split: {demangled.get(s, s)} (image 0x{known[s]:x})")
    whole_o = out / "dread_whole.o"
    r, dt2 = link(lld, whole_o, [str(game_o), *map(str, runtime_objs), str(traps_o), str(tables_o),
                                 f"@{aliases_rsp.as_posix()}"])
    if r.returncode != 0:
        print(f"LINK FAILED ({rel(whole_o)}):")
        print("\n".join(r.stderr.splitlines()[:40]))
        return 1
    whole = Link(nm_symbols(nm, whole_o), demangled, resolver, relocations(objdump, whole_o), known)
    residue_entries = classify(whole, runtime_by_name, runtime_symbols, args.alias_mismatch, known,
                               abi_reads=abi_reads)
    residue = summarize(residue_entries, args.examples, keep_empty=False)
    print(f"link 2: {rel(whole_o)} in {dt2:.1f} s ({whole_o.stat().st_size / 1e6:.1f} MB)")
    print_summary("residue", residue, args.examples)
    stub_namespaces = sorted({e.sub for e in entries if e.cls == "import" and "stub_needed" in e.flags})
    stub_names = sorted({e.demangled for e in residue_entries if e.cls == "nn_runtime"})
    print(f"runtime stubs needed: imports in {len(stub_namespaces)} namespaces ({', '.join(stub_namespaces)});"
          f" by name {len(stub_names)}" + (f" ({', '.join(stub_names)})" if stub_names else ""))

    # f2. the executable
    exe_report = None
    if args.executable:
        exe_report = link_executable(cxx, target, flags, out, whole_o, residue_entries, int(args.image_base, 16),
                                     (*((str(vpx[0]),) if vpx else ()), *(("-lvulkan",) if args.nvn else ())),
                                     host_pattern(args.nvn), (set(host_cxx.values()) & host_exports) | host_data)
        if exe_report is None:
            return 1

    # g. the JSON
    missing_list: dict[int, dict] = {}
    for e in entries:
        if e.cls == "missing_function" and e.address is not None:
            m = missing_list.setdefault(e.address, {"address": f"0x{e.address:x}", "size": e.size, "name": e.name,
                                                    "status": e.status, "called": False, "symbols": []})
            m["symbols"].append(e.demangled)
            m["called"] = m["called"] or "called" in e.flags
    report = {
        "version": args.version, "target": target, "compiler": port_sweep.compiler_version(cxx),
        "tools": {"cxx": cxx, "lld": lld, "nm": nm, "objdump": objdump, "cxxfilt": asmdiff.cxxfilt()},
        "flags": flags, "out": rel(out),
        "inputs": {"objects": len(objs), "objects_dir": rel(Path(args.objects)), "sources_without_object": missing_objs,
                   "sample_duplicates": skipped, "runtime_objects": [rel(o) for o in runtime_objs],
                   "library_objects": [rel(o) for o in lib_objs], "library_flags": LIBRARY_FLAGS},
        "options": {"alias_mismatch": args.alias_mismatch, "no_libraries": args.no_libraries, "nvn": args.nvn},
        "link1": {"output": rel(out / 'dread_game.o'), "bytes": (out / 'dread_game.o').stat().st_size, "seconds": round(dt1, 2),
                  "defined_entries": lk1.defined_entries, "defined_names": len(lk1.defined_symbols),
                  "undefined": len(lk1.undefined)},
        "definitions": {"addresses": len(lk1.code_defs), "rules": dict(sorted(lk1.def_rules.items())),
                        "pointer_only_addresses": len(lk1.pointer_only),
                        "unresolved_global_functions": sorted(lk1.unresolved_code), "vtables_defined": lk1.vtables_defined,
                        "runtime_functions": sorted(demangled.get(s, s) for s in runtime_symbols)},
        "classes": summary,
        "aliases": [{"symbol": e.demangled, "mangled": e.symbol, "target": e.target, "abi": e.sub,
                     "signature": e.signature, "flags": e.flags, "candidates": e.candidates,
                     "trapped": e.trap is not None}
                    for e in entries if e.cls == "function_alias"],
        "host_by_address": [{"symbol": e.demangled, "address": f"0x{e.address:x}", "name": e.name, "host": e.jump}
                            for e in entries if e.cls == "stdlib" and e.address is not None],
        "missing_functions": sorted(missing_list.values(), key=lambda m: m["address"]),
        "imports": [{"symbol": e.demangled, "address": f"0x{e.address:x}", "name": e.name, "group": e.sub,
                     "flags": e.flags, "target": e.target or e.jump} for e in entries if e.cls == "import"],
        "boot_slice": slice_,
        "lifted": lifted_report,
        "va_list_handoffs": handoffs,
        "link_inputs": {"aliases": rel(aliases_rsp), "defsyms": len(aliases), "defsyms_by_class": dict(alias_counts),
                        "traps": rel(traps_s), "trap_thunks": traps, "jump_thunks": jumps,
                        "image_tables": rel(tables_s), "image_table_counts": tables,
                        "bound_statics": {"bound": [{"symbol": s, "address": f"0x{a:x}"} for s, a in statics],
                                          "left": dict(sorted(statics_left.items()))}},
        "vtables_bound": [s for s, _ in vtables],
        "executable": exe_report,
        "link2": {"output": rel(whole_o), "bytes": whole_o.stat().st_size, "seconds": round(dt2, 2),
                  "undefined": len(whole.undefined), "residue": residue,
                  "runtime_stubs_needed": {"import_namespaces": stub_namespaces, "by_name": stub_names}},
    }
    link_json = out / "link.json"
    link_json.write_text(json.dumps(report, indent=1, ensure_ascii=False) + "\n", encoding="utf-8")
    print(f"json: {rel(link_json)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
