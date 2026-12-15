#!/usr/bin/env python3
# FROZEN (owner, 2026-12-15, friction audit B55): the Claude API batch tools do not run (owner, 2026-12-04), so no
# hardening, screen spellings, reviews or refactors until API runs resume. Keep it importable; do not extend it.
"""Ask the Claude Message Batches API for candidate rewrites of functions, and keep only what a local compile proves.

Model output is only ever a candidate. Each request asks for K different full replacement texts of one function;
`harvest` splices each into a scratch copy of the function's file, compiles it with the project compiler and
keeps a candidate only when the function's bytes and relocation targets are the original's, every other function
of the file compiles to the code it had, and the text gained no steering form. Two pools:

  clean  functions that already match (O) whose text has a steering form tools/fakematch.py reports (an offset
         cast, `volatile`, an empty block, an empty asm barrier). A candidate is kept when the function still
         matches and fakematch reports no such form in it any more.
  near   drafts of drafts/INDEX.csv that differ from the original in registers or instruction order only (or,
         with --min-similarity, any draft at least that close). A candidate is kept on a byte match; `apply`
         writes it over the draft, and tools/drafts.py promote moves it to src/.

  first-draft  functions nobody has attempted (status U, no row in drafts/INDEX.csv), smallest first: written
         from nothing. A match goes into src/<the unit's folder>/ (at the end of the file tools/tu_map.py names
         for the unit when it exists, else in a file of that name, or fn_<address>.cpp beside it), a compiling
         non-match into drafts/ through tools/drafts.py add (the best of the function's candidates), and a
         function none of whose candidates built is only counted.

A request carries the project's own C++ (the function's file whole, the headers it includes trimmed to the
declarations the file uses), the rules for readable source, and for the function the differing instructions
(near) or the original's listing and what each barrier prevents (clean): short excerpts of one function, which
stay in build/ and in the request, never in a tracked file. A first-draft request carries, for the functions of
one unit together, the headers that declare their callees and globals and define their classes (include/,
include/reflected/ for a method's class layout), the unit's file when it exists and up to three of the unit's
matched functions; and for each function its callees, its globals, a matched same-slot sibling
(build/vtables/<version>/slots.csv) and the original's listing, from a listing source (BinaryListing in
tools/dread/first_draft.py: the dump through tools/asmdiff.py, the lean kit's listing and tools/ref_check.py).
It also carries the declarations the tree already has of the function itself (a header's, its callers'), which
fix its parameter and return types, and the forms of the sources shown that a new text may not copy. A
first-draft match must also name what the tree names: a reference to a name tools/check.py cannot resolve (a
vtable by class name, a constructor) that points elsewhere than the tree's matching functions' references to
that name is graded "wrong reference" (tools/name_check.py's test, on the objects tools/check.py built;
tools/ref_check.py's applies to functions that do not match, so not here).

Caching: requests are ordered so those that share a prefix are adjacent (the rules, then a file or a unit's
block), with a breakpoint after each shared part; `build` prints the share a cache could serve and `fetch` and
`cost` the share it did. The output cap grows with the function (thinking counts toward it); `fetch` counts the
requests the cap cut off and the dollars lost to them. `build --whole-units` cuts a first-draft batch on unit
boundaries, the units with the most functions first, so a unit's requests share its block inside one batch.
Stop rule: `build --band LOW-HIGH` records a size band; `harvest` prints matches per
dollar for it; `submit` refuses another batch of a band whose last harvest matched under --min-band-rate of its
functions (default 3%) unless --force-band.

A first-draft batch's cache entries take the 1-hour lifetime (--ttl; its requests start minutes apart, and a
1-hour write is priced at 2x input, which the estimate and the ledger's dollars use).

State lives in build/name_batch/<run>/ beside tools/name_batch.py's runs (run names start with `match-`, or
`fd-` for a first-draft run):
requests.jsonl, meta.json, batch.json, results.jsonl, harvest.csv (one row per candidate: kept or not, why) and
kept/<custom_id>.cpp (first-draft: first_draft.csv, one row per function, and harvest.json). The ledger, the
submit lock and the budget check are name_batch's own (build/name_batch/ledger.csv, kinds `match-clean`,
`match-near` and `match-first`); `submit` also refuses when the runs of the run's own pool together would
pass that pool's cap (--cap; clean 80, near 80, first-draft 150; name_batch.KIND_CAPS, checked under the lock
whichever tool submits). The key comes only from DREAD_NAMES_API_KEY (tools/name_batch.py, make_client).
`build` leaves out what earlier runs of the pool asked, but for a request that got no answer (errored, expired,
cancelled, or cut off at max_tokens): that one is asked again. Every compile has a time limit past which its
process tree is killed and the text does not build (tools/dread/limited.py): --model-compile-timeout (default 10 s)
for a text made with a model's answer, which nobody has read yet (compile_text(model=True)), --compile-timeout
(default 30 s) for the tree's own files; and a memory limit (--compile-memory) past which it does not build either,
each recorded as its own reason. A
second harvest of a first-draft run files nothing twice: every write of a match or a draft is recorded in the
run's written.jsonl (a line before it and one after), a function the ledger says was written and whose file still
defines it is reported from the ledger and not judged again, a definition in src/ no ledger line explains is
counted when it is one of the run's candidates where a harvest writes one (a harvest before the ledger; it gets a
ledger line) and stops that function otherwise, and one harvest of a run runs at a time (harvest.lock,
tools/dread/runlock.py). A torn last line of written.jsonl is ignored and reported, the unit's file is hashed again
just before it is replaced (and read again when it changed), and a temporary file a stopped write left is removed.

Usage:
  python tools/match_batch.py --version 2.1.0 build --run match-c1 --pool clean [--limit 30] [--spread] [--k 4] [--dry-run]
  python tools/match_batch.py --version 2.1.0 build --run match-n1 --pool near [--limit 30] [--min-similarity 95] [--dry-run]
  python tools/match_batch.py --version 2.1.0 build --run match-fd1 --pool first-draft --band 256-511 [--ready]
         [--no-local-static] [--subsystem S] [--unit U] [--per-unit 3 | --whole-units] [--limit 30]
         [--max-tokens N] [--ttl 1h] [--dry-run]
  python tools/match_batch.py submit --run R [--budget 180] [--cap N] [--min-band-rate 0.03] [--force-band]
  python tools/match_batch.py status --run R
  python tools/match_batch.py fetch --run R                              # results.jsonl and a ledger row
  python tools/match_batch.py --version 2.1.0 [--compile-timeout 60] harvest --run R [--jobs 8] [--dry-run]
                                                                         # compile every candidate
  python tools/match_batch.py --version 2.1.0 apply --run R [--only ID,...]   # write the kept texts (re-checked first)
  python tools/match_batch.py cost                                       # the match runs in the ledger, and the total
Needs the dump for build, harvest and apply; the official anthropic SDK for the commands that call the API.
"""

from __future__ import annotations

import argparse
import csv
import functools
import hashlib
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import name_batch as nb  # noqa: E402
from dread import first_draft as fd  # noqa: E402
from dread import forms  # noqa: E402
from dread import limited  # noqa: E402
from dread.paths import ROOT  # noqa: E402

# Measured 2026-12-02 on the same 12 clean-pool functions, K=4, cap 32,000, medium effort, identical requests
# but for the model: claude-opus-5-5 kept 3 for $0.29 (~$0.10 per kept rewrite), claude-sonnet-5-5 1 for $0.09
# (~$0.09), claude-fable-5-2 3 for $0.81 (~$0.27; 2026-12-01). None hit max_tokens. Opus keeps as many as Fable
# at about a third of the cost. Sonnet's lead per dollar rests on one function of 12 and it keeps a third of what
# Opus does per batch; the pool is finite, so what a model leaves has to be asked again, and Sonnet then Opus on
# the rest would cost more than Opus alone on these figures. --model takes any id tools/name_batch.py has prices
# for. The request is valid on all three: adaptive thinking (none of them takes `disabled` or budget_tokens),
# the effort sent explicitly (the defaults differ by model), no forced tool_choice. A batch request cannot set
# refusal fallbacks, so a refused request comes back with no candidates.
MODEL = "claude-opus-5-5"
# Measured 2026-12-01 on 12 clean-pool functions at K=4: low kept 2 for $0.54, medium 3 for ~$0.81, high 1 for
# ~$6.12 (7 of its 12 requests hit max_tokens, $4.55 of it); xhigh was not run (it would not fit the cap).
EFFORT = "medium"
# The share of its output cap (max_tokens) a request used, by effort, over the match runs fetched by 2026-12-02
# (claude-fable-5-2, clean, near and first-draft): low 0.05 (12 requests, none at the cap), medium 0.16 to 0.24
# (380, none at the cap), high 0.52 to 0.66 (468, a third at the cap). The `likely` estimate uses it; an effort
# not measured (xhigh, max) counts its whole cap there. The worst case stays the whole cap at every effort: effort
# does not bound the output, max_tokens does, and high effort reaches it. At medium on 2026-12-02 the cheaper
# models used less (claude-opus-5-5, the default, 0.06; claude-sonnet-5-5 0.03; 12 requests each): too few to
# make the share depend on the model, so the `likely` figure overstates them for now.
OUTPUT_SHARE = {"low": 0.05, "medium": 0.25, "high": 0.65}
K = 4
KIND = {"clean": "match-clean", "near": "match-near", "first-draft": "match-first"}
# dollars for the runs of one pool together, inside the shared ledger's budget (checked by name_batch's submit)
POOL_CAP = {pool: nb.KIND_CAPS[kind] for pool, kind in KIND.items()}
PREFIX = {"clean": "cl", "near": "nm", "first-draft": "fd"}

FILE_MAX = 40_000            # a longer source file is not asked about (the request would be mostly other code)
HEADER_WHOLE = 5_000         # a shorter header goes in whole
HEADERS_MAX = 36_000         # characters of headers per request
LISTING_MAX = 220            # instructions of the original shown for a clean-pool function
DIFF_MAX = 160               # rows of a diff excerpt
FIRST_LISTING_MAX = 640      # instructions of the original a first-draft request shows (2,560 bytes of code)
SIBLINGS = 3                 # matched functions of the unit a first-draft request shows as examples
SIBLING_WHOLE = 3_500        # a shorter file of a matched function is shown whole
SIBLING_MAX = 7_000          # a matched function with the parts of its file it uses, at most (else alone)
FIRST_TTL = "1h"             # the cache lifetime of a first-draft batch's shared prefixes
INVOKER_HEADER = "base/reflection/UnkReflValue.h"
INVOKER_EXAMPLE = "src/game/CCharClassDamageTriggerComponent/fn_7100a4b41c.cpp"
STEERING = ("offset-cast", "volatile", "empty-block", "barrier")
REGISTERS = "registers or order"

RULES = """\
You rewrite one C++ function of a decompilation project. The project reconstructs a game's source so that each
function compiles to exactly the original machine code and reads as source a game programmer would have written.
Everything you return is only a candidate: each is compiled with the project compiler and compared with the
original byte for byte, and only a candidate that passes is kept. You cannot compile, so return several
genuinely different attempts (different hypotheses about the original source), not variations of spacing.
Deliberate only as far as it takes to form the hypotheses: an answer cut off by the output limit is lost whole,
so write the candidates once you have them instead of simulating the compiler at length.

The compiler is upstream Clang 9.0.1 for AArch64: --target=aarch64-none-elf -mcpu=cortex-a57 -O3 -fPIC
-fno-strict-aliasing -std=c++1z -fno-rtti -fno-exceptions. Code generation follows the source closely in ways you
can use: the type and signedness of a local or a member (a u64 loop index against a u32 one, int against u32, a
bool against a u8), a parameter by value or by reference, the order of declarations and of statements, whether a
value is read once into a local or read again, a comparison written the other way round, an early return against
a nested if, a switch against an if chain, a helper the original inlined (written once, called here), a loop
written with a pointer or with an index.

Names in the sources: fn_<address> is a function nobody has named, g_unk_<address> a global, Unk... a type,
field_0x18 or pad_0x.. a member, vf_0x<offset> a virtual function at that vtable offset. Keep the names that are
there and never rename what exists. Never write an fn_ or g_unk_ name that the file or the headers do not declare.
A type or member you have to add (a view of the part of an object the function reads) is named the same honest
way, because nobody knows its real name: the type Unk<What>_<the suffix the file's own types carry, or the
function's address>, unlike any type in the file or the headers; a member field_0x<offset> with its real type
and an `// 0x<offset>` comment; the bytes before it `u8 pad_0x<offset>[...]`. A descriptive name for a new member
or type (speed, launch_value, TunablesView) is a guess and is not accepted; use a real name only where the file
or the headers show it (an existing type that already has the member is better than a new view). A view is for
reading or writing a member of a real type: do not give a member a made-up size (`u8 field_0x98[8]`) only to
take its address, and do not add a second view of an object whose struct the file already defines, with other
member types. When the real fix is a member's type in a struct outside the function, which you cannot change,
say so in `change` (the struct, the member, the type) so a person can make it.

Readable source (the project's rules):
- Code no developer would write is an optimization not undone yet: look for the inlined helper (written once
  for every caller), the switch turned into a table or chain, the unrolled loop, the duplicated tail.
- A barrier (asm("" : "+r"(x)), asm volatile("" ::: "memory")), an offset cast (*(u32*)((char*)p + 0x10)),
  `volatile`, an empty `if (...) {}`, an inlining attribute, a union around a member or a goto usually stands
  for a missing helper, a wrong member or local type, or two variables merged into one. Never add one of these.
- No inline asm, no __attribute__, no #pragma, no new goto, no memcpy or memset standing in for a member store,
  no `__atomic_*` builtin or `__builtin_assume` standing in for a barrier.
- Never define a union, named or anonymous, whatever it would hold (two views of a member, a variant's
  storage). A union type that a header shown defines may be used, by its name.
- A local never set is never read, passed or returned.
- Behaviour comes first: a candidate must do exactly what the function does now. Never change what is called,
  what is stored or the order of side effects to make the text prettier.

What you return, as JSON: `candidates`, a list of objects with
- `code`: the full replacement text of the function's definition, from its return type to its closing brace,
  with the same name and the same parameter types (a parameter's name may change; where the body needs another
  type for a parameter, convert inside the body: a text that changes a parameter's type is refused). It replaces the
  definition in the file shown; nothing else in the file and no header can change. Helper functions or small
  types the rewrite needs go in the same text directly before the definition (a `static inline` helper named for
  what it does, a struct with real member names where you know them). Use only declarations visible in the file
  and headers shown. Keep or update comments that describe the code; drop a comment about a form you removed.
- `change`: one line saying what you changed and the hypothesis behind it.

The kinds of task:
- CLEAN: the function already matches, and its text has the steering form(s) the request lists. Rewrite it
  without them so that it still compiles to the same code, by undoing the optimization properly: the helper the
  original inlined, the right member type in a local view struct, two variables instead of one, a switch. For
  an offset cast, the usual fix is a typed access (a member of the struct the pointer really points at, declared
  in the text if no header has it, or indexing a typed pointer). For a barrier, the request shows what the
  compiler does without it: find the source shape that gives the original order naturally. Removing the form
  and leaving code that no longer matches is worthless; so is replacing it with another steering form.
- NEAR: the function is a draft that compiles to almost the original code. The request shows the rows where the
  two differ (original on the left, the draft's code on the right, `!!` marks a differing instruction; operands
  of address-forming instructions on the right are not yet relocated and differ only where marked). Find the
  source difference behind it: a swapped register pair is often the order two values are first computed or
  declared in, a value kept against reloaded is a local against a member read, an extra move is a parameter
  copied to a local, a differing compare is signedness or the operand order.
- FIRST: nobody has written the function yet. The request shows the original's code for it (its instructions,
  with the callees and globals named), the project's declarations of what it uses, the class layout when it is
  a method, and functions of the same unit (or the same virtual slot) that already match, as examples of how
  this compiler's output was written as source. Write the function from nothing: `code` is its definition, by
  the name the request gives (keep an fn_<address> placeholder: a name is never guessed), and before it any
  declaration it needs that the headers lack: an `extern` declaration of a callee or global by the name the
  request gives it, a view struct named as above. The text goes where the request says (the end of the unit's
  file, or a new file that holds the include lines shown and your text) and cannot add includes. When you are
  sure what the function or a class is, say so in `change`, not in a name. One attribute is allowed: a global
  no header declares that the listing reaches directly (adrp and add, no GOT slot) is declared
  `extern T g_unk_<address> __attribute__((visibility("hidden")));`.
"""

# Said in every first-draft request, beside the function (the sources shown are older than these rules, and a
# second run's candidates copied their forms: 35% were refused for it).
NO_COPY = """\
Do not copy these forms from the sources shown. Older files of the project have them; a text that has one is \
refused unread, however well it compiles:
- a virtual call through a pointer table indexed by the slot (`vtable[0xa0 / 8]`, `(*(Fn**)obj)[2](obj)`): \
declare the function `virtual` in your type (vf_0x<offset>, the slots before it declared too) and call it;
- a union you define, an inlining or any other attribute, `volatile`, an asm barrier, an empty block, a goto;
- an offset cast, a byte pointer plus a constant, a byte-array member that is not padding, memcpy or memset \
for a member store: give the object a struct with typed members;
- a callee called through a cast of its address to another signature: call it as it is declared;
- a second struct for an object a header shown already describes, or a copy of such a struct under a new name: \
also through a cast of a member, a call's result or a global, or a struct derived from it that pads past it;
- a void* or padding member declared only to take its address; `__atomic_*` or `__builtin_assume` in place of \
a barrier."""

DECLARED = """\
The function is declared already, as below. Its return type and its parameter types are fixed by that: write \
the definition with exactly these types (the callers compile against them), and where the body needs another \
type for a parameter, convert inside the body (a static_cast or a typed local), not in the signature. A \
declaration from a caller's file comes with the types of that file it names; those are local to that file: \
forward-declare such a type before your function (`struct X;`, never a second definition of it) when the \
declaration passes it by pointer or reference, and only when it passes or returns it by value define a type \
of your own with the same members under a name of its own (Unk<What>_<this function's address>, never the \
caller's name for it, which the tree has already), and say so in `change`."""

