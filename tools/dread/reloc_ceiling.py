"""The ceiling on unchecked relocations, data/reloc_ceiling.csv: a ratchet so the count can only fall.

tools/check.py compares every relocation target of a matching function with the original's (asmdiff.check_relocs),
except those it cannot: a symbol that resolves to no original address (`unresolved`), a section-relative reference
other than a string literal or constant (`section`, `string`), a conditional branch, a GOT slot it cannot pair.
Those are counted as unchecked, never as a mismatch, so a matched function could name a wrong callee or global
there (review of 2026-12-01, V1). This file holds the most of each kind a scope may have:

  scope  a function's address (0x71...): the matching hand-written definitions of that function; or
         `generated:0x71...`: a function a generated source defines (src/reflection/, src/clones/, ...), one row
         per function since the second review (2026-12-08, R2-2), so a rise in one generated function cannot hide
         behind a fall in another. A function with no row has a ceiling of 0. The pooled row `generated` (every
         generated source together, per kind) is the older form: while the file holds it, the generated counts
         are judged against it as one total, and the first `check.py --update` whose totals fit under it replaces
         it with the per-function rows (split_pool).
  kind   the unchecked kind: unresolved, section, string, condbr19, tstbr14, got-unpaired, got-unknown, other
  count  the ceiling
  reason who raised the row, when, the classes of its references and why (raise_reason); empty for the rows
         written before reasons were recorded and for the rows --update writes when it lowers or splits

check.py fails when a scope's count of a kind rises above its ceiling (an `UNCHECKED` line names the function and
the targets that do not resolve), and `check.py --update` lowers each ceiling to the count when it falls, and drops
rows that fall to 0. It never raises one: `--update --raise-reloc-ceiling <scope>[,...] --reloc-class <class>[,...]
--raise-why <text>` does, for the scopes named, and only when every unchecked reference of the scope falls in a
class data/reloc_classes.csv approves (the owner's standing approvals, docs/reference.md, "Decisions made",
2026-12-04 and 2026-12-08), each named in --reloc-class, and each passes the per-site checks check.py can make
(classify); an own-table reference also needs the coordinator's evidence (--own-table-compared). It writes the
reason on each raised row, and every check.py run fails a row whose reason does not hold now (reason_problems: an
unreadable item, an unapproved class, other classes or counts than classify finds). tools/ceiling_check.py compares
the file with the merge base in the hosted policy job: every added or raised row is printed with its old and new
count and its reason, and one with no reason, or with a class the base's data/reloc_classes.csv does not approve,
fails.

The classes (classify; their approval is data/reloc_classes.csv's):
  inline-static       a guard or function-local static of an inline helper whose address check.py could not verify
                      (shared address, a named global's, one user). Refused per site: not in writable data, a guard
                      not after its variable.
  inline-static-dtor  the same in a function that registers a destructor (calls __cxa_atexit): the string-id table
                      helper's static the owner kept (2026-12-08). Every inline static of such a function is in it.
                      check.py verifies a static the function registers itself (with_registrations;
                      tools/dread/exit_registrations.py; owner, 2026-12-10), and what it cannot verify stays here.
                      Approved (owner, 2026-12-15), with inline-static's per-site refusals.
  own-static          the function's own local static or its guard (local binding) at the address its own matched
                      code encodes, unverified for having one user. Refused per site: the address is shared, a
                      named global's or not in writable data; a guard without its static.
  own-table           a reference into the function's own read-only section (.rodata.<function>): a switch's jump
                      table check.py does not decode. check.py cannot compare it with the original's, so a raise is
                      refused unless the coordinator gives what was compared (--own-table-compared), which the
                      reason records. A switch value lookup table is a plain .rodata range (`switch.table.*`), not
                      the function's own section: the owner approved it (2026-12-08, on three conditions), and
                      check.py verifies those (asmdiff.value_table, kind `valuetable`, #1172); one it cannot
                      verify (shared, or a dispatch it does not decode) falls in `other` and is refused.
  template-call       a call to a template instance that resolves to no address and that check.py could not verify
                      (its instance_definitions: the instance is not a matched function of the tree). Not approved
                      (owner, 2026-12-11): check.py verifies such calls instead of a raise allowing them.
  destructor          a destructor that resolves to no address and that check.py could not verify (one an exit
                      registration passes is compared with its matched definition: with_destructors).
  other               anything else.

Metadata only: addresses, counts and reasons, never code bytes. Standard library only.
"""

from __future__ import annotations

import csv
import re
from collections import Counter
from pathlib import Path

from dread.paths import DATA

PATH = DATA / "reloc_ceiling.csv"
CLASSES_PATH = DATA / "reloc_classes.csv"
COLUMNS = ("scope", "kind", "count", "reason")
GENERATED = "generated"           # the pooled row of the older form
GENERATED_PREFIX = "generated:"   # a generated function's own row

Key = tuple[str, str]  # (scope, kind)

INLINE_STATIC, INLINE_STATIC_DTOR, OWN_STATIC, OWN_TABLE = ("inline-static", "inline-static-dtor", "own-static",
                                                            "own-table")
TEMPLATE_CALL, DESTRUCTOR, OTHER = "template-call", "destructor", "other"
CLASSES = (INLINE_STATIC, INLINE_STATIC_DTOR, OWN_STATIC, OWN_TABLE, TEMPLATE_CALL, DESTRUCTOR, OTHER)
# tools/dread/inline_statics.py's reasons a raise refuses at a site (the others leave a static unverified only for
# a condition the approval does not ask: a shared address, a named global's, a single user)
REFUSED_INLINE = ("not writable data", "guard order", "disagrees", "not recorded")
REFUSED_OWN = ("shared address", "named global", "not writable data")
# Classes whose conditions check.py cannot check: a raise allowing one needs the coordinator's evidence that they
# hold (check.py --own-table-compared), recorded in the reason. own-table: the function's own read-only section, a
# jump table whose targets were compared with the original's (switch value lookup tables are plain .rodata
# `switch.table.*` ranges, which check.py verifies itself since #1172; one it cannot verify is in `other`).
COMPARED = {OWN_TABLE: "own-table compared"}
MANUAL_CONDITIONS = {OWN_TABLE: "the coordinator compares the table with the original's: for a jump table, every "
                                "entry's target is the original's (by address) and the table is the function's own; "
                                "for a switch value lookup table (owner, 2026-12-08), it is the compiler's private "
                                "table for that function, the original's bytes at the address the function encodes "
                                "equal ours over the whole table, and no other function of the original reaches it "
                                "(check.py verifies such a table itself, kind valuetable; one it cannot verify is in "
                                "`other` and refused); then raise with "
                                "--own-table-compared \"<what was compared>\""}


def is_generated(scope: str) -> bool:
    return scope == GENERATED or scope.startswith(GENERATED_PREFIX)


def read(path: Path | None = None) -> dict[Key, int]:
    """The committed ceiling; empty when the file does not exist."""
    return {k: n for k, (n, _r) in read_rows(path).items()}


def read_rows(path: Path | None = None) -> dict[Key, tuple[int, str]]:
    """(count, reason) per row; the reason empty when the file has no such column."""
    path = path or PATH
    if not path.exists():
        return {}
    return parse_rows(path.read_text(encoding="utf-8"))


def parse_rows(text: str) -> dict[Key, tuple[int, str]]:
    return {(r["scope"], r["kind"]): (int(r["count"]), (r.get("reason") or "").strip())
            for r in csv.DictReader(text.splitlines())}


def _order(key: Key) -> tuple:
    scope, kind = key
    bare = scope[len(GENERATED_PREFIX):] if scope.startswith(GENERATED_PREFIX) else scope
    return (not is_generated(scope), scope != GENERATED, int(bare, 16) if bare.startswith("0x") else 0, scope, kind)