DECLARED_APART = """\
The declarations do not agree with each other (all are shown). Take the header's when a header has one, else \
the one most files use, and name the other in `change` so a person can reconcile it."""

SCHEMA = {
    "type": "object",
    "properties": {
        "candidates": {
            "type": "array",
            "items": {
                "type": "object",
                "properties": {"change": {"type": "string"}, "code": {"type": "string"}},
                "required": ["change", "code"],
                "additionalProperties": False,
            },
        },
    },
    "required": ["candidates"],
    "additionalProperties": False,
}

HARVEST_COLUMNS = ["custom_id", "pool", "address", "function", "path", "candidate", "kept", "why", "change"]
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.M)
SPECIFIC = re.compile(r"\b(?:fn_\w+|g_\w+|[A-Za-z_]\w*[A-Z]\w*|[A-Z]\w{2,})\b")
# Names a candidate may not bring in: a function or global nothing shown declares.
PLACEHOLDER = re.compile(r"\b(?:fn_[0-9a-f]{6,}|g_unk_\w+)\b")
# A member that is an array of bytes and not padding: an address taken through a made-up size, an offset cast in
# another form.
BYTE_MEMBER = re.compile(r"^[ \t]+(?:u8|s8|char|unsigned char)[ \t]+((?!pad_|unk_)\w+)[ \t]*\[[^\]]*\][ \t]*;", re.M)
NEW_TYPE = re.compile(r"\b(?:struct|class|union|enum(?:\s+class)?)\s+([A-Za-z_]\w*)\s*(?::[^;{()]*)?\{")
# Forms a candidate may not have more of than the text it replaces (fakematch's kinds are counted apart).
# Each keyword in every spelling Clang takes (tools/dread/forms.py, "spellings", shared with tools/fakematch.py).
FORBIDDEN = {
    "goto": re.compile(r"\bgoto\b"),
    "inline asm": re.compile(forms.ASM),
    "an attribute": re.compile(forms.ATTRIBUTE + r"|\bnoinline\b|\balways_inline\b"),
    "a union": re.compile(r"\bunion\b"),
    "volatile": re.compile(forms.VOLATILE),
    "a pragma": re.compile(forms.PRAGMA),
    # a #define, #if, #line or any directive but a project include, in any spelling of `#`
    "a preprocessor directive": re.compile(forms.DIRECTIVE, re.M),
    "a digraph or trigraph": re.compile(forms.DIGRAPH),
    # what the masking misreads, hiding the rest of its line from every pattern here
    "a raw string literal": re.compile(forms.RAW_STRING),
    "a digit separator": re.compile(forms.DIGIT_SEPARATOR),
    # any mention, a call or not (`auto f = &memcpy;`), and the BSD names
    "an untyped store": re.compile(r"\b(?:__builtin_)?(?:mem(?:cpy|set|move)|bcopy|bzero)\b"),
    # what round-4 candidates put in place of a barrier or `volatile`: the same steering under another name (the
    # acquire load of a static local's guard byte is how the tree spells that guard, and stays allowed)
    "an atomic builtin": re.compile(r"\b__(?:atomic|sync)_\w+\s*\((?![^;]*__ATOMIC_ACQUIRE)|\bstd::atomic\b"),
    "an assumption": re.compile(r"\b__builtin_assume(?:_aligned)?\s*\("),
}
_state: dict = {}


# ---------------------------------------------------------------------------------------------------- text


def sha(text: str) -> str:
    return hashlib.sha256(text.encode("utf-8")).hexdigest()[:16]


def read(path: str) -> str:
    return (ROOT / path).read_text(encoding="utf-8").replace("\r\n", "\n")


def definition_span(text: str, name: str) -> tuple[int, int] | None:
    """(start, end) of the definition of `name` in a file: from its first code token (comments above it stay
    out) to its closing brace. `name` may be qualified; its last component is tried too."""
    for cand in dict.fromkeys((name, name.split("::")[-1])):
        span = nb.find_definition(text, cand)
        if span is None:
            continue
        masked = nb.mask(text)
        s, e = span
        while s < e and masked[s].isspace():
            s += 1
        if s < e and masked[e - 1] == "}":
            return s, e
    return None


def comment_start(text: str, pos: int) -> int:
    """Where the block of `//` lines directly above the line of `pos` starts; `pos` when there is none."""
    line = text.rfind("\n", 0, pos) + 1
    if text[line:pos].strip():
        return pos
    s = line
    while s > 0:
        prev = text.rfind("\n", 0, s - 1) + 1
        if not text[prev:s].lstrip().startswith("//"):
            break
        s = prev
    return s if s != line else pos


def splice_span(text: str, name: str, replacement: str) -> tuple[str, int, int] | None:
    """(the file's text with the definition of `name` replaced, where the new text starts, where it ends), or
    None when the file does not define it. Helpers and types a replacement brings before the definition go
    above the comment the file has over the function, which stays (the replacement's own is used when the file
    has none)."""
    span = definition_span(text, name)
    if span is None:
        return None
    code = replacement.strip()
    inner = definition_span(code, name)
    cs = comment_start(text, span[0])
    if inner is None or inner[0] == 0:
        new = code
        cs = span[0]
    else:
        fs = comment_start(code, inner[0])
        prefix = code[:fs].rstrip()
        comment = text[cs:span[0]] or code[fs:inner[0]]
        new = (prefix + "\n\n" if prefix else "") + comment + code[inner[0]:]
    return text[:cs] + new + text[span[1]:], cs, cs + len(new)


def splice(text: str, name: str, replacement: str) -> str | None:
    """The file's text with the definition of `name` replaced, or None when the file does not define it."""
    got = splice_span(text, name, replacement)
    return got[0] if got else None


def line_of(text: str, pos: int) -> int:
    return text.count("\n", 0, pos) + 1


def steering_in(path: str, text: str, lo: int, hi: int) -> list[tuple[int, str]]:
    """(line, kind) of each steering form fakematch reports on lines lo..hi of a file's text."""
    import fakematch
    return sorted({(h.line, h.kind) for h in fakematch.scan_text(path, text)
                   if h.kind in STEERING and lo <= h.line <= hi})


# `extern T g_unk_x __attribute__((visibility("hidden")));`: how the tree's own headers declare a global the
# original addresses directly instead of through the GOT. A declaration, not a steering form.
HIDDEN_EXTERN = re.compile(r"\bextern\b[^;{}()]*__attribute__\s*\(\(\s*visibility\s*\([^()]*\)\s*\)\)\s*;")


def counts(text: str, macros: dict[str, str] | None = None,
           helpers: frozenset[str] | set[str] = frozenset(), handed: frozenset[str] | set[str] = frozenset()) \
        -> dict[str, int]:
    """How many of each FORBIDDEN form, and of each token form (tools/dread/forms.py token_forms), a text has.
    Each keyword is counted on the text as written and as the compiler's first phases leave it (trigraphs,
    continuations, digraphs; forms.preprocessed), and the larger count is kept: `vola\\<newline>tile` and
    `<:<:noinline:>:>` count. `macros` and `helpers` are the project's steering macros and the offset helpers
    the file and headers define (review finding R2-9); `handed` the `void*` parameters that hold handed memory
    (handed_parameters)."""
    import fakematch
    code = HIDDEN_EXTERN.sub(";", forms.joined(fakematch.strip_comments(text)))
    pre = HIDDEN_EXTERN.sub(";", forms.preprocessed(text, fakematch.strip_comments))
    out = {what: max(len(rx.findall(code)), len(rx.findall(pre))) for what, rx in FORBIDDEN.items()}
    # a comment the build reads: tools/buildcfg.py takes compiler flags from a `// build-flags:` line
    out["a build-flags line"] = len(BUILD_FLAGS.findall(text))
    out.update(forms.token_forms(pre, macros, helpers, handed))
    return out


# The steering keywords of FORBIDDEN, for finding the macros whose expansion has one.
STEERING_WORDS = re.compile("|".join(f"(?:{FORBIDDEN[k].pattern})" for k in (
    "goto", "inline asm", "an attribute", "volatile", "a pragma", "an untyped store", "an atomic builtin",
    "an assumption")))
MACRO_DIRS = ("include", "lib/nnsdk/include", "lib/musl/include")


def project_macros() -> dict[str, str]:
    """The macros the project's headers define whose expansion has a steering form (forms.steering_macros)."""
    return _project_macros(str(ROOT))


@functools.lru_cache(maxsize=4)
def _project_macros(root: str) -> dict[str, str]:
    import fakematch
    texts = []
    for d in MACRO_DIRS:
        for p in sorted((Path(root) / d).rglob("*")):
            if p.suffix in (".h", ".hpp", ".inc") and p.is_file():
                texts.append(p.read_text(encoding="utf-8", errors="replace"))
    return forms.steering_macros(texts, fakematch.strip_comments, STEERING_WORDS)


def steering_context(known: str) -> tuple[dict[str, str], frozenset[str]]:
    """The macros (the project's and those `known` defines) and the offset helpers `known` defines that a
    candidate's text is counted against."""
    return _steering_context(str(ROOT), known)


@functools.lru_cache(maxsize=64)
def _steering_context(root: str, known: str) -> tuple[dict[str, str], frozenset[str]]:
    import fakematch
    macros = dict(_project_macros(root))
    macros.update(forms.steering_macros([known], fakematch.strip_comments, STEERING_WORDS))
    helpers = frozenset(forms.offset_helpers(forms.preprocessed(known, fakematch.strip_comments)))
    return macros, helpers


INCLUDE_ANY = re.compile(r'^[ \t]*(?:#|%:|\?\?=)[ \t]*include[ \t]*"([^"\n]*)"', re.M)


def include_problem(path: str, old_text: str, code: str) -> str:
    """Why a candidate's `#include "..."` may not stand, or '': each one the replaced text does not have must be a
    relative path that names a file inside the project, found as the compiler finds it (the including file's
    folder, then include/, lib/nnsdk/include and lib/musl/include). An absolute path, a path that leaves the
    project, or a header found only in the toolchain (`"atomic"`) is refused (review finding R2-9, step 3)."""
    had = set(INCLUDE_ANY.findall(old_text))
    root = ROOT.resolve()
    for name in INCLUDE_ANY.findall(forms.joined(code)):
        if name in had:
            continue
        if not name or "\\" in name or name.startswith("/") or re.match(r"[A-Za-z]:", name):
            return f"an include that is not a relative path: {name}"
        bases = [(ROOT / path).parent, ROOT / "include", ROOT / "lib" / "nnsdk" / "include",
                 ROOT / "lib" / "musl" / "include"]
        found = next((b / name for b in bases if (b / name).is_file()), None)
        if found is None:
            return f"an include of a file the project does not have: {name}"
        try:
            found.resolve().relative_to(root)
        except ValueError:
            return f"an include outside the project: {name}"
    return ""


def _function_head(text: str, name: str) -> str | None:
    """The head (return type to closing parenthesis) of the first declaration or definition of `name` in a
    masked text, or None: a call is not one."""
    short = name.split("::")[-1]
    for m in re.finditer(rf"(?<![\w.>])(?:[A-Za-z_]\w*::)*{re.escape(short)}\s*\(", text):
        depth, close = 1, m.end()
        while close < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[close], 0)
            close += 1
        start = max(text.rfind(c, 0, m.start()) for c in "\n;{}:") + 1
        while text[start - 2:start] == "::":                 # a qualified name's `::` is not a boundary
            start = max(text.rfind(c, 0, start - 2) for c in "\n;{}") + 1
        head = re.sub(r"^\s*(?:public|protected|private)\s*:", "", text[start:close]).strip()
        after = re.sub(r"^(?:\s*\b(?:const|noexcept|override|final)\b)*\s*", "", text[close:close + 60])
        if not re.match(r"^[\w:<>,*&\s]+\b(?:[A-Za-z_]\w*::)*" + re.escape(short) + r"\s*\(", head) \
                or head.startswith(("return", short)) or after[:1] not in ("{", ";"):
            continue                                       # a call, not a declaration or a definition
        return head
    return None


def parameter_types(text: str, name: str) -> str | None:
    """The parameter types of the first declaration or definition of `name` in `text` (names, storage words and
    spacing aside: signature_key), or None when the text has none."""
    head = _function_head(nb.mask(text), name)
    if head is None:
        return None
    key = fd.signature_key(head, name.split("::")[-1])
    return key[key.find("("):] if "(" in key else None


def _split_parameters(types: str) -> list[str]:
    """`(a,b<c,d>,e)` -> ['a', 'b<c,d>', 'e']: a parameter list split at its top-level commas."""
    inner, out, depth, cur = types[1:-1], [], 0, ""
    for c in inner:
        depth += {"(": 1, "<": 1, ")": -1, ">": -1}.get(c, 0)
        if c == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
    return out + [cur] if inner.strip() else out


def declared_parameter_types(known: str, name: str) -> list[str]:
    """The parameter types of each declaration of the function that `known` shows (`;` after the parameter
    list)."""
    short = name.split("::")[-1]
    found = []
    for line in re.findall(rf"^[^\n;{{}}]*\b{re.escape(short)}\s*\([^;{{}}]*\)[^;{{}}()]*;", nb.mask(known), re.M):
        types = parameter_types(line, name)
        if types is not None:
            found.append(types)
    return found


def handed_parameters(name: str, code: str, original: list[str]) -> frozenset[str]:
    """The `void*` parameters of the candidate's definition of `name` that hold memory the function was handed:
    those every original (`original`: the parameter types of the text it replaces, or of the declarations shown)
    types `void*` too, at the same place. Empty when nothing original is shown (a first draft with no
    declaration), and never a parameter of a helper or a lambda the candidate defines (fourth review of #1177)."""
    head = _function_head(nb.mask(code), name)
    original = [o for o in original if o]
    if head is None or not original:
        return frozenset()
    mine = _split_parameters(parameter_types(head + ";", name) or "()")
    texts = _split_parameters("(" + head[head.find("(") + 1:-1] + ")")
    out = set()
    for k, (typ, text) in enumerate(zip(mine, texts)):
        if typ.replace("const", "") != "void*":
            continue
        if not all(k < len(_split_parameters(o)) and _split_parameters(o)[k] == typ for o in original):
            continue
        m = re.search(r"([A-Za-z_]\w*)\s*$", text.split("=")[0])
        if m:
            out.add(m.group(1))
    # a parameter whose address is taken or that is assigned anywhere in the text may come to hold the object, so
    # it is no longer handed (fifth check of #1177, item 3)
    body = nb.mask(code)
    body = body[body.find(head) + len(head):] if head in body else body
    return frozenset(name for name in out if not re.search(
        rf"(?<![&\w])&\s*{name}\b|\b{name}\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)|(?:\+\+|--)\s*{name}\b|\b{name}\s*(?:\+\+|--)",
        body))


SIGNATURE_ADVICE = "keep the declared parameters; convert inside the body, or report the declaration as wrong"


def signature_changed(before: str, code: str, name: str) -> str:
    """Why a candidate may not stand, or '': its definition's parameter types must be those of `before` (the text
    it replaces, or a declaration shown) when that has the function (third review of #1177, S2). A parameter's
    type is the function's interface, which the callers compile against; a candidate converts inside the body."""
    was, now = parameter_types(before, name), parameter_types(code, name)
    if was is None or now is None or was == now:
        return ""
    return f"the signature changed: parameters {was} became {now} ({SIGNATURE_ADVICE})"


def declared_signature_changed(known: str, code: str, name: str) -> str:
    """signature_changed for a first draft: against the declarations of the function the request showed (`;`
    after the parameter list), any of them when they disagree (DECLARED_APART); '' when none is shown."""
    found = declared_parameter_types(known, name)
    now = parameter_types(code, name)
    if not found or now is None or now in found:
        return ""
    return f"the signature changed: parameters {found[0]} became {now} ({SIGNATURE_ADVICE})"


BUILD_FLAGS = re.compile(r"//[ \t]*build-flags:")


def screen(path: str, old_text: str, name: str, code: str, pool: str, known: str,
           taken: frozenset[str] | set[str] = frozenset()) -> tuple[str | None, str]:
    """(the file's new text, "") when a candidate may be compiled, or (None, why not): it must define the
    function, pass form_checks against the text it replaces (`known` is the file and the headers sent), and
    leave fakematch nothing to report in it (clean) or nothing new (near)."""
    span = definition_span(old_text, name)
    if span is None:
        return None, "the file no longer defines the function"
    old_fn = old_text[span[0]:span[1]]
    new_text, new_lo, new_hi = splice_span(old_text, name, code)
    if definition_span(new_text, name) is None:
        return None, "the candidate does not define the function"
    why = form_checks(old_fn, code, known, taken, name, [parameter_types(old_fn, name)]) \
        or signature_changed(old_fn, code, name) or include_problem(path, old_text, code)
    if why:
        return None, why
    now = steering_in(path, new_text, line_of(new_text, new_lo), line_of(new_text, new_hi))
    was = steering_in(path, old_text, line_of(old_text, span[0]), line_of(old_text, span[1]))
    if pool == "clean" and now:
        return None, f"still has a steering form: {now[0][1]}"
    if pool == "near" and len(now) > len(was):
        return None, f"adds a steering form: {now[-1][1]}"
    return new_text, ""


HEADER_FENCE = re.compile(r"^--- include/[^\n]* ---\n```cpp\n(.*?)\n```$", re.M | re.S)


def shown_headers(known: str) -> str:
    """The headers a request's shared block shows (its `--- include/... ---` fences): the types a candidate can
    use, as against the ones it only sees in a matched function's own file."""
    return "\n".join(HEADER_FENCE.findall(known))