def write(ceiling: dict[Key, int], path: Path | None = None, reasons: dict[Key, str] | None = None) -> None:
    """Rows with a count above 0: generated ones first (the pooled row, then by address), then by address and kind."""
    path = path or PATH
    reasons = reasons or {}
    with path.open("w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(COLUMNS)
        for key in sorted((k for k, v in ceiling.items() if v > 0), key=_order):
            w.writerow([*key, ceiling[key], reasons.get(key, "")])


def _pooled(current: dict[Key, int], ceiling: dict[Key, int]) -> dict[Key, int]:
    """`current` as the ceiling sees it: while the ceiling holds the pooled `generated` row, the generated functions'
    counts are summed into it per kind."""
    if not any(s == GENERATED for s, _k in ceiling):
        return current
    out: dict[Key, int] = {}
    for (s, k), n in current.items():
        key = (GENERATED, k) if is_generated(s) else (s, k)
        out[key] = out.get(key, 0) + n
    return out


def rises(current: dict[Key, int], ceiling: dict[Key, int]) -> list[tuple[str, str, int, int]]:
    """(scope, kind, count, ceiling) of every count above its ceiling (a missing row is 0)."""
    current = _pooled(current, ceiling)
    return sorted(((s, k, n, ceiling.get((s, k), 0)) for (s, k), n in current.items() if n > ceiling.get((s, k), 0)),
                  key=lambda t: _order(t[:2]))


def falls(current: dict[Key, int], ceiling: dict[Key, int]) -> list[tuple[str, str, int, int]]:
    """(scope, kind, count, ceiling) of every ceiling above its count: what --update would lower."""
    current = _pooled(current, ceiling)
    return sorted(((s, k, current.get((s, k), 0), c) for (s, k), c in ceiling.items() if current.get((s, k), 0) < c),
                  key=lambda t: _order(t[:2]))


def split_pool(current: dict[Key, int], ceiling: dict[Key, int]) -> dict[Key, int] | None:
    """The per-function rows that replace the pooled `generated` row, when every kind's generated total fits under
    it (no ceiling rises); None when the ceiling has no pooled row or a total is above it."""
    pool = {k: c for (s, k), c in ceiling.items() if s == GENERATED}
    if not pool:
        return None
    totals: Counter = Counter()
    for (s, k), n in current.items():
        if is_generated(s):
            totals[k] += n
    if any(n > pool.get(k, 0) for k, n in totals.items()):
        return None
    return {key: n for key, n in current.items() if is_generated(key[0]) and n > 0}


def lowered(current: dict[Key, int], ceiling: dict[Key, int], raise_scopes: set[str] = frozenset()) -> dict[Key, int]:
    """The ceiling --update writes: each row lowered to its count when that is less (a scope with no count left
    drops out), never raised, except the scopes in raise_scopes (`all` for every scope, `generated` for every
    generated function's), which take their counts. The pooled `generated` row becomes one row per generated
    function when the totals fit under it (split_pool); otherwise it is lowered as one total, and a raise of a
    generated scope raises the pool to the total."""
    split = split_pool(current, ceiling)
    if split is not None:
        ceiling = {**{k: c for k, c in ceiling.items() if k[0] != GENERATED}, **split}
    pooled = _pooled(current, ceiling)
    still_pooled = any(s == GENERATED for s, _k in ceiling)
    out = {key: min(c, pooled.get(key, 0)) for key, c in ceiling.items()}
    for (s, k), n in current.items():
        if "all" in raise_scopes or s in raise_scopes or (GENERATED in raise_scopes and is_generated(s)):
            if still_pooled and is_generated(s):
                out[(GENERATED, k)] = pooled.get((GENERATED, k), 0)
            else:
                out[(s, k)] = n
    if "all" in raise_scopes:
        out = {key: n for key, n in out.items() if key in pooled}
    return {key: n for key, n in out.items() if n > 0}


def scope_of(address: int, generated: bool) -> str:
    """The scope a matching definition counts in."""
    return f"{GENERATED_PREFIX}{address:#x}" if generated else f"{address:#x}"


# ---- the classes a raise may allow -----------------------------------------------------------------------------

def read_classes(path: Path | None = None) -> dict[str, dict]:
    """data/reloc_classes.csv: class -> {"approved": bool, "decided", "what"}; empty when the file is missing."""
    path = path or CLASSES_PATH
    if not path.exists():
        return {}
    return parse_classes(path.read_text(encoding="utf-8"))


def parse_classes(text: str) -> dict[str, dict]:
    return {r["class"].strip(): {"approved": r["approved"].strip().lower() == "yes", "decided": r["decided"].strip(),
                                 "what": r["what"].strip()} for r in csv.DictReader(text.splitlines())}


def is_template_call(use: str, name: str) -> bool:
    """Whether an unresolved reference is in the class `template-call`: a call or jump (`use`) to a template
    instance, by its demangled name with the parameters stripped (`name`), a destructor left out. tools/check.py
    verifies such a call itself when the instance is a matched function of the tree (instance_definitions); the
    rest stay unchecked, and the class is not approved (owner, 2026-12-11)."""
    return "~" not in name and use in ("call", "jump") and "<" in name


def classify(unchecked: dict[str, int], unresolved: list, statics: list, owned: list, owned_keys: set[str],
             sections: list, atexit: bool) -> tuple[Counter, list[str]]:
    """Sort a matching function's unchecked references into the classes above: (class -> count, problems), each
    problem a per-site check that fails (a raise refuses the function for it).

    `unchecked`: kind -> count, once verified statics count as checked; `unresolved`: [use, name] of each unresolved
    reference still unchecked; `statics`: (symbol, use, name, reason) of each unverified reference to an inline
    helper's static or guard, reason the inline_statics problem that left it unverified ("" for none known);
    `owned`: (key, use, name, reason) of each unverified reference to an own static (inline_statics.owned_key);
    `owned_keys`: the keys of every own static the function names, verified or not; `sections`: (symbol, kind, own)
    of each unchecked section-relative reference, own when it is the function's own .rodata section; `atexit`: the
    function calls __cxa_atexit."""
    from dread.inline_statics import guarded, is_guard
    classes: Counter = Counter()
    problems: list[str] = []
    left = [list(u) for u in unresolved]

    def take(use: str, name: str) -> bool:
        if [use, name] in left:
            left.remove([use, name])
            return True
        return False
    for _sym, use, name, reason in statics:
        if take(use, name):
            classes[INLINE_STATIC_DTOR if atexit else INLINE_STATIC] += 1
            if reason in REFUSED_INLINE:
                problems.append(f"inline static {name}: {reason}")
    for key, use, name, reason in owned:
        if use == "formed" or take(use, name):   # (formed from another's address: compared, never counted unresolved)
            classes[OWN_STATIC] += use != "formed"
            if reason in REFUSED_OWN:
                problems.append(f"own static {name}: {reason}")
            sym, _, owner = key.partition("@")
            if is_guard(sym) and f"{guarded(sym)}@{owner}" not in owned_keys:
                problems.append(f"own static {name}: a guard the function names without its static")
    for use, name in left:
        if "~" in name:
            classes[DESTRUCTOR] += 1
        elif is_template_call(use, name):
            classes[TEMPLATE_CALL] += 1
        else:
            classes[OTHER] += 1
    for _sym, _kind, own in sections:
        classes[OWN_TABLE if own else OTHER] += 1
    rest = sum(unchecked.values()) - len(unresolved) - len(sections)
    if rest > 0:   # kinds with no list (conditional branches, GOT cells) or a cache without the lists
        classes[OTHER] += rest
    return +classes, problems


def refusals(classes: Counter, problems: list[str], named: set[str], table: dict[str, dict],
             compared: dict[str, str] | None = None) -> list[str]:
    """Why a raise of a function with these classes is refused: a class not approved in `table`
    (data/reloc_classes.csv), a class not named in --reloc-class, a class whose conditions are compared by hand
    (COMPARED) with no evidence in `compared` (class -> text), a per-site problem. Empty: allowed."""
    out = []
    compared = compared or {}
    for c, n in sorted(classes.items()):
        if not table.get(c, {}).get("approved"):
            out.append(f"{n} reference(s) of class {c}, which data/reloc_classes.csv does not approve "
                       f"({table.get(c, {}).get('what') or 'no row'}): the owner's to decide")
        elif c not in named:
            out.append(f"{n} reference(s) of class {c}, not named in --reloc-class")
        elif c in COMPARED and not (compared.get(c) or "").strip():
            out.append(f"{n} reference(s) of class {c}, which check.py cannot compare: {MANUAL_CONDITIONS[c]}")
    return out + problems


def raise_reason(classes: Counter, by: str, on: str, why: str, compared: dict[str, str] | None = None) -> str:
    """The reason column of a raised row: `classes: a 3, b 1; [own-table compared: EVIDENCE; ]by: NAME; on: DATE;
    why: TEXT`, the evidence the coordinator gave for a class check.py cannot compare (COMPARED)."""
    parts = ", ".join(f"{c} {n}" for c, n in sorted(classes.items()))
    evidence = "".join(f"{COMPARED[c]}: {(compared or {})[c].strip()}; " for c in sorted(classes)
                       if c in COMPARED and (compared or {}).get(c, "").strip())
    return f"classes: {parts}; {evidence}by: {by}; on: {on}; why: {why}"


_CLASS_ITEM = re.compile(r"([a-z-]+) ([1-9]\d*)")


def parse_reason(reason: str) -> tuple[Counter | None, list[str]]:
    """(class -> count, problems) of a reason in raise_reason's form; (None, []) when it has no `classes:` part.
    Every item of the classes part must read `<class> <n>` with a known class, each class once, or it is a problem
    (an item the parser cannot read is never ignored)."""
    m = re.match(r"\s*classes:([^;]*);", reason or "")
    if not m:
        return None, []
    found, problems = Counter(), []
    for item in m.group(1).split(","):
        item = item.strip()
        im = _CLASS_ITEM.fullmatch(item)
        if not im:
            problems.append(f"cannot read {item!r} (each item is `<class> <count>`)")
        elif im.group(1) not in CLASSES:
            problems.append(f"{im.group(1)!r} is not a class ({', '.join(CLASSES)})")
        elif im.group(1) in found:
            problems.append(f"class {im.group(1)} named twice")
        else:
            found[im.group(1)] = int(im.group(2))
    return found, problems


def reason_classes(reason: str) -> list[str] | None:
    """The classes a reason names, or None when it has no `classes:` part or an item cannot be read (parse_reason)."""
    found, problems = parse_reason(reason)
    return None if found is None or problems or not found else sorted(found)


def reason_problems(reason: str, found: Counter, table: dict[str, dict]) -> list[str]:
    """Why a committed row's reason does not hold now (check.py): an item it cannot read, a class `table` does not
    approve, a class compared by hand with no evidence recorded, or classes and counts other than `found`, what
    classify finds for the scope now. A row with no reason passes here (an older row, raised before reasons)."""
    if not (reason or "").strip():
        return []
    named, out = parse_reason(reason)
    if named is None:
        return ["the reason names no classes (`classes: <class> <n>, ...;`)"]
    out = list(out)
    for c in sorted(named):
        if c in CLASSES and not table.get(c, {}).get("approved"):
            out.append(f"class {c} is not approved in data/reloc_classes.csv")
        if c in COMPARED and f"{COMPARED[c]}:" not in reason:
            out.append(f"class {c} with no `{COMPARED[c]}: <evidence>` part")
    if not out and named != +found:
        have = ", ".join(f"{c} {n}" for c, n in sorted((+found).items())) or "none"
        out.append(f"the reason says {', '.join(f'{c} {n}' for c, n in sorted(named.items()))}; the references "
                   f"are now {have}")
    return out


def with_classes(reason: str, found: Counter) -> str:
    """The reason with its classes part rewritten to `found` (by, date, evidence and why kept)."""
    parts = ", ".join(f"{c} {n}" for c, n in sorted((+found).items()))
    return re.sub(r"^\s*classes:[^;]*;", f"classes: {parts};", reason, count=1)