def form_checks(old_fn: str, code: str, known: str, taken: frozenset[str] | set[str] = frozenset(),
                name: str | None = None, original: list[str | None] | None = None) -> str:
    """Why a candidate may not be compiled, or '': it may add none of the FORBIDDEN forms and none of the hidden
    offset forms (tools/dread/first_draft.py: through a byte array, pointer arithmetic on a cast, a byte-pointer
    local), no fn_ or g_unk_ name that `known` (what the request showed) does not have, no type whose name the
    tree already has (`taken`), no byte-array member that is not padding, no second view of a struct `known`
    defines, no empty struct as a member type, and no type or member name that is neither a placeholder nor one
    the project already uses. Each is counted against `old_fn`, the text the candidate replaces ('' for a new
    function). A `void*` parameter of `name` holds handed memory only where `original` (the parameter types of
    the replaced text or of the declarations shown) types it so too; any other `void*` parameter is counted as
    the object (handed_parameters; fourth review of #1177)."""
    macros, helpers = steering_context(known)
    original = [o for o in (original or []) if o]
    handed = handed_parameters(name, code, original) if name else frozenset()
    handed_before = handed_parameters(name, old_fn, original) if name else frozenset()
    before, after = counts(old_fn, macros, helpers, handed_before), counts(code, macros, helpers, handed)
    old_m, new_m, known_m = nb.mask(old_fn), nb.mask(code), nb.mask(known)
    # a union is refused when the candidate invents it, not when it names one a header shown defines
    usable = nb.mask(shown_headers(known))
    before["a union"], after["a union"] = fd.invented_unions(old_m, usable), fd.invented_unions(new_m, usable)
    for what in after:
        if what not in forms.TOKEN_KINDS and after[what] > before[what]:
            return f"adds {what}"
    was, now = fd.offset_forms(old_m, handed_before), fd.offset_forms(new_m, handed)
    for what in now:
        if now[what] > was[what]:
            return f"adds {what}"
    # the token forms (review finding R2-9) last, so that a form the older patterns name is reported by its name
    for what in forms.TOKEN_KINDS:
        if after[what] > before[what]:
            return f"adds {what}"
    new_names = sorted(set(PLACEHOLDER.findall(new_m)) - set(PLACEHOLDER.findall(known)))
    if new_names:
        return f"a name nothing shown declares: {new_names[0]}"
    old_types = set(NEW_TYPE.findall(old_m))   # a type the replaced text itself defined may stay
    for t in NEW_TYPE.findall(new_m):
        if t not in old_types and (t in taken or re.search(rf"\b{re.escape(t)}\b", known_m)):
            return f"defines a type the tree already has: {t}"
    blob = BYTE_MEMBER.search(new_m)
    if blob and not BYTE_MEMBER.search(old_m):
        return f"a byte-array member that is not padding: {blob.group(1)}"
    views = sorted(set(fd.second_views(new_m, known_m)) - set(fd.second_views(old_m, known_m)))
    if views:
        return f"a second view of a struct the file or headers define: {views[0]}"
    views = sorted(set(fd.views_of_values(new_m, known_m)) - set(fd.views_of_values(old_m, known_m)))
    if views:
        return f"a second view of a struct the file or headers define: {views[0]}"
    copies = sorted(set(fd.duplicate_structs(new_m, usable)) - set(fd.duplicate_structs(old_m, usable)))
    if copies:
        return f"a struct that repeats one a header shown defines: {copies[0]}"
    empty = sorted(set(fd.empty_member_types(new_m)) - set(fd.empty_member_types(old_m)))
    if empty:
        return f"an empty struct as a member type: {empty[0]}"
    padded = sorted(set(fd.padded_derivations(new_m, known_m)) - set(fd.padded_derivations(old_m, known_m)))
    if padded:
        return f"a view that derives from a struct the file or headers define and pads past it: {padded[0]}"
    taken_only = sorted(set(fd.address_only_members(new_m)) - set(fd.address_only_members(old_m)))
    if taken_only:
        return f"a member made up only to take its address: {taken_only[0]}"
    invented = sorted(set(fd.invented_names(new_m, known_m + "\n" + old_m)))
    if invented:
        return f"an invented name in a new type (not Unk.../field_0x...): {invented[0]}"
    return ""


# ---------------------------------------------------------------------------------------------------- headers


def chunks(text: str) -> list[tuple[int, int, bool]]:
    """A header as (start, end, structural) pieces: each declaration at namespace scope is a piece; a namespace's
    opening line and closing brace are structural pieces, always kept."""
    m = nb.mask(text)
    sc = nb.Scopes(m)
    out, start, depth, i, n = [], 0, 0, 0, len(m)
    while i < n:
        c = m[i]
        if c == "{":
            if depth == 0 and sc.kind.get(i) == "ns":
                out.append((start, i + 1, True))
                start = i + 1
            else:
                depth += 1
        elif c == "}":
            if depth == 0:
                out.append((start, i + 1, True))
                start = i + 1
            else:
                depth -= 1
                if depth == 0 and not re.match(r"\s*[;\w*&,=\[]", m[i + 1:i + 40]):
                    out.append((start, i + 1, False))   # a function body: no `;` follows
                    start = i + 1
        elif c == ";" and depth == 0:
            out.append((start, i + 1, False))
            start = i + 1
        i += 1
    if text[start:].strip():
        out.append((start, n, True))
    return out


def trim_header(text: str, wanted: set[str]) -> tuple[str, bool]:
    """The header with only the declarations that use a wanted identifier (short headers stay whole), and
    whether anything was left out."""
    if len(text) <= HEADER_WHOLE:
        return text, False
    m = nb.mask(text)
    out, dropped, gap = [], False, False
    for s, e, structural in chunks(text):
        if structural or wanted & set(SPECIFIC.findall(m[s:e])):
            if gap:
                out.append("\n// ...")
                gap = False
            out.append(text[s:e])
        else:
            dropped = gap = True
    return "".join(out).strip() + "\n", dropped


def resolve_include(name: str, from_dir: Path, root: Path) -> Path | None:
    for base in (from_dir, root / "include"):
        p = base / name
        if p.is_file():
            return p
    return None   # a library or system header: not sent


def headers_for(path: str, text: str, root: Path = ROOT, budget: int = HEADERS_MAX) -> tuple[list[tuple[str, str]], list[str]]:
    """The project headers a source includes, directly and through them once more, each trimmed to what the
    source uses: ([(path, text)], notes on what was left out)."""
    wanted = set(SPECIFIC.findall(nb.mask(text)))
    out: list[tuple[str, str]] = []
    notes: list[str] = []
    seen: set[Path] = set()
    level = [(root / path).parent / "x", text]
    queue = [(n, (root / path).parent) for n in INCLUDE.findall(text)]
    del level
    used = 0
    for depth in (1, 2):
        nxt = []
        for name, from_dir in queue:
            p = resolve_include(name, from_dir, root)
            if p is None or p.resolve() in seen:
                continue
            seen.add(p.resolve())
            raw = p.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
            body, dropped = trim_header(raw, wanted)
            rel = p.resolve().relative_to(root.resolve()).as_posix() if p.resolve().is_relative_to(root.resolve()) \
                else name
            if used + len(body) > budget:
                notes.append(f"{rel} (no room)")
                continue
            if not SPECIFIC.findall(nb.mask(body)) and dropped:
                continue
            used += len(body)
            out.append((rel + (" (trimmed to what the file uses)" if dropped else ""), body))
            wanted |= set(SPECIFIC.findall(nb.mask(body))) if depth == 1 and dropped else set()
            nxt += [(n, p.parent) for n in INCLUDE.findall(raw)]
        queue = nxt
    return out, notes


# ---------------------------------------------------------------------------------------------------- compiling


def init(version: str) -> None:
    if "orig" in _state:
        return
    import asmdiff
    import buildcfg
    import check
    _state.update(asmdiff=asmdiff, buildcfg=buildcfg, check=check, orig=asmdiff.Original(version))
    rows, _ = check.load_csv()
    _state["by_name"] = check.csv_by_name(rows)
    _state["sizes"] = {int(r["address"], 16): int(r["size"]) for r in rows.values()}
    _state["status"] = {int(r["address"], 16): r["status"] for r in rows.values()}


def compile_source(src: Path, source: str, obj: Path, keep: bool = False, model: bool = False) -> list[dict] | str:
    """Every mapped function `src` defines, as it compiles now: [{address, name, difference, similarity,
    differing, digest}] (and with `keep` the diff result and code, for an excerpt); the first error line when it
    does not build. `source` is the repository path the text belongs to (a scratch copy keeps its file's). With
    `model` the text is made with a model's answer: the shorter time limit (limited.MODEL_COMPILE_TIMEOUT)."""
    import drafts
    asmdiff, check = _state["asmdiff"], _state["check"]
    obj.parent.mkdir(parents=True, exist_ok=True)
    timeout = (_state.get("model_compile_timeout", limited.MODEL_COMPILE_TIMEOUT) if model
               else _state.get("compile_timeout", limited.COMPILE_TIMEOUT))
    memory = _state.get("compile_memory", limited.COMPILE_MEMORY)
    try:
        r = limited.run(_state["buildcfg"].cxx_command(src, obj), timeout, memory, text=True)
    except subprocess.TimeoutExpired:   # a template or constexpr fan-out: the tree is killed, the text fails
        return limited.timed_out_text(timeout)
    except limited.MemoryLimitExceeded:  # the same, past the memory limit: the text fails
        return limited.memory_text(memory)
    except limited.LimitSetupFailed as e:  # the limit could not be set: the same, and the batch goes on
        return limited.setup_failed_text(e)
    except ValueError as e:             # a `// build-flags:` line naming no flag tools/buildcfg.py knows
        return drafts.short(str(e), 200)
    if r.returncode != 0:
        errors = [ln for ln in r.stderr.splitlines() if "error" in ln]
        return drafts.short((errors or r.stderr.splitlines() or ["no output"])[0], 200)
    funcs = asmdiff.read_object(obj)
    by_symbol = {f.symbol: f for f in funcs}
    results, names, full_names, targets = check.diff_with_targets(funcs, _state["orig"], _state["by_name"],
                                                                  source=source)
    out = []
    for res in results:
        named = []
        if res.bytes_match:
            bad = asmdiff.check_relocs(res, _state["orig"], targets).mismatches
            bad += check.special_mismatches(res, _state["orig"], targets, full_names, source, set(by_symbol))
            difference = "wrong reference" if bad else "match"
            named = named_references(res, targets)
        else:
            kind = asmdiff.classify(_state["orig"].function(res.address), by_symbol[res.symbol].code).split(" ")[0]
            difference = drafts.KINDS.get(kind, kind)
        f = {"address": res.address, "name": names.get(res.symbol, res.symbol), "difference": difference,
             "similarity": round(res.score * 100, 1), "differing": len(res.diff_insns),
             "digest": drafts.code_digest(by_symbol[res.symbol]), "named": named}
        if keep:
            f["res"], f["code"] = res, by_symbol[res.symbol].code
        out.append(f)
    return out


def named_references(res, targets) -> list[tuple[str, int]]:
    """(symbol, the address the original has there) for each reference of a byte-matching function to a name
    tools/check.py cannot resolve (a vtable by class name, a named constructor): tools/name_check.py's
    collection, for one function. Names local to an object are left out."""
    import name_check
    asmdiff = _state["asmdiff"]
    orig = _state["orig"]
    unresolved: set[str] = set()

    def resolve(symbol: str) -> int:
        address = targets(symbol)
        if address is None:
            unresolved.add(symbol)
            return name_check.SENTINEL
        return address

    def word_at(address: int) -> int | None:
        data = orig.data_at(address, 4)
        return int.from_bytes(data, "little") if data else None
    out = []
    for m in asmdiff.check_relocs(res, orig, resolve).mismatches:
        if m.symbol in unresolved and m.kind in name_check.WHOLE and m.actual is not None \
                and m.expected is not None and not name_check.is_local(m.symbol):
            target = m.actual - (m.expected - name_check.SENTINEL)
            if m.kind in ("call26", "jump26"):
                target = name_check.through_thunks(target, orig.sizes.get, word_at)
            out.append((m.symbol, target))
    return sorted(set(out))


def tree_names(version: str) -> tuple[dict[str, dict[int, int]], object]:
    """({symbol: {address: how many references of the tree's matching functions point there}}, code_of) from
    the objects tools/check.py built (tools/name_check.py's collection; empty when check.py has not run)."""
    if "tree_names" not in _state:
        import name_check
        uses, _names, code_of = name_check.collect(version)
        table: dict[str, dict[int, int]] = {}
        for (scope, symbol), refs in uses.items():
            if scope == "":
                for address, _src, _fn in refs:
                    table.setdefault(symbol, {}).setdefault(address, 0)
                    table[symbol][address] += 1
        _state["tree_names"] = (table, code_of)
    return _state["tree_names"]


def stray_names(named: list[tuple[str, int]], tree: dict[str, dict[int, int]], code_of=None) -> list[str]:
    """The references of a matching candidate that give a name another address than the tree's matching
    functions give it (tools/name_check.py's test, before the candidate is in the tree): the wrong class's
    vtable, the wrong constructor. The bytes agree either way; only the relocation's target tells. Addresses
    that hold the same code (two instantiations of one template) count as one, as name_check counts them."""
    out = []
    for symbol, address in named:
        usual = tree.get(symbol)
        if not usual or address in usual:
            continue
        if code_of is not None:
            codes = {code_of(a) for a in list(usual) + [address]}
            if len(codes) == 1 and None not in codes:
                continue
        most = max(usual, key=lambda a: (usual[a], -a))
        out.append(f"{symbol} is at {address:#x} here and at {most:#x} in {usual[most]} reference(s) of the tree")
    return out


def disassemble(code: bytes, base: int) -> list[str]:
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    return [f"{i.mnemonic} {i.op_str}" for i in cs.disasm(code, base)]


def diff_rows(left: list[str], right: list[str], differing: set[int], context: int = 3,
              limit: int = DIFF_MAX) -> str:
    """The rows of a side-by-side listing that differ, each with `context` rows around it."""
    n = max(len(left), len(right))
    marked = {i for i in range(n) if i in differing or i >= min(len(left), len(right))}
    shown = sorted({j for i in marked for j in range(max(0, i - context), min(n, i + context + 1))})
    out, last = [], -1
    for i in shown[:limit]:
        if i != last + 1:
            out.append("   ...")
        out.append(f"{'!!' if i in marked else '  '} {i:3} {left[i] if i < len(left) else '':40} "
                   f"{right[i] if i < len(right) else ''}".rstrip())
        last = i
    if len(shown) > limit:
        out.append(f"   ... ({len(shown) - limit} more rows not shown)")
    return "\n".join(out)


def excerpt(f: dict) -> str:
    """What separates a compiled function from the original: its kind, its shape and the differing rows."""
    asmdiff, orig = _state["asmdiff"], _state["orig"].function(f["address"])
    left, right = disassemble(orig, f["address"]), disassemble(f["code"], f["address"])
    return (f"KIND {asmdiff.classify(orig, f['code'])}\nSHAPE {asmdiff.structure(orig, f['code'])}\n"
            + diff_rows(left, right, set(f["res"].diff_insns)))


def listing(address: int) -> str:
    rows = disassemble(_state["orig"].function(address), address)
    if len(rows) > LISTING_MAX:
        return ""
    return "\n".join(f"{i:3} {r}" for i, r in enumerate(rows))


def scratch(run: str, *parts: str) -> Path:
    return nb.run_dir(run) / "work" / Path(*parts)


def compile_text(text: str, path: str, where: Path, keep: bool = False, model: bool = False) -> list[dict] | str:
    """Compile `text` as a scratch copy of the repository file `path` (its relative includes rewritten); `model`:
    the text is made with a model's answer (compile_source())."""
    import drafts
    where.mkdir(parents=True, exist_ok=True)
    src = where / Path(path).name
    src.write_text(drafts.rehome(text, (ROOT / path).parent, where), encoding="utf-8", newline="\n")
    return compile_source(src, path, where / (Path(path).stem + ".o"), keep, model)


# ---------------------------------------------------------------------------------------------------- pools


def answered(result: dict) -> bool:
    """Whether a batch result is an answer: the request finished its turn. An errored, expired or cancelled request
    and one the output cap cut off (stop reason `max_tokens`) are not; they are asked again."""
    return (result.get("result") or {}).get("type") == "succeeded" and stop_reason(result) != "max_tokens"


def asked_before(pool: str, exclude: str = "") -> set[int]:
    """Addresses earlier runs of this pool already asked about: every item of a submitted run not fetched yet, and
    of a fetched run (results.jsonl) the items that got an answer (answered())."""
    out: set[int] = set()
    if nb.STATE.is_dir():
        for m in nb.STATE.glob("*/meta.json"):
            if m.parent.name == exclude or not (m.parent / "batch.json").exists():
                continue
            info = json.loads(m.read_text(encoding="utf-8"))
            if info.get("kind") != KIND[pool]:
                continue
            items = info["items"]
            if (m.parent / "results.jsonl").is_file():
                done = {r.get("custom_id") for r in nb.read_jsonl(m.parent / "results.jsonl") if answered(r)}
                items = [i for i in items if i["custom_id"] in done]
            out |= {int(i["address"], 16) for i in items}
    return out


def clean_files() -> dict[str, list[tuple[int, str]]]:
    """Hand-written sources of src/ with a steering form: path -> [(line, kind)]."""
    import fakematch
    out: dict[str, list[tuple[int, str]]] = {}
    for f in fakematch.hand_written([ROOT / "src"]):
        if f.suffix != ".cpp":
            continue
        text = f.read_text(encoding="utf-8", errors="replace")
        if not any(w in text for w in ("asm", "volatile", "+", "{")):
            continue
        rel = f.relative_to(ROOT).as_posix()
        hits = sorted({(h.line, h.kind) for h in fakematch.scan_text(rel, text) if h.kind in STEERING})
        if hits:
            out[rel] = hits
    return out


def clean_candidates(run: str, jobs: int, max_size: int, skip: set[int]) -> list[dict]:
    """Matching functions with a steering form in their own text, smallest first."""
    files = {p: h for p, h in clean_files().items() if len(read(p)) <= FILE_MAX}

    def one(path: str) -> list[dict]:
        text = read(path)
        found = compile_source(ROOT / path, path, scratch(run, "base", re.sub(r"\W+", "_", path) + ".o"))
        if isinstance(found, str):
            return []
        out = []
        for f in found:
            span = definition_span(text, f["name"])
            if f["difference"] != "match" or span is None or _state["status"].get(f["address"]) != "O":
                continue
            lo, hi = line_of(text, span[0]), line_of(text, span[1])
            hits = [(ln, k) for ln, k in files[path] if lo <= ln <= hi]
            size = _state["sizes"].get(f["address"], 0)
            if hits and size <= max_size and f["address"] not in skip:
                out.append({"pool": "clean", "address": f"0x{f['address']:x}", "name": f["name"], "path": path,
                            "size": size, "hits": hits})
        return out
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        items = [i for group in ex.map(one, sorted(files)) for i in group]
    return sorted(items, key=lambda i: (i["size"], i["address"]))


def near_candidates(min_similarity: float | None, max_size: int, skip: set[int]) -> list[dict]:
    """Drafts close to the original, fewest differing instructions first (grades as drafts/INDEX.csv has them;
    each is compiled again when its request is built)."""
    import drafts
    out = []
    for r in drafts.read_index():
        try:
            sim, differing = float(r["similarity"]), int(r["differing_instructions"])
        except ValueError:
            continue
        close = r["difference"] == REGISTERS if min_similarity is None else \
            (sim >= min_similarity and r["difference"] not in ("match", "build fails", "wrong reference"))
        if not close or int(r["size"]) > max_size or int(r["address"], 16) in skip:
            continue
        if not (ROOT / r["file"]).is_file() or len(read(r["file"])) > FILE_MAX:
            continue
        out.append({"pool": "near", "address": r["address"], "path": r["file"], "size": int(r["size"]),
                    "differing": differing, "difference": r["difference"]})
    return sorted(out, key=lambda i: (i["differing"], i["size"], i["address"]))


def take(items: list[dict], limit: int, spread: bool) -> list[dict]:
    """The first `limit` items, or with `spread` that many at even steps through the whole list."""
    if limit <= 0 or len(items) <= limit:
        return items
    if not spread:
        return items[:limit]
    return [items[(i * len(items)) // limit] for i in range(limit)]


def context(item: dict, run: str) -> dict | None:
    """What a request shows for one function, or None when it cannot be asked about (the file does not build,
    no definition is found, a draft that matches already)."""
    path, address = item["path"], int(item["address"], 16)
    text = read(path)
    # an object of its own: build runs functions of one file in parallel, and a shared object was overwritten or
    # locked under a reader (Windows), which dropped a function as not askable
    obj = scratch(run, "base", f"{address:x}", re.sub(r"\W+", "_", path) + ".o")
    found = compile_source(ROOT / path, path, obj, keep=True)
    if isinstance(found, str):
        return None
    f = next((x for x in found if x["address"] == address), None)
    if f is None or definition_span(text, f["name"]) is None:
        return None
    ctx = {"name": f["name"], "text": text, "sha": sha(text), "notes": [], "diff": "", "listing": "",
           "barriers": []}
    ctx["headers"], left_out = headers_for(path, text)
    if left_out:
        ctx["notes"].append("headers left out: " + ", ".join(left_out))
    if item["pool"] == "near":
        if f["difference"] in ("match", "wrong reference"):
            return None
        ctx["diff"] = excerpt(f)
        ctx["difference"], ctx["differing"] = f["difference"], f["differing"]
    else:
        ctx["listing"] = listing(address)
        import fakematch
        lines = text.split("\n")
        for ln, kind in item["hits"]:
            if kind != "barrier":
                continue
            raw = lines[ln - 1].strip()
            commented = ln >= 2 and lines[ln - 2].strip().startswith("//")
            without = fakematch.without_barrier(lines, ln, commented)
            if without is None:
                continue
            got = compile_text("\n".join(without), path, scratch(run, "nobarrier", f"{address:x}_{ln}"), keep=True)
            g = None if isinstance(got, str) else next((x for x in got if x["address"] == address), None)
            if g is None:
                continue
            ctx["barriers"].append({"line": ln, "text": raw, "without": "the function still matches without it"
                                    if g["difference"] == "match" else excerpt(g)})
        # the declarations other files have of it (a header's, its callers'): a rewrite keeps their types
        ctx["declared_as"] = [] if "::" in f["name"] else \
            [(rel, d) for rel, d in own_declarations(f["name"]) if rel != path]
    return ctx


# ---------------------------------------------------------------------------------------------------- requests


def max_tokens_for(fn_chars: int, k: int) -> int:
    """An output cap sized from the function: K rewrites of it, plus room to think (thinking counts, and took
    over 12,000 tokens in half of the first pilot's requests, which were lost whole)."""
    return int(min(48_000, max(32_000, 28_000 + k * (fn_chars / 3.0) * 1.5)))


def custom_id(pool: str, address: str) -> str:
    return f"{PREFIX[pool]}-{int(address, 16):x}"


def file_block(item: dict, ctx: dict) -> str:
    parts = []
    if ctx["headers"]:
        parts.append("Headers the file includes (the project's own):\n"
                     + "\n".join(nb.fence(p, t) for p, t in ctx["headers"]))
    parts.append(f"The source file, whole:\n" + nb.fence(item["path"], ctx["text"]))
    return "\n".join(parts)


def task_text(item: dict, ctx: dict, k: int) -> str:
    span = definition_span(ctx["text"], ctx["name"])
    lo, hi = line_of(ctx["text"], span[0]), line_of(ctx["text"], span[1])
    head = (f"Function: {ctx['name']} at {item['address']} ({item['size']} bytes of code), lines {lo} to {hi} of "
            f"{item['path']}.\n")
    parts = []
    if item["pool"] == "clean":
        parts.append("Task: CLEAN.\n" + head + "It matches the original now. Steering forms in it: "
                     + "; ".join(f"line {ln}: {kind}" for ln, kind in item["hits"]) + ".\n")
        for b in ctx["barriers"]:
            parts.append(f"Without the barrier on line {b['line']} (`{b['text']}`) the compiler gives (original "
                         f"left, without the barrier right):\n{b['without']}\n")
        declared = ctx.get("declared_as") or []
        if declared:
            parts.append(DECLARED + ("\n" + DECLARED_APART if len(declared) > 1 else "") + "\n"
                         + "\n".join(nb.fence(rel, with_local_context(rel, text) if rel.startswith("src/") else text)
                                     for rel, text in declared) + "\n")
        parts.append(NO_COPY + "\n")
        if ctx["listing"]:
            parts.append("The original's code, which the function compiles to now:\n" + ctx["listing"] + "\n")
    else:
        parts.append("Task: NEAR.\n" + head + f"The draft differs from the original in {ctx['differing']} "
                     f"instruction(s):\n{ctx['diff']}\n")
    if ctx["notes"]:
        parts.append("Left out of this request: " + "; ".join(ctx["notes"]) + "\n")
    parts.append(f"Return {k} different candidates in the JSON form required.")
    return "\n".join(parts)


def build_requests(entries: list[tuple[dict, dict]], k: int = K, model: str = MODEL, effort: str = EFFORT,
                   cache: bool = True, max_tokens: int | None = None) -> tuple[list[dict], list[dict]]:
    """Requests for (item, context) pairs, ordered so the functions of one file are adjacent. The rules (system)
    are one cached prefix for the whole batch; a file's headers and text are a second cached block when more
    than one request shares them; what differs per function comes last."""
    entries = sorted(entries, key=lambda e: (e[0]["path"], int(e[0]["address"], 16)))
    per_file: dict[tuple[str, str], int] = {}
    for item, ctx in entries:
        per_file[(item["path"], ctx["sha"])] = per_file.get((item["path"], ctx["sha"]), 0) + 1
    system = [{"type": "text", "text": RULES}]
    if cache and len(entries) > 1 and len(RULES) / nb.CHARS_PER_TOKEN >= nb.MIN_CACHE_TOKENS:
        system[0]["cache_control"] = nb.cache_control("5m")
    requests, meta = [], []
    for item, ctx in entries:
        shared = {"type": "text", "text": file_block(item, ctx)}
        if cache and per_file[(item["path"], ctx["sha"])] > 1:
            shared["cache_control"] = nb.cache_control("5m")
        span = definition_span(ctx["text"], ctx["name"])
        cid = custom_id(item["pool"], item["address"])
        params = {
            "model": model,
            "max_tokens": max_tokens or max_tokens_for(span[1] - span[0], k),
            "thinking": nb.THINKING,
            "output_config": {"effort": effort, "format": {"type": "json_schema", "schema": SCHEMA}},
            "system": system,
            "messages": [{"role": "user", "content": [shared, {"type": "text", "text": task_text(item, ctx, k)}]}],
        }
        requests.append({"custom_id": cid, "params": params})
        meta.append({"custom_id": cid, "pool": item["pool"], "address": item["address"], "name": ctx["name"],
                     "path": item["path"], "sha": ctx["sha"], "size": item["size"], "k": k,
                     "hits": item.get("hits", []), "differing": ctx.get("differing", ""),
                     "difference": ctx.get("difference", ""), "notes": ctx["notes"]})
    ids = [r["custom_id"] for r in requests]
    if len(set(ids)) != len(ids) or not all(nb.CUSTOM_ID.match(i) for i in ids):
        raise SystemExit("match_batch: custom ids are not unique or not of the allowed form")
    return requests, meta


def candidates_of(result: dict) -> tuple[list[dict], str]:
    """(the candidates one batch result gave, status). Anything but a finished turn with JSON of the schema's
    shape gives none: an errored or expired request, a refusal, a truncated answer."""
    data, status = nb.answer_of(result)
    if data is None:
        return [], status
    cands = data.get("candidates")
    if not isinstance(cands, list):
        return [], "no candidates: answer outside the schema"
    good = [{"code": c["code"], "change": " ".join(str(c.get("change", "")).split())} for c in cands
            if isinstance(c, dict) and isinstance(c.get("code"), str) and c["code"].strip()]
    return good, "ok" if good else "no candidates"


# ---------------------------------------------------------------------------------------------------- first drafts


def first_setup(version: str, listing_source=None) -> None:
    """What the first-draft pool reads besides init(): the units, the function list's rows, the drafts, the
    listing source (BinaryListing on the dump unless a test gives a fake)."""
    init(version)
    if "units" in _state:
        return
    import tu_map
    from dread import functions
    _state["rows"] = {int(r["address"], 16): r for rows in functions.by_file().values() for r in rows}
    _state["units"] = tu_map.load_map()
    _state["starts"] = tu_map.unit_starts(_state["units"])
    _state["listing"] = listing_source or fd.BinaryListing(version, ROOT)


def unit_of(address: int) -> dict | None:
    import tu_map
    return tu_map.find_unit(_state["units"], address, _state["starts"])


def first_target(address: int) -> tuple[str, str]:
    """(the file a first draft of this function belongs in, the file of its own beside it): src/<the unit's
    folder>/<the stem tools/tu_map.py suggests>.cpp, or fn_<address>.cpp where tu_map suggests none."""
    import tu_map
    u = unit_of(address)
    folder = tu_map.source_folder(u) if u else "game/UnkTU"
    own = f"src/{folder}/{fd.placeholder(address)}.cpp"
    hints = u["class_hint"].split(";") if u and u["class_hint"] else []
    if hints and u["hint_source"] in tu_map.NAMED_SOURCES:
        stem = re.sub(r"[^A-Za-z0-9_]+", "_", hints[0].replace("::", "_")).strip("_")
        return f"src/{folder}/{stem}.cpp", own
    return own, own


def declarations() -> tuple[dict[str, str], dict[str, str]]:
    """(fn_/g_unk_ name -> the header under include/ that declares it, class or struct name -> the header that
    defines it), from the project's own headers; include/reflected/ wins for a class (its layout)."""
    if "decls" not in _state:
        names: dict[str, str] = {}
        classes: dict[str, str] = {}
        for p in sorted((ROOT / "include").rglob("*.h")):
            rel = p.relative_to(ROOT / "include").as_posix()
            text = nb.mask(p.read_text(encoding="utf-8", errors="replace"))
            for m in re.finditer(r"\b((?:fn|g_unk)_[0-9a-f]{6,})\b", text):
                names.setdefault(m.group(1), rel)
            for m in re.finditer(r"^[ \t]*(?:class|struct)[ \t]+([A-Za-z_]\w*)\b[^;{]*\{", text, re.M):
                if rel.startswith("reflected/") or m.group(1) not in classes:
                    classes[m.group(1)] = rel
        _state["decls"] = (names, classes)
    return _state["decls"]


def source_of(address: int) -> tuple[str, str] | None:
    """(file, the definition with the comment above it) of a function already written under src/, by hand;
    None when it is not found or its text has a steering form (an example is copied from)."""
    import fakematch
    from progress import GENERATED_DIRS
    row = _state["rows"].get(address)
    if row is None:
        return None
    name = row["name"]
    last = name.split("::")[-1]
    if "grep" not in _state:
        _state["grep"] = {}
    if last not in _state["grep"]:
        out = subprocess.run(["git", "grep", "-l", "-E", rf"\b{re.escape(last)}\s*\(", "--", "src/*.cpp"], cwd=ROOT,
                             capture_output=True, text=True, encoding="utf-8", errors="replace").stdout
        _state["grep"][last] = [f for f in out.split() if f.split("/")[1] not in GENERATED_DIRS]
    for rel in _state["grep"][last]:
        text = read(rel)
        span = definition_span(text, name)
        if span is None:
            continue
        excerpt_ = text[comment_start(text, span[0]):span[1]]
        if fakematch.scan_text(rel, excerpt_) or re.search(r"always_inline|noinline|flatten", excerpt_):
            return None
        return rel, excerpt_
    return None


def vtable_info(version: str) -> tuple[dict[int, set[int]], dict[int, set[str]]]:
    """(function -> its same-slot siblings, function -> the classes named among the functions of its tables),
    from build/vtables/<version>/slots.csv (empty when that has not been built)."""
    if "vtables" not in _state:
        import vtables
        siblings = vtables.sibling_map(version)
        classes: dict[int, set[str]] = {}
        if vtables.slots_path(version).exists():
            tables: dict[int, set[int]] = {}
            for s in vtables.read(version):
                tables.setdefault(s["table"], set()).add(s["function"])
            for fns in tables.values():
                named = {fd.class_of(_state["rows"][f]["name"]) for f in fns if f in _state["rows"]} - {""}
                for f in fns:
                    classes.setdefault(f, set()).update(named)
        _state["vtables"] = (siblings, classes)
    return _state["vtables"]


def ref_name(address: int) -> str:
    """The function list's name of a callee (an import stub by its import's name), or a global's name:
    data/global_names.csv's, else g_unk_<addr>."""
    from dread import global_names
    row = _state["rows"].get(address)
    return row["name"].removeprefix("<EXTERNAL>::") if row else global_names.label(address)


# A function declared at the start of a line of a header (a call inside an inline body is indented).
NAMED_DECL = re.compile(r"^(?!return\b|else\b|typedef\b|using\b|template\b)(?:[\w:<>,]+[ \t*&]+)+([A-Za-z_]\w*)[ \t]*\(",
                        re.M)


def named_declarations() -> dict[str, str]:
    """Unqualified function name -> the header under include/ that declares it at namespace scope: where a
    callee the function list has a real name for (StringPool_Release) is declared."""
    if "named_decls" not in _state:
        found: dict[str, str] = {}
        for p in sorted((ROOT / "include").rglob("*.h")):
            rel = p.relative_to(ROOT / "include").as_posix()
            for m in NAMED_DECL.finditer(nb.mask(p.read_text(encoding="utf-8", errors="replace"))):
                found.setdefault(m.group(1), rel)
        _state["named_decls"] = found
    return _state["named_decls"]


def source_files(ident: str) -> list[str]:
    """The hand-written sources under src/ that mention an identifier."""
    from progress import GENERATED_DIRS
    out = subprocess.run(["git", "grep", "-l", "-w", "-F", ident, "--", "src/*.cpp"], cwd=ROOT,
                         capture_output=True, text=True, encoding="utf-8", errors="replace").stdout
    return sorted(f for f in out.split() if f.split("/")[1] not in GENERATED_DIRS)


def source_declaration(ident: str) -> tuple[str, str] | None:
    """(file, declaration) of a function or global no header declares, as a hand-written source writes it: the
    signature of its definition when a source defines it, else the first declaration a source has of it."""
    cache = _state.setdefault("src_decls", {})
    if ident not in cache:
        declared = None
        cache[ident] = None
        for rel in source_files(ident):
            text = read(rel)
            masked = nb.mask(text)
            span = definition_span(text, ident)
            brace = masked.find("{", span[0]) if span else -1
            if brace >= 0 and "(" in masked[span[0]:brace]:
                cache[ident] = (rel, " ".join(text[span[0]:brace].split()) + ";")
                break
            m = re.search(rf"^(?![ \t#}}])[^;{{}}]*\b{re.escape(ident)}\b[^;{{}}=]*;", masked, re.M)
            if m and declared is None:
                declared = (rel, " ".join(text[m.start():m.end()].split()))
        else:
            cache[ident] = declared
    return cache[ident]


def declaring_files(ident: str) -> list[str]:
    """The headers under include/ and hand-written sources under src/ that mention an identifier, headers
    first."""
    from progress import GENERATED_DIRS
    out = subprocess.run(["git", "grep", "-l", "-w", "-F", ident, "--", "include/*.h", "src/*.cpp", "src/*.h"],
                         cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace").stdout
    files = [f for f in out.split() if f.startswith("include/") or f.split("/")[1] not in GENERATED_DIRS]
    return sorted(files, key=lambda f: (not f.startswith("include/"), f))


def own_declarations(ident: str) -> list[tuple[str, str]]:
    """(file, declaration) for each different way the tree already declares a function nobody has written: by
    a header, or by the files of its callers. One row per signature (parameter names and spacing aside), the
    headers' first, with the first file that has it."""
    seen: dict[str, tuple[str, str]] = {}
    for rel in declaring_files(ident):
        masked = nb.mask(read(rel))
        for m in re.finditer(rf"^(?![ \t]*(?:#|return\b|typedef\b|using\b))[^;{{}}=]*\b{re.escape(ident)}[ \t]*\([^;{{}}=]*\)"
                             rf"[^;{{}}=()]*;", masked, re.M):
            text = " ".join(m.group(0).split())
            if re.match(r"^[\w:<>,*&\s\"]+\b" + re.escape(ident) + r"\s*\(", text) is None or text.startswith(ident):
                continue                     # a call statement, not a declaration
            seen.setdefault(fd.signature_key(text, ident), (rel, text))
    return list(seen.values())


def reference(address: int) -> dict:
    """How a source names a callee or global of the original, and where it is declared: {name (the identifier
    to write), listed (the function list's name, which the listing shows), header (under include/, or ''),
    declared ((file, text) from src/ when no header has it, else None)}. A function a header declares by its
    fn_<address> placeholder is written that way whatever the function list calls it (a class getter of
    include/base/reflection/UnkClassGetters.h); a method is declared by its class's header; a named free
    function by the header that declares that name."""
    names, classes = declarations()
    row = _state["rows"].get(address)
    listed = ref_name(address)
    out = {"name": listed, "listed": listed, "header": "", "declared": None}
    if row is not None and fd.is_import(row):
        return out
    own = fd.placeholder(address) if row is not None else listed
    if own in names:
        return {**out, "name": own, "header": names[own]}
    if listed != own:
        cls = fd.class_of(listed)
        if cls and cls in classes:
            return {**out, "header": classes[cls], "cls": cls}
        if cls == "" and listed.split("::")[-1] in named_declarations():
            return {**out, "header": named_declarations()[listed.split("::")[-1]]}
    for ident in dict.fromkeys((own, listed.split("::")[-1])):
        found = source_declaration(ident)
        if found:
            return {**out, "name": ident if ident == own else listed, "declared": found}
    return out


def first_pool(args, skip: set[int]) -> tuple[list[dict], int]:
    """(the never-attempted functions every filter of the command line keeps, as build items; how many functions
    were never attempted)."""
    import drafts
    drafted = {int(r["address"], 16) for r in drafts.read_index()}
    rows = [r for r in _state["rows"].values()]
    pool = fd.never_attempted(rows, drafted)
    band = fd.parse_band(args.band) if args.band else None
    ready = None
    if args.ready:
        import callgraph
        import hubs
        g = callgraph.CallGraph(args.version)
        ready = {f["address"] for f in pool if f["address"] in g.funcs and hubs.record(g, f["address"], None)["ready"]}
    src = _state["listing"]
    static = (lambda a: bool(set(fd.GUARD_IMPORTS) & src.refs(a)["imports"])) if args.no_local_static else None
    chosen = fd.select(pool, band=band, subsystem=args.subsystem, unit=args.unit, unit_of=unit_of, ready=ready,
                       local_static=static, skip=skip, limit=args.limit, per_unit=args.per_unit,
                       whole_units=getattr(args, "whole_units", False))
    out = []
    for f in chosen:
        path, own = first_target(f["address"])
        out.append({"pool": "first-draft", "address": f"0x{f['address']:x}", "name": f["name"], "size": f["size"],
                    "unit": f["unit"], "path": path, "own": own, "band": fd.band_label(band)})
    return out, len(pool)


def first_context(item: dict, version: str) -> dict | None:
    """What a first-draft request shows of one function, or None when it cannot be asked about (no code, a
    listing longer than FIRST_LISTING_MAX)."""
    a = int(item["address"], 16)
    src = _state["listing"]
    text = src.listing(a)
    if not text or text.count("\n") + 1 > FIRST_LISTING_MAX:
        return None
    refs = src.refs(a)
    names, classes = declarations()
    found = [reference(c) for c in sorted(refs["calls"])] + [reference(g) for g in sorted(refs["globals"])]
    calls = [r["name"] for r in found[:len(refs["calls"])]]
    data = [r["name"] for r in found[len(refs["calls"]):]]
    cls = fd.class_of(item["name"])
    wanted = {n.split("::")[-1] for n in calls + data} | {cls} - {""}
    headers = {r["header"] for r in found if r["header"]}
    if item["name"] in names:
        headers.add(names[item["name"]])                 # the unit's header may declare the function itself
    # a class is wanted whole only where a callee is declared in it (a getter a header declares by its
    # placeholder is not: its class's name would keep every declaration of a trimmed header that mentions it)
    for c in [r.get("cls", "") for r in found] + [cls]:
        if c and c in classes:
            headers.add(classes[c])
            wanted.add(c)
    # the types the callees' and globals' declarations name: a person writing the call needs their layouts
    shown = "\n".join(r["declared"][1] for r in found if r["declared"])
    for r in found:
        if r["header"] and (ROOT / "include" / r["header"]).is_file():
            header = (ROOT / "include" / r["header"]).read_text(encoding="utf-8", errors="replace")
            shown += "\n" + "\n".join(ln for ln in header.splitlines()
                                      if re.search(rf"\b{re.escape(r['name'].split('::')[-1])}\b", ln))
    type_headers, type_names = set(), set()
    for t in sorted(set(re.findall(r"\b[A-Z]\w+", nb.mask(shown)))):
        if t in classes and classes[t] not in headers:
            type_headers.add(classes[t])
            type_names.add(t)
    whole = {classes[cls]} if cls in classes and classes[cls].startswith("reflected/") else set()
    # a reflected function's invoker is written with the tree's own value type and its two helpers, whole
    invoker = fd.is_reflected_invoker(text) and (ROOT / "include" / INVOKER_HEADER).is_file()
    if invoker:
        headers.add(INVOKER_HEADER)
        type_headers.discard(INVOKER_HEADER)
        whole.add(INVOKER_HEADER)
    layout = "" if cls in classes and classes[cls].startswith("reflected/") or not cls else nb.reflected_members(cls)
    siblings, vt_classes = vtable_info(version)
    slot = next((s for s in sorted(siblings.get(a, ())) if s != a and _state["status"].get(s) == "O"
                 and source_of(s)), None)
    return {"name": item["name"], "listing": text, "calls": calls, "imports": sorted(refs["imports"]),
            "data": data, "headers": sorted(headers), "type_headers": sorted(type_headers),
            "type_names": sorted(type_names),
            "listed": {r["name"]: r["listed"] for r in found if r["listed"] != r["name"]},
            "undeclared": sorted({r["declared"] for r in found if r["declared"]}),
            "whole": sorted(whole), "wanted": sorted(wanted),
            "class": cls, "layout": layout, "slot": slot, "vt_classes": sorted(vt_classes.get(a, ())),
            "invoker": bool(invoker), "refs": len(found) + len(refs["imports"]),
            "declared_as": [] if "::" in item["name"] else own_declarations(item["name"]),
            "known_names": sorted({n for n in calls + data if PLACEHOLDER.fullmatch(n)}), "notes": []}


def unit_siblings(unit: int | None, asked: set[int]) -> list[int]:
    """Up to SIBLINGS matched functions of the unit with readable source, nearest the asked-about ones first."""
    if unit is None:
        return []
    u = next(x for x in _state["units"] if x["index"] == unit)
    lo = min(asked)
    matched = sorted((a for a in _state["rows"] if u["start_i"] <= a < u["end_i"] and _state["status"].get(a) == "O"
                      and a not in asked), key=lambda a: abs(a - lo))
    out = []
    for a in matched:
        if source_of(a):
            out.append(a)
            if len(out) == SIBLINGS:
                break
    return out


def defined_names(piece: str) -> set[str]:
    """The names a (masked) declaration at namespace scope defines or declares: a type, a function, a global,
    an alias."""
    head = piece.split("{")[0]
    names = set(re.findall(r"\b(?:struct|class|union|enum(?:\s+class)?)\s+([A-Za-z_]\w*)", head))
    names |= set(re.findall(r"\busing\s+(?:[\w:]*::)?([A-Za-z_]\w*)\s*[=;]", head))
    call = re.search(r"([A-Za-z_]\w*)\s*\(", head)
    if call:
        names.add(call.group(1))
    elif "{" not in piece:
        last = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;\s*$", head.strip())
        if last:
            names.add(last.group(1))
    return names


def source_pieces(text: str) -> list[tuple[int, int]]:
    """(start, end) of each declaration or definition at the top level of a source: up to a `;` outside braces,
    or to the brace that closes a body (with the `;` after it, for a type). Namespace braces are not followed:
    a namespace's contents come as one piece."""
    m = nb.mask(text)
    out, start, depth = [], 0, 0
    for i, c in enumerate(m):
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0 and not m[i + 1:].lstrip().startswith(";"):
                out.append((start, i + 1))
                start = i + 1
        elif c == ";" and depth == 0:
            out.append((start, i + 1))
            start = i + 1
    return [(s, e) for s, e in out if m[s:e].strip()]


def with_local_context(rel: str, excerpt: str) -> str:
    """A matched function as a request shows it: its whole file when that is short, else the function after the
    types, helpers and declarations of its file that it uses (and those they use). Without them an example reads
    `self->Reserve(n)` with no struct, and the model invents the object the unit already describes."""
    if not (ROOT / rel).is_file():
        return excerpt
    text = read(rel)
    if len(text) <= SIBLING_WHOLE:
        return text.strip()
    m = nb.mask(text)
    at = text.find(excerpt)
    pieces = [(s, e) for s, e in source_pieces(text) if not (at >= 0 and s <= at < e)
              and not (at >= 0 and at <= s < at + len(excerpt))]
    wanted = set(re.findall(r"[A-Za-z_]\w*", nb.mask(excerpt)))
    chosen: set[int] = set()
    for _ in range(3):
        new = {i for i, (s, e) in enumerate(pieces) if i not in chosen and defined_names(m[s:e]) & wanted}
        if not new:
            break
        chosen |= new
        for i in new:
            wanted |= set(re.findall(r"[A-Za-z_]\w*", m[pieces[i][0]:pieces[i][1]]))
    out = "\n\n".join([text[s:e].strip() for i, (s, e) in enumerate(pieces) if i in chosen] + [excerpt])
    return out if len(out) <= SIBLING_MAX else excerpt


def unit_block(unit: int | None, group: list[tuple[dict, dict]]) -> tuple[str, list[str], str]:
    """(the text a unit's requests share, the include lines a new file of the unit starts with, the text of
    every declaration shown, for the screen)."""
    wanted = set().union(*(set(c["wanted"]) for _, c in group))
    headers = sorted(set().union(*(set(c["headers"]) for _, c in group)))
    # after them (they are the first to go when there is no room): the headers of the types those name
    types = set().union(*(set(c.get("type_headers", ())) for _, c in group)) - set(headers)
    type_names = set().union(*(set(c.get("type_names", ())) for _, c in group))
    headers += sorted(types)
    whole = set().union(*(set(c["whole"]) for _, c in group))
    used, shown, notes, bodies = 0, [], [], {}
    for rel in headers:
        raw = (ROOT / "include" / rel).read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
        # a type's header is trimmed to the type, the others to the callees (a type's name would keep every
        # declaration that mentions it)
        bodies[rel] = (raw, False) if rel in whole else \
            trim_header(raw, wanted | type_names if rel in types else wanted)
    # the shortest first, so that one long header costs itself and not the declarations of several callees
    for rel in sorted(headers, key=lambda h: (h in types, len(bodies[h][0]), h)):
        body, dropped = bodies[rel]
        if used + len(body) > HEADERS_MAX:
            notes.append(rel)
            continue
        used += len(body)
        shown.append((rel, body, dropped))
    shown.sort(key=lambda s: headers.index(s[0]))
    # a header left out for room is still included: the names it declares are given to the model by name
    includes = ['#include "types.h"'] + [f'#include "{rel}"' for rel in headers if rel != "types.h"]
    parts = []
    u = next((x for x in _state["units"] if x["index"] == unit), None) if unit is not None else None
    if u is not None:
        parts.append(f"Unit {u['index']} of the original ({u['functions']} functions, class hint "
                     f"{u['class_hint'] or 'none'}): the functions below belong to it.")
    target = group[0][0]["path"]
    existing = read(target) if (ROOT / target).is_file() else ""
    if shown:
        parts.append("Headers (the project's own; a new file of this unit includes all of them):\n"
                     + "\n".join(nb.fence("include/" + rel + (" (trimmed to what these functions use)" if d else ""),
                                          body) for rel, body, d in shown))
    layouts = [c["layout"] for _, c in group if c["layout"]]
    if layouts:
        parts.append("Class layouts from reflection (tools/gen_fields.py):\n"
                     + "\n".join(nb.fence(f"layout of {c['class']}", c["layout"]) for _, c in group if c["layout"]))
    if existing:
        parts.append("The unit's file, which exists already (a function may go at its end):\n"
                     + nb.fence(target, existing))
    sib = unit_siblings(unit, {int(i["address"], 16) for i, _ in group})
    if sib:
        parts.append("Functions of this unit that already match: our source, as examples of how this compiler's "
                     "output was written as source and of the declarations the unit uses, each with the types and "
                     "helpers of its own file that it uses. A guide, not a template. A type or helper defined in "
                     "one of these files is local to that file: your text cannot use it, so where your function "
                     "works on the same object, define your own type for it, named as the rules say, with the "
                     "same members:\n"
                     + "\n".join(nb.fence(f"{source_of(a)[0]} ({ref_name(a)} at 0x{a:x})",
                                          with_local_context(*source_of(a))) for a in sib))
    if notes:
        parts.append("Headers left out for room: " + ", ".join(notes))
    known = existing + "\n".join(body for _, body, _ in shown) + "\n".join(layouts)
    return "\n\n".join(parts), includes, known


def first_task(item: dict, ctx: dict, k: int, includes: list[str], existing: bool) -> str:
    where = (f"It goes at the end of {item['path']} (shown above); if it cannot, in a file of its own, "
             f"{item['own']}, which starts with the include lines below." if existing else
             f"It goes in a new file, {item['own']}, which starts with these lines (and holds nothing else "
             f"but your text):")
    parts = ["Task: FIRST.",
             f"Function: {ctx['name']} at {item['address']} ({item['size']} bytes of code). {where}",
             "\n".join(includes)]
    declared = ctx.get("declared_as") or []
    if declared:
        parts.append(DECLARED + ("\n" + DECLARED_APART if len(declared) > 1 else "") + "\n"
                     + "\n".join(nb.fence(rel, with_local_context(rel, text) if rel.startswith("src/") else text)
                                 for rel, text in declared))
    listed = ctx.get("listed", {})

    def shown(n: str) -> str:      # the name to write, and the one the listing shows when it is another
        return f"{n} (the listing's {listed[n]})" if n in listed else n
    if ctx["calls"] or ctx["imports"]:
        parts.append("The original calls: " + ", ".join([shown(n) for n in ctx["calls"]] + ctx["imports"]) + ".")
    if ctx["data"]:
        parts.append("It refers to data: " + ", ".join(shown(n) for n in ctx["data"]) + ".")
    if ctx.get("undeclared"):
        parts.append("No header declares these. The sources that define or use them write them as below: declare "
                     "them the same way before your function (forward-declare a type they name that nothing "
                     "shown defines, and do not define it):\n"
                     + "\n".join(nb.fence(rel, text) for rel, text in ctx["undeclared"]))
    if ctx.get("invoker"):
        example = read(INVOKER_EXAMPLE) if (ROOT / INVOKER_EXAMPLE).is_file() else ""
        parts.append("The listing has the shape of a reflected function's invoker: the result is a "
                     "base::reflection::UnkReflValue returned through x8, and the third parameter an array of "
                     f"UnkReflValue*. Write it with that type (include/{INVOKER_HEADER}, shown above), not a struct "
                     "of your own with its members: refl_ArgValue<T>(arg) gives an argument's value (behind "
                     "`arg->type ?` when the original tests the type for null first), refl_EmptyValue() the empty "
                     "result, and a setter's stores are usually one inlined member function of the object."
                     + ("\nOne that matches:\n" + nb.fence(INVOKER_EXAMPLE, example) if example else ""))
    if ctx["slot"] is not None:
        rel, text = source_of(ctx["slot"])
        parts.append("Another class's override of the virtual function this one overrides (the same signature; "
                     "it matches):\n" + nb.fence(rel, text))
    parts.append(NO_COPY)
    parts.append("The original's code (read only: it stays in this request):\n" + ctx["listing"])
    parts.append(f"Return {k} different candidates in the JSON form required.")
    return "\n\n".join(parts)


def build_first_requests(entries: list[tuple[dict, dict]], k: int = K, model: str = MODEL, effort: str = EFFORT,
                         cache: bool = True, max_tokens: int | None = None, ttl: str = FIRST_TTL) \
        -> tuple[list[dict], list[dict]]:
    """First-draft requests, ordered by unit and address so the functions of one unit are adjacent. The rules
    (system) are the first cached prefix; the unit's block (headers, layouts, its matched functions, its file)
    is the second when more than one request of the batch shares it; each function's listing comes last.
    `ttl` is the cache entries' lifetime: a batch's requests start minutes apart, in no order, so the default is
    the 1-hour one (a write costs 2x input instead of 1.25x; tools/name_batch.py prices both)."""
    entries = sorted(entries, key=lambda e: (e[0]["unit"] if e[0]["unit"] is not None else -1,
                                             int(e[0]["address"], 16)))
    groups: dict[object, list[tuple[dict, dict]]] = {}
    for item, ctx in entries:
        groups.setdefault(item["unit"] if item["unit"] is not None else item["address"], []).append((item, ctx))
    system = [{"type": "text", "text": RULES}]
    if cache and len(entries) > 1 and len(RULES) / nb.CHARS_PER_TOKEN >= nb.MIN_CACHE_TOKENS:
        system[0]["cache_control"] = nb.cache_control(ttl)
    requests, meta = [], []
    for key, group in groups.items():
        block, includes, _ = unit_block(group[0][0]["unit"], group)
        shared = {"type": "text", "text": block}
        if cache and len(group) > 1 and len(block) / nb.CHARS_PER_TOKEN >= nb.MIN_CACHE_TOKENS:
            shared["cache_control"] = nb.cache_control(ttl)
        for item, ctx in group:
            existing = (ROOT / item["path"]).is_file()
            cid = custom_id(item["pool"], item["address"])
            tail = {"type": "text", "text": first_task(item, ctx, k, includes, existing)}
            content = [shared, tail] if block else [tail]
            params = {
                "model": model,
                "max_tokens": max_tokens or fd.max_tokens_for_size(item["size"], k, ctx.get("refs", 0)),
                "thinking": nb.THINKING,
                "output_config": {"effort": effort, "format": {"type": "json_schema", "schema": SCHEMA}},
                "system": system,
                "messages": [{"role": "user", "content": content}],
            }
            requests.append({"custom_id": cid, "params": params})
            meta.append({"custom_id": cid, "pool": item["pool"], "address": item["address"], "name": ctx["name"],
                         "size": item["size"], "k": k, "unit": item["unit"], "path": item["path"],
                         "own": item["own"], "existing": existing,
                         "sha": sha(read(item["path"])) if existing else "", "includes": includes,
                         "headers": ctx["headers"], "known_names": ctx["known_names"], "class": ctx["class"],
                         "imports": ctx["imports"], "vt_classes": ctx["vt_classes"], "band": item["band"],
                         "declared_as": [list(d) for d in ctx.get("declared_as") or []], "notes": ctx["notes"]})
    ids = [r["custom_id"] for r in requests]
    if len(set(ids)) != len(ids) or not all(nb.CUSTOM_ID.match(i) for i in ids):
        raise SystemExit("match_batch: custom ids are not unique or not of the allowed form")
    return requests, meta


def known_classes(known: str) -> set[str]:
    return set(declarations()[1]) | fd.defined_types(nb.mask(known))


def screen_first(m: dict, code: str, known: str, taken: frozenset[str] | set[str] = frozenset()) \
        -> tuple[str | None, str, str]:
    """(the candidate's text as it is compiled, the name it proposed for the function or '', why not) for a
    first draft. It must define the function by the name the request gave; a free function it names otherwise
    is renamed to that name, and the name it used is kept as a proposal only when it passes the prefix test
    (a class it names is the type of the first parameter, or the function is in that class's virtual table).
    A new type whose name names a class that fails the test is renamed Unk<n>_<address>."""
    import fakematch
    address = int(m["address"], 16)
    expected = m["name"]
    masked = nb.mask(code)
    classes = known_classes(known)
    proposed = ""
    if definition_span(code, expected) is None:
        defs = fd.top_definitions(masked)
        if not defs:
            return None, "", "the candidate defines no function"
        used = defs[-1]
        if "::" in used or "::" in expected:
            return None, "", f"defines {used}, not {expected}"
        first = fd.first_param_type(masked, used)
        named = fd.classes_named(used, classes)
        if named and all(fd.prefix_ok(c, first, set(m["vt_classes"])) for c in named):
            proposed = used
        code = fd.rename_word(code, used, expected)
        masked = nb.mask(code)
    this = fd.class_of(expected)
    first = this or fd.first_param_type(masked, expected.split("::")[-1])
    for n, t in enumerate(sorted(fd.new_structs(masked))):
        named = fd.classes_named(t, classes - {t})
        if named and not all(fd.prefix_ok(c, first, set(m["vt_classes"])) for c in named):
            code = fd.rename_word(code, t, f"Unk{n}_{address:x}")
    masked = nb.mask(code)
    # an untyped store the original itself makes (it calls memset or memcpy) is not one the candidate adds
    had = " ".join(f"{i}(0);" for i in m.get("imports", ()) if FORBIDDEN["an untyped store"].match(i + "("))
    why = form_checks(had, code, known + "\n" + " ".join(m["known_names"] + [expected, fd.placeholder(address)]),
                      taken, expected, declared_parameter_types(known, expected)) \
        or declared_signature_changed(known, code, expected) \
        or include_problem(m["own"], "", code)
    if why:
        return None, proposed, why
    hits = sorted({h.kind for h in fakematch.scan_text(m["own"], code) if h.kind in STEERING})
    if hits:
        return None, proposed, f"has a steering form: {hits[0]}"
    return code, proposed, ""


FIRST_COLUMNS = ["address", "function", "size", "candidates", "best_grade", "kept", "file", "proposed_name"]


def first_texts(m: dict, code: str) -> list[tuple[str, str]]:
    """(path, text) to try for a first draft, in order: the end of the unit's existing file, a file of its own."""
    own = "\n".join(m["includes"]) + "\n\n" + code.strip() + "\n"
    out = []
    if m["existing"] and (ROOT / m["path"]).is_file():
        out.append((m["path"], read(m["path"]).rstrip("\n") + "\n\n" + code.strip() + "\n"))
    out.append((m["own"], own))
    return out


def asmdiff_names(text: str) -> str:
    """A stray-name line with its mangled symbol demangled, for a report."""
    symbol = text.split(" ", 1)[0]
    try:
        return text.replace(symbol, _state["asmdiff"].demangle([symbol], strip=False).get(symbol, symbol), 1)
    except Exception:           # no demangler at hand: the mangled name still says which
        return text


def judge_first(run: str, m: dict, index: int, cand: dict, known: str, bases: dict, names=None) -> dict:
    """One first-draft candidate: screened, then compiled at the end of the unit's file (when one exists and the
    file's other functions keep their code) or in a file of its own. The row carries the grade. `names` is
    tree_names(): with it a byte match whose named references (a vtable, a constructor) point elsewhere than
    the tree's is graded "wrong reference"."""
    row = {"custom_id": m["custom_id"], "pool": m["pool"], "address": m["address"], "function": m["name"],
           "path": "", "candidate": index, "kept": "no", "why": "", "change": cand["change"][:300], "grade": None,
           "proposed": ""}
    code, row["proposed"], why = screen_first(m, cand["code"], known, tree_types())
    if code is None:
        row["why"] = f"screen: {why}"
        return row
    address = int(m["address"], 16)
    errors = []
    for path, text in first_texts(m, code):
        got = compile_text(text, path, scratch(run, "cand", m["custom_id"], str(index), Path(path).stem),
                           model=True)
        if isinstance(got, str):
            errors.append(got)
            continue
        mine = next((f for f in got if f["address"] == address), None)
        if mine is None:
            errors.append("the object does not define the function")
            continue
        base = bases.get(path)
        if base:
            after = {f["address"]: f["digest"] for f in got if f["address"] != address}
            if any(after.get(a) != d for a, d in base.items()):
                errors.append("changes another function of the file")
                continue
        # a byte match that names another class's vtable or constructor is a wrong reference, not a match
        if mine["difference"] == "match" and mine.get("named") and names is not None:
            stray = stray_names(mine["named"], *names)
            if stray:
                mine = {**mine, "difference": "wrong reference", "stray": stray}
        row.update(path=path, code=code, grade=mine, why=fd.grade_text(mine),
                   kept="match" if mine["difference"] == "match" else "draft")
        if mine.get("stray"):
            row["why"] += "; " + asmdiff_names(mine["stray"][0])
        return row
    row["why"] = f"does not build: {errors[0]}" if errors else "does not build"
    return row


WRITTEN = "written.jsonl"     # the run's ledger of what a harvest wrote (WriteLedger)
HARVEST_LOCK = "harvest.lock"


class WriteLedger:
    """What the harvests of one first-draft run wrote: build/name_batch/<run>/written.jsonl, one JSON object a
    line, appended and flushed before the next step.

      {"event": "begin", "id": <uuid>, "address": "0x...", "path": <repository path>, "sha": <sha of the
       function's text>, "kept": "match" | "draft", "grade": <grade text>}     before the file is written
      {"event": "end", "id": <the begin's id>, "ok": true | false, "path": ..., "settled": "write" | "file"}
                                                                                 after it (or when settled)

    A harvest reads it before it judges anything (settle): a function whose last write closed, and whose file
    still holds it, is reported from here and not judged again. That is the only answer to "did a harvest of this
    run write this?" that does not depend on judging the candidate again: a candidate appended to a unit's file
    may build only beside that file, and judged again it no longer builds there (the file now defines it once
    already). A begin without its end (a harvest stopped between the two) is settled by looking at the file."""

    def __init__(self, path: Path, dry_run: bool = False, log=print):
        self.path = path
        self.dry_run = dry_run
        self.lines, self.torn = [], ""
        text = path.read_text(encoding="utf-8") if path.is_file() else ""
        self.unterminated = bool(text) and not text.endswith("\n")
        raw = [ln for ln in text.split("\n") if ln.strip()]
        for k, ln in enumerate(raw):
            try:
                self.lines.append(json.loads(ln))
            except ValueError:
                if k != len(raw) - 1:
                    raise ValueError(f"{path}: line {k + 1} is not JSON and is not the last line; a person decides")
                # the last line, cut short by a harvest stopped mid-write: the write it recorded is settled from
                # the file (a begin cut short: nothing was written after it; an end: its begin is still open)
                self.torn = ln
                log(f"match_batch: {path.name}: its last line was cut short and is ignored: {ln[:80]!r}")
        if self.torn and not dry_run:
            # kept beside the ledger for a person, and taken out of it so the next line starts a line of its own
            with path.with_name(path.name + ".torn").open("a", encoding="utf-8", newline="\n") as fh:
                fh.write(self.torn + "\n")
            write_atomic(path, "".join(ln + "\n" for ln in raw[:-1]))
            self.unterminated = False

    def _append(self, line: dict) -> None:
        self.lines.append(line)
        if self.dry_run:
            return
        with self.path.open("a", encoding="utf-8", newline="\n") as fh:
            if self.unterminated:         # a torn last line stays on its own line
                fh.write("\n")
                self.unterminated = False
            fh.write(json.dumps(line) + "\n")
            fh.flush()
            os.fsync(fh.fileno())

    def begin(self, address: str, path: str, code: str, kept: str, grade: str = "") -> str:
        import uuid
        key = uuid.uuid4().hex
        self._append({"event": "begin", "id": key, "address": address, "path": path, "sha": sha(code.strip()),
                      "kept": kept, "grade": grade, "time": time.strftime("%Y-%m-%dT%H:%M:%S")})
        return key

    def end(self, key: str, ok: bool, path: str = "", settled: str = "write") -> None:
        self._append({"event": "end", "id": key, "ok": bool(ok), "path": path, "settled": settled})

    def last_write(self, address: str) -> tuple[dict, dict | None] | None:
        """(the last begin line for the address, its end line or None)."""
        a = int(address, 16)
        begins = [ln for ln in self.lines if ln.get("event") == "begin" and int(ln["address"], 16) == a]
        if not begins:
            return None
        b = begins[-1]
        return b, next((ln for ln in self.lines if ln.get("event") == "end" and ln.get("id") == b["id"]), None)

    def written_matches(self) -> set[int]:
        """Addresses whose last write was a match that closed as written."""
        out = set()
        for ln in self.lines:
            if ln.get("event") == "begin" and ln.get("kept") == "match":
                got = self.last_write(ln["address"])
                if got and got[0]["id"] == ln["id"] and got[1] and got[1].get("ok"):
                    out.add(int(ln["address"], 16))
        return out

    def settle(self, m: dict, shas: set[str] | None = None) -> tuple[str, str, str] | None:
        """(kept, file, grade) when an earlier harvest of the run wrote this function and the file still holds it,
        else None (judge it). A begin without its end is closed here: written when the file holds the function
        (a match: its path defines it; a draft: the draft file exists), not written otherwise."""
        got = self.last_write(m["address"])
        if got is None:
            return None
        b, e = got
        path = (e or {}).get("path") or b["path"]
        if b["kept"] == "match":
            holds = (ROOT / path).is_file() and definition_span(read(path), m["name"]) is not None
        else:   # a draft is written when its file exists and drafts/INDEX.csv has its row
            import drafts
            holds = (ROOT / path).is_file() and any(int(r["address"], 16) == int(m["address"], 16)
                                                    for r in drafts.read_index())
        if e is None:
            self.end(b["id"], holds, path, settled="file")
        elif not e.get("ok"):
            return None
        if b["kept"] == "draft" and b.get("sha") not in (shas or ()):
            return None   # another text for a drafted function: judged again (file_first_draft keeps the draft)
        return (b["kept"], path, b.get("grade", "")) if holds else None


def tree_definitions(names: set[str], top: str = "src") -> dict[str, list[str]]:
    """{name: [repository paths under `top` that define it]} for the given function names, one pass over the
    tree's sources (a cheap substring test first, then name_batch's definition finder on the full name)."""
    out: dict[str, list[str]] = {}
    if not names or not (ROOT / top).is_dir():
        return out
    lasts = {n: n.split("::")[-1] for n in names}
    for p in sorted((ROOT / top).rglob("*")):
        if p.suffix not in (".cpp", ".h", ".hpp", ".inc") or not p.is_file():
            continue
        try:
            text = p.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
        except OSError:
            continue
        for n, last in lasts.items():
            if last in text and nb.find_definition(text, n) is not None:
                out.setdefault(n, []).append(p.relative_to(ROOT).as_posix())
    return out


def _tmp_name(path: Path) -> Path:
    return path.with_name(f".{path.name}.{os.getpid()}.harvest.tmp")


def write_atomic(path: Path, text: str) -> None:
    """Write a file by a rename, so that a harvest stopped mid-write leaves the old file or the new one whole (and
    a temporary file, which the next harvest removes: remove_leftovers)."""
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = _tmp_name(path)
    tmp.write_text(text, encoding="utf-8", newline="\n")
    os.replace(tmp, path)


def remove_leftovers(paths, log=print) -> list[Path]:
    """Removes the temporary files a harvest stopped mid-write left beside `paths` (write_atomic's names only).
    Run under the run's harvest lock, so no harvest of the run is writing one."""
    gone = []
    for p in {Path(p) for p in paths}:
        if not p.parent.is_dir():
            continue
        for tmp in p.parent.glob(f".{p.name}.*.harvest.tmp"):
            try:
                tmp.unlink()
            except OSError:
                continue
            gone.append(tmp)
            log(f"match_batch: removed {tmp.name}, left by a harvest stopped mid-write")
    return gone


def file_sha(path: Path) -> str:
    return sha(path.read_bytes().decode("utf-8", "replace")) if path.is_file() else ""


def harvest_first(args, d: Path, info: dict, by_id: dict) -> int:
    """harvest for the first-draft pool, one at a time per run (harvest.lock in the run's folder)."""
    from dread import runlock
    lock = runlock.RunLock(d, f"match_batch.py harvest --run {args.run}", wait=0, worktree=ROOT,
                           name=HARVEST_LOCK, export=False)
    try:
        lock.acquire()
    except runlock.Busy as e:
        print(f"match_batch: another harvest of {args.run} is running: {e}")
        return runlock.EXIT_BUSY
    try:
        return _harvest_first(args, d, info, by_id)
    finally:
        lock.release()


def _harvest_first(args, d: Path, info: dict, by_id: dict) -> int:
    """harvest for the first-draft pool: every candidate screened and compiled; per function the best kept, a
    match into src/, a compiling non-match into drafts/ through tools/drafts.py add (the best grade), nothing
    for a function none of whose candidates built. What an earlier harvest of the run wrote is read from the
    run's ledger (WriteLedger) and not judged again; a definition in src/ the ledger does not explain stops the
    function."""
    import drafts
    drafts.init(args.version)
    drafts._state["compile_timeout"] = _state.get("compile_timeout", limited.COMPILE_TIMEOUT)
    drafts._state["compile_memory"] = _state.get("compile_memory", limited.COMPILE_MEMORY)
    requests = {r["custom_id"]: r for r in nb.read_jsonl(d / "requests.jsonl")}
    rows, jobs, bases, knowns = [], [], {}, {}
    if not args.dry_run:
        # the ledger's own rewrite of a torn last line (WriteLedger) writes through write_atomic too
        remove_leftovers([d / "harvest.json", d / WRITTEN] + [ROOT / m[k] for m in info["items"]
                                                              for k in ("path", "own") if m.get(k)])
    ledger = WriteLedger(d / WRITTEN, dry_run=args.dry_run)
    # what an earlier harvest of the run wrote (custom_id -> (kept, file, grade)), and what stops a function
    settled: dict[str, tuple[str, str, str]] = {}
    stopped: dict[str, str] = {}
    for m in info["items"]:
        texts = candidates_of(by_id[m["custom_id"]])[0] if m["custom_id"] in by_id else []
        got = ledger.settle(m, {sha(c["code"].strip()) for c in texts})
        if got is not None:
            settled[m["custom_id"]] = got
    defined = tree_definitions({m["name"] for m in info["items"] if m["custom_id"] not in settled})
    for m in info["items"]:
        if m["custom_id"] in settled or not defined.get(m["name"]):
            continue
        # a match a harvest wrote before the run had a ledger: one of its candidates, where it would be written
        texts = candidates_of(by_id[m["custom_id"]])[0] if m["custom_id"] in by_id else []
        where = next((p for p in (filed_match(m, c["code"]) for c in texts) if p), "")
        if where:
            settled[m["custom_id"]] = ("match", where, "")
            if not args.dry_run:
                key = ledger.begin(m["address"], where, next(c["code"] for c in texts if filed_match(m, c["code"])),
                                   "match")
                ledger.end(key, True, where, settled="before the ledger")
            continue
        stopped[m["custom_id"]] = (f"stopped: {defined[m['name']][0]} defines {m['name']} and no line of the "
                                   f"run's {WRITTEN} explains it, nor is it one of the run's candidates written "
                                   "where a harvest writes one; a person decides")
    for m in info["items"]:
        cands, status = candidates_of(by_id[m["custom_id"]]) if m["custom_id"] in by_id else ([], "missing")
        if m["custom_id"] in settled or m["custom_id"] in stopped:
            why = (f"written by an earlier harvest of the run ({WRITTEN})" if m["custom_id"] in settled
                   else stopped[m["custom_id"]])
            rows.append({"custom_id": m["custom_id"], "pool": m["pool"], "address": m["address"],
                         "function": m["name"], "path": settled.get(m["custom_id"], ("", ""))[1], "candidate": "",
                         "kept": "no", "why": why, "change": "", "grade": None, "proposed": "",
                         "n_candidates": len(cands)})
            continue
        if not cands:
            rows.append({"custom_id": m["custom_id"], "pool": m["pool"], "address": m["address"],
                         "function": m["name"], "path": "", "candidate": "", "kept": "no", "why": status,
                         "change": "", "grade": None, "proposed": ""})
            continue
        if m["existing"] and m["path"] not in bases and (ROOT / m["path"]).is_file():
            found = compile_source(ROOT / m["path"], m["path"],
                                   scratch(args.run, "base", re.sub(r"\W+", "_", m["path"]) + ".o"))
            bases[m["path"]] = {} if isinstance(found, str) else {f["address"]: f["digest"] for f in found}
        content = requests[m["custom_id"]]["params"]["messages"][0]["content"]
        knowns[m["custom_id"]] = content[0]["text"] if len(content) > 1 else ""
        jobs += [(m, i, c) for i, c in enumerate(cands)]
    names = tree_names(args.version) if jobs else None
    if names is not None and not names[0]:
        print("match_batch: no objects of tools/check.py to read named references from: a match's vtables and "
              "constructors are not checked against the tree (run tools/check.py, then tools/name_check.py)")
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        rows += list(ex.map(lambda j: judge_first(args.run, j[0], j[1], j[2], knowns[j[0]["custom_id"]], bases,
                                                  names), jobs))
    rows.sort(key=lambda r: (r["custom_id"], str(r["candidate"])))
    table = []
    # each draft writes its own row (drafts.add, the index replaced whole each time), so an interrupted harvest
    # leaves the index consistent with the files it wrote, and a second harvest finds what the first filed
    drafted = {int(r["address"], 16): r for r in drafts.read_index()}
    counted = {"match": 0, "draft": 0, "nothing": 0}
    built = refused = failed = 0
    for m in info["items"]:
        mine = [r for r in rows if r["custom_id"] == m["custom_id"]]
        if m["custom_id"] in settled or m["custom_id"] in stopped:
            kept, where, grade = settled.get(m["custom_id"]) or ("nothing", stopped[m["custom_id"]], "")
            counted[kept] += 1
            table.append({"address": m["address"], "function": m["name"], "size": m["size"],
                          "candidates": mine[0].get("n_candidates", 0) if mine else 0, "best_grade": grade,
                          "kept": kept, "file": where, "proposed_name": ""})
            continue
        ok = [r for r in mine if r["grade"] is not None]
        refused += sum(r["why"].startswith("screen:") for r in mine)
        failed += sum(r["why"].startswith("does not build") for r in mine)
        built += len(ok)
        # among candidates of one grade (several may match) the most readable, not the first
        best = min(ok, key=lambda r: (fd.grade_key(r["grade"]), fd.readability(nb.mask(r["code"])))) if ok else None
        kept, where = "nothing", ""
        address = int(m["address"], 16)
        if best is not None and best["kept"] == "match":
            kept, where = "match", best["path"]
            if not args.dry_run:
                # a match an earlier harvest of the run wrote is recognised, not written twice
                where = filed_match(m, best["code"]) or write_first_match(args.run, m, best, ledger)
                kept = "match" if where else "draft"
        if best is not None and kept != "match":
            kept = "draft"
            if args.dry_run:
                if address in drafted:
                    kept, where = "nothing", "has a draft already"
                else:
                    where = f"drafts/{drafts.unit_folder(address)}/{fd.placeholder(address)}.cpp"
            else:
                kept, where = file_first_draft(args.run, m, best, drafted.get(address), ledger)
                if kept == "draft":
                    drafted[address] = {"address": m["address"], "file": where}
        counted[kept] += 1
        table.append({"address": m["address"], "function": m["name"], "size": m["size"],
                      "candidates": len(mine) if any(r["candidate"] != "" for r in mine) else 0,
                      "best_grade": fd.grade_text(best["grade"]) if best else "",
                      "kept": kept, "file": where, "proposed_name": best["proposed"] if best else ""})
    for r in rows:
        for extra in ("code", "grade", "proposed", "n_candidates"):
            r.pop(extra, None)
    # the matches the ledger says a harvest of the run wrote and that are still in the tree are in the table
    # (settled above, or written in this pass); a summary never holds fewer
    still = {int(t["address"], 16) for t in table if t["kept"] == "match"}
    lost = sorted(a for a in ledger.written_matches() - still
                  if a in {int(m["address"], 16) for m in info["items"]})
    with (d / "harvest.csv").open("w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, fieldnames=HARVEST_COLUMNS, lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    with (d / "first_draft.csv").open("w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, fieldnames=FIRST_COLUMNS, lineterminator="\n")
        w.writeheader()
        w.writerows(table)
    cost = nb.run_cost(args.run)
    n = len(info["items"])
    band = info.get("band", "")
    summary = {"pool": "first-draft", "band": band, "functions": n, "matched": counted["match"],
               "drafts": counted["draft"], "nothing": counted["nothing"], "candidates": len(jobs),
               "built": built, "refused": refused, "did_not_build": failed, "dollars": round(cost, 4),
               "dry_run": bool(args.dry_run), "harvested": time.strftime("%Y-%m-%dT%H:%M:%S"),
               "from_ledger": len(settled), "stopped": len(stopped),
               "written_matches": len(ledger.written_matches()), "written_then_removed": [f"{a:#x}" for a in lost]}
    trunc = truncation(list(by_id.values()))
    summary.update({k: trunc[k] for k in ("cut_off", "cut_off_output_tokens", "cut_off_output_share")})
    write_atomic(d / "harvest.json", json.dumps(summary, indent=1) + "\n")
    for cid, why in stopped.items():
        print(f"match_batch: {cid}: {why}")
    if lost:
        print(f"match_batch: {len(lost)} match(es) the ledger says a harvest of this run wrote are no longer in "
              f"their files and were judged again: {', '.join(f'{a:#x}' for a in lost)}")
    print(f"{args.run}: {n} functions, {len(jobs)} candidates ({built} built, {failed} did not build, {refused} "
          f"refused by the reading screen); {counted['match']} matched, {counted['draft']} drafts, "
          f"{counted['nothing']} nothing; ${cost:.2f}" + (" (dry run: nothing written)" if args.dry_run else ""))
    print(f"  cut off by max_tokens: {truncation_line(trunc)}")
    if band:
        print(f"  band {band}: {fd.per_dollar(counted['match'], cost)}")
    print(f"  {'function':40} {'size':>5} {'cands':>5}  {'best grade':28} kept")
    for t in table:
        print(f"  {t['function'][:40]:40} {t['size']:>5} {t['candidates']:>5}  {t['best_grade'][:28]:28} {t['kept']}")
    print(f"  tables: {d / 'first_draft.csv'}, {d / 'harvest.csv'}")
    if counted["match"] and not args.dry_run:
        print("  run tools/check.py --update before committing the new src/ code")
    return 0


def filed_match(m: dict, code: str) -> str:
    """Where an earlier harvest of the run wrote this matched first draft, or '': the end of the unit's file holds
    the text and defines the function, or its own file is the very text this harvest would write."""
    for path, text in first_texts(m, code):
        if not (ROOT / path).is_file():
            continue
        now = read(path)
        if definition_span(now, m["name"]) is None:
            continue
        if now == text or (path == m["path"] and m["existing"] and code.strip() in now):
            return path
    return ""


def file_first_draft(run: str, m: dict, best: dict, row: dict | None,
                     ledger: WriteLedger | None = None) -> tuple[str, str]:
    """(kept, where) for a first draft that did not match: filed through tools/drafts.py add, which writes its
    index row at once. What an earlier harvest filed is recognised by address and text: a row whose file holds
    this text is kept as it is; a draft file without a row (a harvest stopped between the two) gets its row. Any
    other draft of the function stays, and this one is not filed."""
    import drafts
    address = int(m["address"], 16)
    src = scratch(run, "draft", m["custom_id"], Path(m["own"]).name)
    src.parent.mkdir(parents=True, exist_ok=True)
    text = first_texts({**m, "existing": False}, best["code"])[-1][1]
    src.write_text(text, encoding="utf-8", newline="\n")
    dst = ROOT / "drafts" / drafts.unit_folder(address) / f"{fd.placeholder(address)}.cpp"
    filed = drafts.rehome(text, src.parent, dst.parent)

    def holds(path: Path) -> bool:
        return path.is_file() and path.read_text(encoding="utf-8").replace("\r\n", "\n") == filed
    if row is not None:
        return ("draft", row["file"]) if holds(ROOT / row["file"]) else ("nothing", "has a draft already")
    rel = dst.relative_to(ROOT).as_posix()
    key = ledger.begin(m["address"], rel, best["code"], "draft", fd.grade_text(best["grade"])) if ledger else None
    try:
        filed_at = drafts.add(src, address, run, f"first draft: {best['change'][:120]}", replace=holds(dst))["file"]
    except SystemExit as e:           # another draft file of the function, without a row
        if key:
            ledger.end(key, False, rel)
        return "nothing", str(e)
    if key:
        ledger.end(key, True, filed_at)
    return "draft", filed_at


def write_first_match(run: str, m: dict, best: dict, ledger: WriteLedger | None = None) -> str:
    """Write a matched first draft where it was graded, after compiling it again against that file as it is now
    (an earlier match of this harvest may have added to it); '' when it no longer matches there, or when its
    own file has appeared meanwhile (never overwritten). The write is a rename, between a begin and an end line
    of the run's ledger. The unit's file is hashed when its text is read and again just before the replace; when
    it changed meanwhile, it is read and compiled again (twice at most, then not written)."""
    address = int(m["address"], 16)
    appending = best["path"] == m["path"] and m["existing"]
    for _ in range(2):
        if not appending and (ROOT / best["path"]).is_file():
            return ""                       # its own file appeared: never overwritten
        path, text = first_texts({**m, "existing": appending}, best["code"])[0]
        before = file_sha(ROOT / path)
        if appending and text != read(path).rstrip("\n") + "\n\n" + best["code"].strip() + "\n":
            continue                        # changed between the read and the hash
        base = {}
        if appending:
            found = compile_source(ROOT / path, path, scratch(run, "write", m["custom_id"], "base.o"))
            if isinstance(found, str):
                return ""
            base = {f["address"]: f["digest"] for f in found}
        got = compile_text(text, path, scratch(run, "write", m["custom_id"]), model=True)
        if isinstance(got, str):
            return ""
        mine = next((f for f in got if f["address"] == address), None)
        after = {f["address"]: f["digest"] for f in got if f["address"] != address}
        if mine is None or mine["difference"] != "match" or any(after.get(a) != dg for a, dg in base.items()):
            return ""
        if file_sha(ROOT / path) != before:
            print(f"match_batch: {path} changed while {m['name']} was compiled against it; read again")
            continue
        key = ledger.begin(m["address"], path, best["code"], "match", fd.grade_text(mine)) if ledger else None
        write_atomic(ROOT / path, text)
        if key:
            ledger.end(key, True, path)
        return path
    return ""


# ---------------------------------------------------------------------------------------------------- commands


RUN_PREFIXES = {"clean": ("match-",), "near": ("match-",), "first-draft": ("match-", "fd-")}


def check_run_name(run: str, pool: str) -> None:
    """A run's name starts with its pool's prefix, so the runs of tools/name_batch.py's own kinds, which share
    build/name_batch/, cannot be taken for it: match-<something>, or fd-<something> for a first-draft run."""
    allowed = RUN_PREFIXES[pool]
    if not run.startswith(allowed):
        raise SystemExit(f"match_batch: run name {run!r}: a {pool} run is named "
                         + " or ".join(f"{p}<something>" for p in allowed))


def pool_of(kind: str) -> str:
    return next((p for p, k in KIND.items() if k == kind), "clean")


def cmd_build(args, client=None, listing_source=None) -> int:
    check_run_name(args.run, args.pool)
    init(args.version)
    skip = set() if args.again else asked_before(args.pool, exclude=args.run)
    if args.pool == "first-draft":
        return build_first(args, skip, client, listing_source)
    if args.band:
        raise SystemExit("match_batch: --band is for the first-draft pool")
    if args.pool == "clean":
        pool = clean_candidates(args.run, args.jobs, args.max_size, skip)
    else:
        pool = near_candidates(args.min_similarity, args.max_size, skip)
    if args.only:
        wanted = {int(a, 16) for a in args.only.split(",")}
        pool = [i for i in pool if int(i["address"], 16) in wanted]
    chosen = take(pool, args.limit, args.spread)
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        ctxs = list(ex.map(lambda i: context(i, args.run), chosen))
    entries = [(i, c) for i, c in zip(chosen, ctxs) if c is not None]
    if not entries:
        print(f"match_batch: nothing to ask about in pool {args.pool} ({len(pool)} candidates, {len(skip)} asked before)")
        return 1
    requests, meta = build_requests(entries, args.k, args.model, args.effort,
                                    max_tokens=getattr(args, "max_tokens", None))
    info = nb.write_run(args.run, KIND[args.pool], requests, meta,
                        {"ttl": "5m", "effort": args.effort, "model": args.model, "k": args.k,
                         "version": args.version, "pool_size": len(pool)}, client, args.dry_run, OUTPUT_SHARE)
    report_build(args, info, requests, len(pool), len(chosen) - len(entries))
    return 0


def report_build(args, info: dict, requests: list[dict], pool: int, unaskable: int) -> None:
    est = info["estimate"]
    share = fd.cache_share(requests)
    print(f"{args.run}: {est['requests']} requests of pool {args.pool} ({pool} in the pool, "
          f"{unaskable} chosen but not askable), model {args.model}, K={args.k}; "
          f"~{est['input_tokens']:,} input tokens ({'counted' if info['counted_tokens'] else 'estimated'}); "
          f"batch cost worst ${est['worst_dollars']:.2f}, likely ${est['likely_dollars']:.2f}")
    print(f"  {effort_note(requests)}")
    print(f"  a cache could serve {share['share']:.0%} of the input (shared prefixes, by characters; the "
          f"earlier match runs got about 20%)")
    shared_units = fd.shared_units(info["items"]) if args.pool == "first-draft" else None
    if shared_units:
        print(f"  {shared_units['shared']} of {shared_units['requests']} requests share their unit's block with "
              f"another request of this batch ({shared_units['units']} such units, the largest "
              f"{shared_units['largest']})")
    caps = sorted(r["params"]["max_tokens"] for r in requests)
    print(f"  output caps {caps[0]:,} to {caps[-1]:,} tokens")
    print(f"  requests: {nb.run_dir(args.run) / 'requests.jsonl'}")


def build_first(args, skip: set[int], client=None, listing_source=None) -> int:
    first_setup(args.version, listing_source)
    chosen, never = first_pool(args, skip)
    if args.only:
        wanted = {int(a, 16) for a in args.only.split(",")}
        chosen = [i for i in chosen if int(i["address"], 16) in wanted]
    entries = [(i, c) for i in chosen if (c := first_context(i, args.version)) is not None]
    if not entries:
        print(f"match_batch: nothing to ask about in pool first-draft ({never} never attempted, {len(skip)} asked "
              f"before, none passing the filters)")
        return 1
    ttl = getattr(args, "ttl", None) or FIRST_TTL
    requests, meta = build_first_requests(entries, args.k, args.model, args.effort, max_tokens=args.max_tokens,
                                          ttl=ttl)
    band = fd.band_label(fd.parse_band(args.band)) if args.band else ""
    info = nb.write_run(args.run, KIND[args.pool], requests, meta,
                        {"ttl": ttl, "effort": args.effort, "model": args.model, "k": args.k,
                         "version": args.version, "pool_size": never, "band": band,
                         "filters": {"band": band, "ready": args.ready, "no_local_static": args.no_local_static,
                                     "subsystem": args.subsystem, "unit": args.unit, "per_unit": args.per_unit,
                                     "limit": args.limit}}, client, args.dry_run, OUTPUT_SHARE)
    report_build(args, info, requests, never, len(chosen) - len(entries))
    return 0


def effort_note(requests: list[dict]) -> str:
    """What the estimate assumed of the requests' effort (OUTPUT_SHARE), in one clause."""
    efforts = sorted({r["params"].get("output_config", {}).get("effort", "") for r in requests})
    shares = ", ".join(f"{e} {OUTPUT_SHARE[e]:.0%}" if e in OUTPUT_SHARE else f"{e or 'none'} unmeasured, 100%"
                       for e in efforts)
    return (f"effort {', '.join(e or 'none' for e in efforts)}: worst case at every request's whole output cap (the "
            f"only bound at any effort), likely at the cap's share earlier runs used ({shares})")


def my_spend(exclude: str = "", kind: str = "match") -> tuple[float, float]:
    """(spent, pending worst case) of the match runs, or of one pool's runs when `kind` is its ledger kind."""
    return nb.committed_spend(exclude=exclude, kinds=kind)


def cmd_submit(args, client=None, lock=None) -> int:
    check_run_name(args.run, "first-draft")      # any pool's prefix; the run's own pool is checked below
    d = nb.run_dir(args.run)
    if not (d / "requests.jsonl").exists():
        print(f"match_batch: no requests for {args.run}; run build first")
        return 1
    info = json.loads((d / "meta.json").read_text(encoding="utf-8"))
    pool = pool_of(info.get("kind", ""))
    check_run_name(args.run, pool)
    if info.get("kind") == KIND["first-draft"] and info.get("band"):
        ok, why = fd.band_gate(nb.STATE, info["band"], args.min_band_rate, exclude=args.run)
        if not ok and not args.force_band:
            print(f"match_batch: REFUSED: {why}. Another batch of this band waits for --force-band. "
                  "Nothing was sent.")
            return 2
        print(f"match_batch: {why}" + ("; sent anyway (--force-band)" if not ok else ""))
    requests = nb.read_jsonl(d / "requests.jsonl")
    est = nb.estimate(requests, info.get("counted_tokens") or None, info.get("ttl", "5m"), OUTPUT_SHARE)
    print(f"match_batch: {est['requests']} requests: worst case ${est['worst_dollars']:.2f}, likely "
          f"${est['likely_dollars']:.2f}; {effort_note(requests)}")
    # name_batch checks, under its submit lock, the overall budget and the pool's own cap (nb.KIND_CAPS: what
    # another pool's runs spent does not count against this one), the same whichever tool submits the run
    return nb.cmd_submit(argparse.Namespace(run=args.run, budget=args.budget, cap=getattr(args, "cap", None)),
                         client=client, lock=lock)


def cmd_fetch(args, client=None) -> int:
    d = nb.run_dir(args.run)
    bid = nb.batch_id(args.run)
    info = json.loads((d / "meta.json").read_text(encoding="utf-8"))
    client = client or nb.make_client()
    b = client.messages.batches.retrieve(bid)
    if b.processing_status != "ended":
        print(f"{args.run}: {bid} is {b.processing_status}; fetch once it has ended")
        return 1
    raw = [nb.as_dict(r) for r in client.messages.batches.results(bid)]
    with (d / "results.jsonl").open("w", encoding="utf-8", newline="\n") as fh:
        for r in raw:
            fh.write(json.dumps(r, sort_keys=True) + "\n")
    total = {"input": 0, "write": 0, "read": 0, "output": 0, "write_1h": 0}
    cost, good, succeeded, ncand, cut, cut_cost = 0.0, 0, 0, 0, 0, 0.0
    statuses: dict[str, int] = {}
    for r in raw:
        if stop_reason(r) == "max_tokens":       # an answer cut off is lost whole: what it cost bought nothing
            cut += 1
            cut_cost += nb.dollars(nb.usage_of(r))
        cands, status = candidates_of(r)
        statuses[status] = statuses.get(status, 0) + 1
        good += bool(cands)
        ncand += len(cands)
        if (r.get("result") or {}).get("type") == "succeeded":
            succeeded += 1
            u = nb.usage_of(r)
            for key in total:
                total[key] += u[key]
            cost += nb.dollars(u)
    nb.append_ledger({"run": args.run, "kind": info["kind"], "batch_id": bid,
                      "fetched": time.strftime("%Y-%m-%dT%H:%M:%S"), "requests": len(info["items"]),
                      "succeeded": succeeded, "verdicts": good, "input_tokens": total["input"],
                      "cache_write_tokens": total["write"], "cache_read_tokens": total["read"],
                      "output_tokens": total["output"], "cache_reads_happened": "yes" if total["read"] else "no",
                      "dollars": f"{cost:.4f}"})
    print(f"{args.run}: {len(raw)} results, {good} with candidates ({ncand} candidates); "
          + ", ".join(f"{s} {n}" for s, n in sorted(statuses.items())))
    share = fd.usage_share(total["input"], total["write"], total["read"])
    print(f"  tokens: input {total['input']:,}, cache write {total['write']:,} ({total['write_1h']:,} of them at "
          f"the 1-hour rate), cache read {total['read']:,} ({share:.0%} of the input from the cache), output "
          f"{total['output']:,}; ${cost:.2f}")
    trunc = truncation(raw)
    print(f"  cut off by max_tokens: {truncation_line(trunc)}; ${cut_cost:.2f} lost to them")
    (d / "fetch.json").write_text(json.dumps({**trunc, "cached_share": round(share, 4),
                                              "cut_off_dollars": round(cut_cost, 4), "dollars": round(cost, 4),
                                              "cache_write_1h_tokens": total["write_1h"],
                                              "with_candidates": good, "candidates": ncand}, indent=1) + "\n",
                                  encoding="utf-8")
    return 0


def stop_reason(result: dict) -> str:
    r = result.get("result") or {}
    return (r.get("message") or {}).get("stop_reason", "") if r.get("type") == "succeeded" else ""


def truncation(results: list[dict]) -> dict:
    """The requests of a run whose answer the output cap cut off (stop reason `max_tokens`): their number, the
    output tokens they spent, the run's output tokens and the share of them the cut-off requests spent."""
    cut, cut_out, out = 0, 0, 0
    for r in results:
        tokens = nb.usage_of(r)["output"]
        out += tokens
        if stop_reason(r) == "max_tokens":
            cut += 1
            cut_out += tokens
    return {"requests": len(results), "cut_off": cut, "cut_off_output_tokens": cut_out, "output_tokens": out,
            "cut_off_output_share": round(cut_out / out, 4) if out else 0.0}


def truncation_line(t: dict) -> str:
    return (f"{t['cut_off']} of {t['requests']} requests stopped at max_tokens, "
            f"{t['cut_off_output_tokens']:,} of the run's {t['output_tokens']:,} output tokens "
            f"({t['cut_off_output_share']:.0%})")


def tree_types() -> set[str]:
    """Every type name the tracked sources define (src/, include/, drafts/): a candidate's new type needs another."""
    if "types" not in _state:
        out = subprocess.run(["git", "grep", "-h", "-o", "-E", r"\b(struct|class|union)\s+[A-Za-z_]\w*", "--", "src",
                              "include", "drafts"], cwd=ROOT, capture_output=True, text=True, encoding="utf-8",
                             errors="replace").stdout
        _state["types"] = {ln.split()[-1] for ln in out.splitlines() if ln.strip()}
    return _state["types"]


def judge(run: str, m: dict, index: int, cand: dict, base_text: str, base: list[dict] | str, known: str) -> dict:
    """One candidate's row of harvest.csv; a kept one's new file text is in row['text']."""
    row = {"custom_id": m["custom_id"], "pool": m["pool"], "address": m["address"], "function": m["name"],
           "path": m["path"], "candidate": index, "kept": "no", "why": "", "change": cand["change"][:300]}
    if isinstance(base, str):
        row["why"] = f"the file does not build as it is: {base}"
        return row
    new_text, why = screen(m["path"], base_text, m["name"], cand["code"], m["pool"], known, tree_types())
    if new_text is None:
        row["why"] = why
        return row
    got = compile_text(new_text, m["path"], scratch(run, "cand", m["custom_id"], str(index)), model=True)
    if isinstance(got, str):
        row["why"] = f"does not build: {got}"
        return row
    address = int(m["address"], 16)
    mine = next((f for f in got if f["address"] == address), None)
    if mine is None:
        row["why"] = "the object no longer defines the function"
    elif mine["difference"] != "match":
        row["why"] = f"{mine['difference']}, {mine['similarity']}% ({mine['differing']} differing instructions)"
    else:
        before = {f["address"]: f["digest"] for f in base if f["address"] != address}
        after = {f["address"]: f["digest"] for f in got if f["address"] != address}
        changed = sorted(a for a in before if after.get(a) != before[a])
        if changed:
            row["why"] = f"changes another function of the file: {changed[0]:#x}"
        else:
            row["kept"], row["why"], row["text"] = "yes", "matches" if m["pool"] == "near" else \
                "still matches, no steering form", new_text
    return row


def cmd_harvest(args) -> int:
    init(args.version)
    d = nb.run_dir(args.run)
    info = json.loads((d / "meta.json").read_text(encoding="utf-8"))
    by_id = {r["custom_id"]: r for r in nb.read_jsonl(d / "results.jsonl")}
    if info["kind"] == KIND["first-draft"]:
        return harvest_first(args, d, info, by_id)
    jobs = []
    bases: dict[str, tuple[str, list[dict] | str, str]] = {}
    rows = []
    for m in info["items"]:
        cands, status = candidates_of(by_id[m["custom_id"]]) if m["custom_id"] in by_id else ([], "missing")
        blank = {"custom_id": m["custom_id"], "pool": m["pool"], "address": m["address"], "function": m["name"],
                 "path": m["path"], "candidate": "", "kept": "no", "change": ""}
        if not cands:
            rows.append({**blank, "why": status})
            continue
        text = read(m["path"]) if (ROOT / m["path"]).is_file() else ""
        if sha(text) != m["sha"]:
            rows.append({**blank, "why": "the file changed since the request was built"})
            continue
        if m["path"] not in bases:
            base = compile_source(ROOT / m["path"], m["path"],
                                  scratch(args.run, "base", re.sub(r"\W+", "_", m["path"]) + ".h.o"))
            known = text + "\n".join(t for _, t in headers_for(m["path"], text)[0])
            bases[m["path"]] = (text, base, known)
        jobs += [(m, i, c) for i, c in enumerate(cands)]
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        rows += list(ex.map(lambda j: judge(args.run, j[0], j[1], j[2], *bases[j[0]["path"]]), jobs))
    rows.sort(key=lambda r: (r["custom_id"], str(r["candidate"])))
    kept_dir = d / "kept"
    kept_dir.mkdir(exist_ok=True)
    kept: dict[str, dict] = {}
    for r in rows:
        if r["kept"] == "yes" and r["custom_id"] not in kept:
            kept[r["custom_id"]] = r
            (kept_dir / f"{r['custom_id']}.cpp").write_text(r["text"], encoding="utf-8", newline="\n")
        r.pop("text", None)
    with (d / "harvest.csv").open("w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, fieldnames=HARVEST_COLUMNS, lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    n = len(info["items"])
    cost = nb.run_cost(args.run)
    why: dict[str, int] = {}
    for r in rows:
        if r["kept"] != "yes":
            key = re.sub(r"[:,].*", "", r["why"])
            why[key] = why.get(key, 0) + 1
    print(f"{args.run}: {n} functions, {len(jobs)} candidates, {len(kept)} functions kept "
          f"({len(kept) / n:.0%}); ${cost:.2f}" + (f", ${cost / len(kept):.2f} per kept function" if kept else ""))
    print(f"  cut off by max_tokens: {truncation_line(truncation(list(by_id.values())))}")
    for key, count in sorted(why.items(), key=lambda kv: -kv[1]):
        print(f"  {count:4}  {key}")
    for cid, r in kept.items():
        print(f"  kept  {cid}  {r['path']}  candidate {r['candidate']}: {r['change'][:110]}")
    print(f"  table: {d / 'harvest.csv'}")
    return 0


def cmd_apply(args) -> int:
    """Write each kept candidate into its file, after checking it again against the file as it is now (an
    earlier apply may have changed another function of it)."""
    init(args.version)
    d = nb.run_dir(args.run)
    info = json.loads((d / "meta.json").read_text(encoding="utf-8"))
    if info["kind"] == KIND["first-draft"]:
        print("match_batch: a first-draft run's harvest writes its matches and drafts itself; nothing to apply")
        return 1
    by_id = {r["custom_id"]: r for r in nb.read_jsonl(d / "results.jsonl")}
    with (d / "harvest.csv").open(newline="", encoding="utf-8") as fh:
        kept = {}
        for r in csv.DictReader(fh):
            if r["kept"] == "yes":
                kept.setdefault(r["custom_id"], int(r["candidate"]))
    only = set(args.only.split(",")) if args.only else None
    done = 0
    for m in info["items"]:
        cid = m["custom_id"]
        if cid not in kept or (only is not None and cid not in only):
            continue
        cand = candidates_of(by_id[cid])[0][kept[cid]]
        text = read(m["path"])
        base = compile_source(ROOT / m["path"], m["path"], scratch(args.run, "apply", cid, "base.o"))
        known = text + "\n".join(t for _, t in headers_for(m["path"], text)[0])
        row = judge(args.run + "", m, kept[cid], cand, text, base, known)
        if row["kept"] != "yes":
            print(f"held   {cid}  {m['path']}: {row['why']}")
            continue
        (ROOT / m["path"]).write_text(row["text"], encoding="utf-8", newline="\n")
        done += 1
        print(f"wrote  {cid}  {m['path']}  ({m['name']})")
    print(f"match_batch: {done} file(s) written" + ("; move matched drafts with tools/drafts.py promote --write"
                                                   if info["kind"] == KIND["near"] and done else ""))
    return 0


def cmd_cost(args) -> int:
    rows = [r for r in nb.ledger_rows() if r["kind"].startswith("match")]
    for r in rows:
        share = fd.usage_share(int(r["input_tokens"] or 0), int(r["cache_write_tokens"] or 0),
                               int(r["cache_read_tokens"] or 0))
        fetched = nb.run_dir(r["run"]) / "fetch.json"
        t = json.loads(fetched.read_text(encoding="utf-8")) if fetched.is_file() else {}
        cut = (f"  {t['cut_off']:>3} cut off ({t['cut_off_output_share']:.0%} of output)"
               if "cut_off_output_share" in t else "")
        print(f"  {r['run']:16} {r['kind']:12} {r['requests']:>4} requests  {r['verdicts']:>4} with candidates  "
              f"{share:4.0%} cached  ${float(r['dollars']):.2f}{cut}")
    mine = sum(float(r["dollars"]) for r in rows)
    spent, pending = nb.committed_spend()
    print(f"match runs: ${mine:.2f} (pending worst case ${my_spend()[1]:.2f}); whole ledger ${spent:.2f}, all "
          f"pending ${pending:.2f}")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", default="2.1.0", help="the dump's version (build, harvest, apply)")
    ap.add_argument("--compile-timeout", type=float, default=limited.COMPILE_TIMEOUT,
                    help="seconds one compile of the tree's own files may take before its process tree is killed "
                         f"and the text counts as not building (default {limited.COMPILE_TIMEOUT:g}; "
                         "tools/dread/limited.py)")
    ap.add_argument("--model-compile-timeout", type=float, default=limited.MODEL_COMPILE_TIMEOUT,
                    help="the same for a text made with a model's answer "
                         f"(default {limited.MODEL_COMPILE_TIMEOUT:g}; tools/dread/limited.py)")
    ap.add_argument("--compile-memory", type=int, default=limited.COMPILE_MEMORY, metavar="MIB",
                    help="MiB each process of one compile may take before the text counts as not building "
                         f"(default {limited.COMPILE_MEMORY}; 0: no limit; tools/dread/limited.py)")
    sub = ap.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("build", help="choose functions of a pool and write their requests")
    b.add_argument("--run", required=True)
    b.add_argument("--pool", required=True, choices=sorted(KIND))
    b.add_argument("--limit", type=int, default=30, help="how many functions (0: the whole pool)")
    b.add_argument("--spread", action="store_true", help="take them at even steps through the pool, not from its start")
    b.add_argument("--k", type=int, default=K, help="candidates asked for per function")
    b.add_argument("--model", default=MODEL)
    b.add_argument("--effort", default=EFFORT, choices=["low", "medium", "high", "xhigh", "max"])
    b.add_argument("--max-size", type=int, default=2000, help="largest function, in bytes of code")
    b.add_argument("--min-similarity", type=float, help="near: any draft at least this close, not only registers-only")
    b.add_argument("--only", help="comma-separated addresses: only these functions of the pool")
    b.add_argument("--again", action="store_true", help="also functions an earlier run asked about")
    b.add_argument("--jobs", type=int, default=8)
    b.add_argument("--dry-run", action="store_true", help="no token count through the API (no key needed)")
    b.add_argument("--band", help="first-draft: a size band LOW-HIGH in bytes of code, recorded for the stop rule")
    b.add_argument("--subsystem", help="first-draft: only this subsystem (and its sub-subsystems)")
    b.add_argument("--unit", help="first-draft: only this unit of data/tu_map.csv (its index or a class it names)")
    b.add_argument("--ready", action="store_true", help="first-draft: only functions whose callees are all done "
                   "(tools/hubs.py --ready; needs the Ghidra export)")
    b.add_argument("--no-local-static", action="store_true",
                   help="first-draft: leave out functions that take an inline local static's guard")
    b.add_argument("--per-unit", type=int, default=fd.DEFAULT_PER_UNIT,
                   help="first-draft: functions taken from one unit together, so they share a cached block (1: plain "
                        "smallest first)")
    b.add_argument("--whole-units", action="store_true",
                   help="first-draft: cut the batch on unit boundaries, the units with the most functions first, "
                        "so every request of a unit shares its cached block inside this batch (--per-unit is "
                        "not used)")
    b.add_argument("--ttl", choices=["5m", "1h"], help="first-draft: the cache lifetime of the shared prefixes "
                   f"(default {FIRST_TTL}: a batch's requests start minutes apart; a 1-hour write costs 2x input, "
                   "a 5-minute one 1.25x)")
    b.add_argument("--max-tokens", type=int, help="one output cap for every request instead of one sized from the "
                   "function")
    s = sub.add_parser("submit", help="create the batch")
    s.add_argument("--run", required=True)
    s.add_argument("--budget", type=float, default=nb.DEFAULT_BUDGET, help="the shared ledger's budget")
    s.add_argument("--cap", type=float, help="dollars for the runs of this run's pool together (default: "
                   + ", ".join(f"{p} {c:.0f}" for p, c in POOL_CAP.items()) + ")")
    s.add_argument("--min-band-rate", type=float, default=fd.DEFAULT_BAND_RATE,
                   help="first-draft: refuse a band whose last harvest matched under this share of its functions")
    s.add_argument("--force-band", action="store_true", help="first-draft: send a batch of a band the stop rule closed")
    for name, text in (("status", "processing status"), ("fetch", "results and the ledger row")):
        p = sub.add_parser(name, help=text)
        p.add_argument("--run", required=True)
    h = sub.add_parser("harvest", help="compile every candidate and write harvest.csv")
    h.add_argument("--run", required=True)
    h.add_argument("--jobs", type=int, default=8)
    h.add_argument("--dry-run", action="store_true", help="first-draft: grade and report, write nothing to src/ "
                   "or drafts/")
    a = sub.add_parser("apply", help="write the kept candidates into their files")
    a.add_argument("--run", required=True)
    a.add_argument("--only", help="comma-separated custom ids")
    sub.add_parser("cost", help="the match runs in the ledger")
    args = ap.parse_args(argv)
    _state["compile_timeout"] = args.compile_timeout
    _state["model_compile_timeout"] = args.model_compile_timeout
    _state["compile_memory"] = args.compile_memory
    return {"build": cmd_build, "submit": cmd_submit, "status": nb.cmd_status, "fetch": cmd_fetch,
            "harvest": cmd_harvest, "apply": cmd_apply, "cost": cmd_cost}[args.cmd](args)


if __name__ == "__main__":
    sys.exit(main())
