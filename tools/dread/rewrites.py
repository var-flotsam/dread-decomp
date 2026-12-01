"""Small rewrites of a function's text for tools/permute.py, each one change a developer could have written.

Every rewrite here takes the lines of a file and a span of them (a function's body) and returns every text it
can make from that span by one change: a list, so that permute.py can try them all in turn or pick one at
random. Each keeps the behaviour of a well-formed program where the text says enough to know it (a comparison
turned round, an operand pair commuted, two arms of a switch on distinct values exchanged); where the text
cannot tell (a `bool` local retyped `u32`, two tests of an `&&` exchanged) the compiler decides, since a text
that behaves otherwise compiles to other bytes and cannot match. The kinds, for the differences hand-matching
found one instruction wide (cmp operands, `b.hs` against `b.hi`, msub against madd, tbnz against cbnz, mvn
against eor, the order of two tests, the block order of a switch):

  commute   `a OP b` as `b OP a` for + * & | ^ == != (operands of any form, a call or a group included)
  compare   `a < b` as `b > a` (and <=, >, >=)
  bound     a comparison with an integer constant moved by one: `x < 5` as `x <= 4`, `x > 4` as `x >= 5`
  negate    `!x` as `x == 0` or `x ^ 1`, and `x == 0` or `x ^ 1` as `!x`
  mulsub    `a - b * c` as `a + b * -c` and back (a difference as the last factor turns round instead)
  tests     the two tests of an `&&` or `||` exchanged, when neither calls anything or changes anything
  retype    a local of type bool, u8, u32, s32, u64 or s64 given a neighbouring type of that list
  compound  `x |= e` as `x = x | e` and `x = e | x` (any compound assignment), and back
  stmts     two adjacent statements exchanged where one spans lines (an `if` with its body, a loop)
  arms      two arms of an if/else-if chain on distinct values of one thing exchanged, or two case groups
            of a switch that each end in a jump
  switch    an if/else-if chain on values of one thing as a switch, and a switch whose groups each end in a
            jump as an if/else-if chain
  invert    `if (c) {A} else {B}` as `if (!c) {B} else {A}`, the condition negated in its simplest form
  temp      a local used once put in its place, or a call or member read given a local of its own

They work on the repository's formatting (clang-format): a binary operator has a space on each side and a
unary one none, which is how they tell `a * b` from `*p` and `a < b` from `Foo<T>` without parsing C++.
"""

from __future__ import annotations

import itertools
import re
from typing import NamedTuple

# --- tokens and operands -------------------------------------------------------------------------------

TOKEN = re.compile(r"""
    (?P<sp>\s+)
  | (?P<str>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')
  | (?P<cmt>//.*|/\*.*?\*/)
  | (?P<num>0[xX][0-9a-fA-F]+[uUlL]*|(?:\d+\.\d*|\.\d+|\d+)(?:[eE][-+]?\d+)?[fFuUlL]*)
  | (?P<id>[A-Za-z_]\w*)
  | (?P<op><<=|>>=|->|::|<=|>=|==|!=|&&|\|\||<<|>>|\+\+|--|[-+*/%&|^]=|.)
""", re.X)

PREC = {"*": 13, "/": 13, "%": 13, "+": 12, "-": 12, "<<": 11, ">>": 11, "<": 10, "<=": 10, ">": 10, ">=": 10,
        "==": 9, "!=": 9, "&": 8, "^": 7, "|": 6, "&&": 5, "||": 4}
ASSIGN = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
STOP_OPS = {",", ";", "{", "}", "?", ":"} | ASSIGN
STOP_WORDS = {"return", "case", "if", "while", "for", "switch", "else", "do", "new", "delete", "throw", "goto"}
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
INVERSE = {"<": ">=", ">=": "<", ">": "<=", "<=": ">", "==": "!=", "!=": "=="}
UNARY = 100  # the precedence that makes an operand scan stop at any binary operator


class Tok(NamedTuple):
    text: str
    start: int
    end: int
    kind: str
    spaced: bool  # a space on both sides


def tokens(line: str) -> list[Tok]:
    """The tokens of one line, without spaces and comments."""
    raw = [(m.lastgroup, m.group(), m.start(), m.end()) for m in TOKEN.finditer(line)]
    out = []
    for n, (kind, text, s, e) in enumerate(raw):
        if kind == "sp":
            continue
        if kind == "cmt":
            break
        spaced = 0 < n < len(raw) - 1 and raw[n - 1][0] == "sp" and raw[n + 1][0] == "sp"
        out.append(Tok(text, s, e, kind, spaced))
    return out


def binop(t: Tok) -> int | None:
    """The precedence of a binary operator token (spaced on both sides), else None."""
    return PREC.get(t.text) if t.kind == "op" and t.spaced else None


def _stop(t: Tok) -> bool:
    return (t.kind == "op" and t.text in STOP_OPS) or (t.kind == "id" and t.text in STOP_WORDS)


def left_operand(toks: list[Tok], k: int) -> int | None:
    """The index of the first token of the left operand of the binary operator toks[k] (left-associative:
    an operator of the same precedence before it is part of it), or None when there is none."""
    p = PREC[toks[k].text]
    depth, j = 0, k - 1
    while j >= 0:
        t = toks[j]
        if t.text in (")", "]"):
            depth += 1
        elif t.text in ("(", "["):
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and (_stop(t) or (binop(t) or UNARY + 1) < p):
            break
        j -= 1
    return j + 1 if j + 1 < k else None


def right_operand(toks: list[Tok], k: int, p: int | None = None) -> int | None:
    """The index of the last token of the operand after toks[k]: of the binary operator there, or with `p` =
    UNARY of the unary one; None when there is none."""
    p = PREC[toks[k].text] if p is None else p
    depth, j = 0, k + 1
    while j < len(toks):
        t = toks[j]
        if t.text in ("(", "["):
            depth += 1
        elif t.text in (")", "]"):
            if depth == 0:
                break
            depth -= 1
        elif depth == 0 and (_stop(t) or (binop(t) or UNARY + 1) <= p):
            break
        j += 1
    return j - 1 if j - 1 > k else None


def depth0_binops(toks: list[Tok], a: int, b: int) -> list[int]:
    """The indices of the binary operators of toks[a..b] outside any parentheses or brackets."""
    out, depth = [], 0
    for j in range(a, b + 1):
        t = toks[j].text
        if t in ("(", "["):
            depth += 1
        elif t in (")", "]"):
            depth -= 1
        elif depth == 0 and binop(toks[j]):
            out.append(j)
    return out


def _text(line: str, toks: list[Tok], a: int, b: int) -> str:
    return line[toks[a].start:toks[b].end]


def _grouped(line: str, toks: list[Tok], a: int, b: int, p: int) -> str:
    """toks[a..b]'s text, in parentheses when it holds an operator that binds no tighter than `p`."""
    s = _text(line, toks, a, b)
    return f"({s})" if any(PREC[toks[j].text] <= p for j in depth0_binops(toks, a, b)) else s


def _calls_or_writes(toks: list[Tok], a: int, b: int) -> bool:
    for j in range(a, b + 1):
        t = toks[j]
        if t.text in ("++", "--") or t.text in ASSIGN:
            return True
        if t.text == "(" and j > a and (toks[j - 1].kind == "id" and toks[j - 1].text not in ("sizeof", "alignof")
                                        or toks[j - 1].text in (")", "]")):
            return True
    return False


def _sites(lines: list[str], lo: int, hi: int, ops):
    """(line index, tokens, operator index, left start, right end) of each binary operator of `ops` in
    lines[lo..hi] that has both operands on its line."""
    for i in range(lo, hi + 1):
        toks = tokens(lines[i])
        for k, t in enumerate(toks):
            if binop(t) and t.text in ops:
                a, b = left_operand(toks, k), right_operand(toks, k)
                if a is not None and b is not None:
                    yield i, toks, k, a, b


def _with(lines: list[str], i: int, new: str) -> list[str]:
    out = list(lines)
    out[i] = new
    return out


def _swap_operands(line: str, toks: list[Tok], k: int, a: int, b: int, op: str) -> str:
    p = PREC[toks[k].text]
    left = _grouped(line, toks, a, k - 1, p)            # a same-precedence chain on the left keeps its order
    right = _text(line, toks, k + 1, b)
    return line[:toks[a].start] + f"{right} {op} {left}" + line[toks[b].end:]


# --- the expression rewrites ---------------------------------------------------------------------------

def commute(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    return [_with(lines, i, _swap_operands(lines[i], toks, k, a, b, toks[k].text))
            for i, toks, k, a, b in _sites(lines, lo, hi, ("+", "*", "&", "|", "^", "==", "!="))]


def compare(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    return [_with(lines, i, _swap_operands(lines[i], toks, k, a, b, FLIP[toks[k].text]))
            for i, toks, k, a, b in _sites(lines, lo, hi, FLIP)]


def tests(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    return [_with(lines, i, _swap_operands(lines[i], toks, k, a, b, toks[k].text))
            for i, toks, k, a, b in _sites(lines, lo, hi, ("&&", "||"))
            if not _calls_or_writes(toks, a, b)]


INT = re.compile(r"(0[xX][0-9a-fA-F]+|\d+)([uUlL]*)")


def _moved(lit: str, by: int) -> str | None:
    m = INT.fullmatch(lit)
    if not m:
        return None
    v = int(m.group(1), 0) + by
    if v < 0:
        return None
    return (f"{v:#x}" if m.group(1)[:2].lower() == "0x" else str(v)) + m.group(2)


def bound(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    """`x < c` as `x <= c - 1` and the like, c an integer constant (written as such) on either side."""
    # constant on the right: the new operator and how far the constant moves
    right = {"<": ("<=", -1), "<=": ("<", 1), ">": (">=", 1), ">=": (">", -1)}
    left = {"<": ("<=", 1), "<=": ("<", -1), ">": (">=", -1), ">=": (">", 1)}
    out = []
    for i, toks, k, a, b in _sites(lines, lo, hi, right):
        line, op = lines[i], toks[k].text
        neg = lambda j: j > 0 and toks[j - 1].text == "-" and not toks[j - 1].spaced  # noqa: E731
        if b == k + 1 and toks[b].kind == "num" and not neg(b):
            new_op, by = right[op]
            lit = _moved(toks[b].text, by)
            if lit:
                out.append(_with(lines, i, line[:toks[k].start] + f"{new_op} {lit}" + line[toks[b].end:]))
        if a == k - 1 and toks[a].kind == "num" and not neg(a):
            new_op, by = left[op]
            lit = _moved(toks[a].text, by)
            if lit:
                out.append(_with(lines, i, line[:toks[a].start] + f"{lit} {new_op}" + line[toks[k].end:]))
    return out


OPEN = {"(", "[", ",", "?", ":", "{", ";"} | ASSIGN


def _needs_parens(toks: list[Tok], a: int, b: int, p: int) -> bool:
    """Whether an expression put in place of toks[a..b] with an operator of precedence `p` needs parentheses
    there: it does next to an operator that binds as tightly or more, or after a unary one."""
    if a > 0:
        t = toks[a - 1]
        if binop(t):
            if PREC[t.text] >= p:
                return True
        elif not (t.text in OPEN or (t.kind == "id" and t.text in STOP_WORDS)):
            return True
    if b + 1 < len(toks) and binop(toks[b + 1]) and PREC[toks[b + 1].text] >= p:
        return True
    return False


def negate(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    """`!x` as `x == 0` and `x ^ 1`; `x == 0`, `x == false` and `x ^ 1` as `!x`."""
    out = []
    for i in range(lo, hi + 1):
        line = lines[i]
        toks = tokens(line)
        for k, t in enumerate(toks):
            if t.text == "!" and t.kind == "op" and k + 1 < len(toks):
                b = right_operand(toks, k, UNARY)
                if b is None:
                    continue
                x = _text(line, toks, k + 1, b)
                for op, rhs in (("==", "0"), ("^", "1")):
                    new = f"{x} {op} {rhs}"
                    if _needs_parens(toks, k, b, PREC[op]):
                        new = f"({new})"
                    out.append(_with(lines, i, line[:t.start] + new + line[toks[b].end:]))
        for i2, toks, k, a, b in _sites([line], 0, 0, ("==", "^")):
            if b == k + 1 and toks[b].text in (("0", "false", "nullptr") if toks[k].text == "==" else ("1", "true")):
                x = _text(line, toks, a, k - 1)
                x = x if not depth0_binops(toks, a, k - 1) else f"({x})"
                out.append(_with(lines, i, line[:toks[a].start] + "!" + x + line[toks[b].end:]))
    return out


def _neg_factor(line: str, toks: list[Tok], a: int, b: int) -> str:
    """The text of -(toks[a..b]) in its simplest form: a constant negated, a difference turned round."""
    s = _text(line, toks, a, b)
    if a == b and toks[a].kind == "num":
        return f"-{s}"
    if toks[a].text == "-" and not toks[a].spaced and right_operand(toks, a, UNARY) == b:
        return _text(line, toks, a + 1, b)
    if toks[a].text == "(" and toks[b].text == ")":
        inner = depth0_binops(toks, a + 1, b - 1)
        if len(inner) == 1 and toks[inner[0]].text == "-":
            m = inner[0]
            return f"({_text(line, toks, m + 1, b - 1)} - {_text(line, toks, a + 1, m - 1)})"
    return f"-{s}" if not depth0_binops(toks, a, b) else f"-({s})"


def mulsub(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    """`a - b * c` as `a + b * -c` and `a + b * c` as `a - b * -c` (msub against madd)."""
    out = []
    for i, toks, k, a, b in _sites(lines, lo, hi, ("-", "+")):
        line = lines[i]
        inner = depth0_binops(toks, k + 1, b)
        if len(inner) != 1 or toks[inner[0]].text != "*":
            continue
        m = inner[0]
        op = "+" if toks[k].text == "-" else "-"
        new = f"{op} {_text(line, toks, k + 1, m - 1)} * {_neg_factor(line, toks, m + 1, b)}"
        out.append(_with(lines, i, line[:toks[k].start] + new + line[toks[b].end:]))
    return out


COMPOUND = {"+=": "+", "-=": "-", "*=": "*", "&=": "&", "|=": "|", "^=": "^", "<<=": "<<", ">>=": ">>"}
COMMUTATIVE = {"+", "*", "&", "|", "^"}


def compound(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    """`x OP= e` as `x = x OP e` and `x = e OP x`, and those back as `x OP= e`."""
    out = []
    for i in range(lo, hi + 1):
        line = lines[i]
        toks = tokens(line)
        if len(toks) < 4 or toks[-1].text != ";":
            continue
        k = next((k for k, t in enumerate(toks) if t.kind == "op" and t.text in ASSIGN), None)
        if k is None or k == 0 or not toks[k].spaced:
            continue
        x, e, n = _text(line, toks, 0, k - 1), _text(line, toks, k + 1, len(toks) - 2), len(toks) - 2
        head, tail = line[:toks[0].start], line[toks[-1].start:]
        if toks[k].text in COMPOUND:
            op = COMPOUND[toks[k].text]
            p = PREC[op]
            right = f"({e})" if any(PREC[toks[j].text] <= p for j in depth0_binops(toks, k + 1, n)) else e
            out.append(_with(lines, i, f"{head}{x} = {x} {op} {right}{tail}"))
            if op in COMMUTATIVE:
                left = f"({e})" if any(PREC[toks[j].text] < p for j in depth0_binops(toks, k + 1, n)) else e
                out.append(_with(lines, i, f"{head}{x} = {left} {op} {x}{tail}"))
        elif toks[k].text == "=":
            ops = depth0_binops(toks, k + 1, n)
            if not ops:
                continue
            first, last = ops[0], ops[-1]
            p = min(PREC[toks[j].text] for j in ops)
            if f"{toks[first].text}=" in COMPOUND and _text(line, toks, k + 1, first - 1) == x and \
                    all(PREC[toks[j].text] > PREC[toks[first].text] for j in ops[1:]):
                out.append(_with(lines, i, f"{head}{x} {toks[first].text}= {_text(line, toks, first + 1, n)}{tail}"))
            if toks[last].text in COMMUTATIVE and _text(line, toks, last + 1, n) == x and PREC[toks[last].text] == p \
                    and all(PREC[toks[j].text] > p for j in ops[:-1]):
                out.append(_with(lines, i, f"{head}{x} {toks[last].text}= {_text(line, toks, k + 1, last - 1)}{tail}"))
    return out


TYPED = re.compile(r"^(\s+)((?:const\s+)?)(bool|u8|u16|u32|s32|u64|s64)(\s+)([A-Za-z_]\w*\s*(?:=|;).*)$")
RETYPE = {"bool": ("u32", "s32", "u8"), "u8": ("bool", "u32"), "u16": ("u32", "s32"), "u32": ("bool", "s32", "u64"),
          "s32": ("u32", "bool", "s64"), "u64": ("u32", "s64"), "s64": ("s32", "u64")}


def retype(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    out = []
    for i in range(lo, hi + 1):
        m = TYPED.match(lines[i])
        if m:
            out += [_with(lines, i, f"{m.group(1)}{m.group(2)}{t}{m.group(4)}{m.group(5)}") for t in RETYPE[m.group(3)]]
    return out


# --- statements ----------------------------------------------------------------------------------------

def _code(line: str) -> str:
    """The line without its comment and the contents of its string and character literals."""
    out = []
    for m in TOKEN.finditer(line):
        if m.lastgroup == "cmt":
            break
        out.append('""' if m.lastgroup == "str" else m.group())
    return "".join(out).rstrip()


def _balance(line: str, o: str, c: str) -> int:
    s = _code(line)
    return s.count(o) - s.count(c)


def indent(line: str) -> int:
    return len(line) - len(line.lstrip())


def block_end(lines: list[str], j: int, hi: int) -> int | None:
    """The line that closes the brace opened at the end of lines[j] (an else chain's last), or None."""
    depth = 0
    for k in range(j, hi + 1):
        depth += _balance(lines[k], "{", "}")
        if depth <= 0:
            return k if depth == 0 else None
    return None


CONTROL = re.compile(r"^\s*(?:if|for|while|switch|do)\b")
NOT_STATEMENT = ("}", "case ", "default:", "//", "#", "else", "{")
JUMP = re.compile(r"^(?:break|continue|return\b.*|goto\s+\w+)\s*;$")


def stmt_end(lines: list[str], i: int, hi: int) -> int | None:
    """The last line of the statement that starts at lines[i] (an `if` with its body and its else, a loop, a
    declaration over several lines), or None when lines[i] does not start one inside lines[..hi]."""
    s = lines[i].strip()
    if not s or s.startswith(NOT_STATEMENT) or re.match(r"^\w+:$", s):
        return None
    return _stmt_end(lines, i, hi)


def _stmt_end(lines: list[str], i: int, hi: int) -> int | None:
    depth, j = 0, i
    while True:
        if j > hi:
            return None
        depth += _balance(lines[j], "(", ")")
        if depth <= 0:
            break
        j += 1
    code = _code(lines[j])
    if code.endswith("{"):
        end = block_end(lines, j, hi)
        if end is None or _code(lines[end]).strip() != "}" and not _code(lines[end]).endswith(";"):
            return None
    elif code.endswith(";"):
        end = j
    elif re.match(r"^\s*(?:(?:else\s+)?if|for|while)\s*\(", lines[i]) or code.strip() in ("else", "do"):
        if j + 1 > hi:
            return None
        end = _stmt_end(lines, j + 1, hi)
        if end is None:
            return None
    else:
        return None
    if re.match(r"^\s*(?:else\s+)?if\s*\(", lines[i]) and end + 1 <= hi and lines[end + 1].strip().startswith("else"):
        return _stmt_end(lines, end + 1, hi)
    return end


def stmts(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    """Two adjacent statements of one block exchanged, one of them over more than a line."""
    out = []
    for i in range(lo, hi + 1):
        e1 = stmt_end(lines, i, hi)
        if e1 is None or e1 + 1 > hi or JUMP.match(lines[i].strip()):
            continue
        e2 = stmt_end(lines, e1 + 1, hi)
        if e2 is None or indent(lines[e1 + 1]) != indent(lines[i]) or JUMP.match(lines[e1 + 1].strip()):
            continue
        if e1 == i and e2 == e1 + 1 and not any(CONTROL.match(lines[x]) for x in (i, e2)):
            continue  # two one-line statements: permute.py's swap
        out.append(lines[:i] + lines[e1 + 1:e2 + 1] + lines[i:e1 + 1] + lines[e2 + 1:])
    return out


IF_HEAD = re.compile(r"^(\s*)(?:\}\s*else\s+)?if \((.*)\) \{$")
ELSE_HEAD = re.compile(r"^\s*\} else \{$")


class Arm(NamedTuple):
    cond: str | None  # None: the else
    body: list[str]


def if_chain(lines: list[str], i: int, hi: int) -> tuple[str, list[Arm], int] | None:
    """(indent, arms, last line) of the `if (c) {` ... `} else if (c) {` ... `} else {` ... `}` chain that
    starts at lines[i], each condition on its header's line; None when there is none there."""
    m = IF_HEAD.match(lines[i])
    if not m or lines[i].lstrip().startswith("}") or _balance(m.group(2), "(", ")") != 0:
        return None
    pad, arms, k = m.group(1), [], i
    cond: str | None = m.group(2)
    while True:
        depth, j = 1, k + 1
        while j <= hi and not (depth == 1 and lines[j].lstrip().startswith("}") and indent(lines[j]) == len(pad)):
            depth += _balance(lines[j], "{", "}")
            j += 1
        if j > hi:
            return None
        arms.append(Arm(cond, lines[k + 1:j]))
        if lines[j].strip() == "}":
            return pad, arms, j
        if cond is None:
            return None
        n = IF_HEAD.match(lines[j])
        if n and _balance(n.group(2), "(", ")") == 0:
            cond, k = n.group(2), j
        elif ELSE_HEAD.match(lines[j]):
            cond, k = None, j
        else:
            return None


def render_chain(pad: str, arms: list[Arm]) -> list[str]:
    out = []
    for n, arm in enumerate(arms):
        head = "if" if n == 0 else "} else if"
        out.append(f"{pad}{head} ({arm.cond}) {{" if arm.cond is not None else f"{pad}}} else {{")
        out += arm.body
    return out + [f"{pad}}}"]


def equality_terms(cond: str) -> tuple[str, set[str]] | None:
    """(the thing compared, the values) of a condition `v == a || v == b ...` (a value either side), else None."""
    toks = tokens(cond)
    ors = [k for k in depth0_binops(toks, 0, len(toks) - 1) if toks[k].text == "||"]
    if any(toks[k].text != "||" for k in depth0_binops(toks, 0, len(toks) - 1) if toks[k].text not in ("==", "||")):
        return None
    subject, values = None, set()
    bounds = [-1, *ors, len(toks)]
    for a, b in zip(bounds, bounds[1:]):
        a, b = a + 1, b - 1
        eq = [k for k in depth0_binops(toks, a, b)]
        if len(eq) != 1 or toks[eq[0]].text != "==":
            return None
        lhs, rhs = _text(cond, toks, a, eq[0] - 1), _text(cond, toks, eq[0] + 1, b)
        if _value(rhs):
            v, val = lhs, rhs
        elif _value(lhs):
            v, val = rhs, lhs
        else:
            return None
        if subject not in (None, v) or val in values:
            return None
        subject = v
        values.add(val)
    return (subject, values) if subject is not None else None


def _value(s: str) -> bool:
    """An integer constant or a named one (an enumerator: qualified, or all capitals)."""
    return bool(re.fullmatch(r"-?(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*|(?:\w+::)+\w+|k?[A-Z][A-Z0-9_]+", s))


def _jumps(body: list[str]) -> bool:
    """Whether a case group's or arm's last statement is a jump (break, continue, return, goto)."""
    code = [s for s in (_code(x).strip() for x in body) if s and s != "}"]
    return bool(code) and bool(JUMP.match(code[-1]))


def _switch(lines: list[str], i: int, hi: int):
    """(indent, subject, groups as (labels, body), last line) of the switch whose `switch (v) {` is lines[i];
    labels on lines of their own at the switch's indent, as clang-format puts them; None otherwise."""
    m = re.match(r"^(\s*)switch \((.*)\) \{$", lines[i])
    if not m:
        return None
    pad = m.group(1)
    end = block_end(lines, i, hi)
    if end is None or lines[end].strip() != "}":
        return None
    groups: list[tuple[list[str], list[str]]] = []
    label = re.compile(rf"^{pad}(?:case .+|default):(?: \{{)?$")
    for k in range(i + 1, end):
        if label.match(lines[k]):
            if groups and not groups[-1][1]:
                groups[-1][0].append(lines[k])
            else:
                groups.append(([lines[k]], []))
        elif not groups or re.match(rf"^{pad}(?:case\b|default\b)", lines[k]):
            return None
        else:
            groups[-1][1].append(lines[k])
    return pad, m.group(2), groups, end


def arms(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    out = []
    for i in range(lo, hi + 1):
        chain = if_chain(lines, i, hi)
        if chain:
            pad, alist, end = chain
            for n in range(len(alist) - 1):
                x, y = alist[n], alist[n + 1]
                if x.cond is None or y.cond is None:
                    continue
                ex, ey = equality_terms(x.cond), equality_terms(y.cond)
                if not ex or not ey or ex[0] != ey[0] or ex[1] & ey[1]:
                    continue
                new = alist[:n] + [y, x] + alist[n + 2:]
                out.append(lines[:i] + render_chain(pad, new) + lines[end + 1:])
        sw = _switch(lines, i, hi)
        if sw:
            pad, _, groups, end = sw
            for n in range(len(groups) - 1):
                g = list(groups)
                a, b = g[n], g[n + 1]
                last = n + 1 == len(g) - 1
                if not _jumps(a[1]) or not (_jumps(b[1]) or last):
                    continue
                if not _jumps(b[1]):  # the last group, which falls out of the switch: it needs a break now
                    b = (b[0], b[1] + [f"{pad}    break;"])
                g[n], g[n + 1] = b, a
                out.append(lines[:i + 1] + [x for labels, body in g for x in labels + body] + lines[end:])
    return out


def _declares(body: list[str], pad: int) -> bool:
    return any(re.match(r"^\s+(?!(?:return|delete|goto|throw|break|continue)\b)(?:const\s+)?[A-Za-z_][\w:<>]*(?:\s*[*&])*\s+[*&]?[A-Za-z_]\w*\s*(?:=.*)?;$",
                        _code(x)) and indent(x) == pad for x in body)


def _has_break(body: list[str]) -> bool:
    return any(re.search(r"\bbreak\s*;", _code(x)) for x in body)


def switch(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    out = []
    for i in range(lo, hi + 1):
        chain = if_chain(lines, i, hi)
        if chain:
            pad, alist, end = chain
            terms = [equality_terms(a.cond) if a.cond is not None else None for a in alist]
            conds = terms if alist[-1].cond is not None else terms[:-1]
            subj = {t[0] for t in conds if t}
            if (len(alist) >= 2 and all(conds) and len(subj) == 1 and not _calls_or_writes(
                    tokens(next(iter(subj))), 0, len(tokens(next(iter(subj)))) - 1)
                    and not any(_has_break(a.body) for a in alist)):
                body_pad = len(pad) + 4
                new = [f"{pad}switch ({next(iter(subj))}) {{"]
                for arm, t in zip(alist, terms):
                    labels = [f"{pad}case {v}:" for v in sorted(t[1], key=_order(arm.cond))] if t else [f"{pad}default:"]
                    if _declares(arm.body, body_pad):
                        labels[-1] += " {"
                        new += labels + arm.body + ([] if _jumps(arm.body) else [f"{pad}    break;"]) + [f"{pad}}}"]
                    else:
                        new += labels + arm.body + ([] if _jumps(arm.body) else [f"{pad}    break;"])
                out.append(lines[:i] + new + [f"{pad}}}"] + lines[end + 1:])
        sw = _switch(lines, i, hi)
        if sw:
            pad, subject, groups, end = sw
            st = tokens(subject)
            if _calls_or_writes(st, 0, len(st) - 1):
                continue
            new_arms, default, ok = [], None, True
            for n, (labels, body) in enumerate(groups):
                body = list(body)
                braced = labels[-1].endswith("{")
                if braced:
                    if not body or body[-1].strip() not in ("}", "break;"):
                        ok = False
                        break
                    if body[-1].strip() == "break;" and len(body) >= 2 and body[-2].strip() == "}":
                        body = body[:-2]
                    elif body[-1].strip() == "}":
                        body = body[:-1]
                if body and body[-1].strip() == "break;":
                    body = body[:-1]
                elif not _jumps(body) and n != len(groups) - 1:
                    ok = False
                    break
                if _has_break(body):
                    ok = False
                    break
                vals = [re.match(rf"^{pad}case (.+):", x).group(1) for x in labels if x.strip().startswith("case ")]
                if any(x.strip().startswith("default") for x in labels):
                    if vals:  # a default that shares its body with values: the values add nothing
                        vals = []
                    default = body
                    continue
                new_arms.append(Arm(" || ".join(f"{subject} == {v}" for v in vals), body))
            if not ok or not new_arms:
                continue
            if default is not None:
                new_arms.append(Arm(None, default))
            out.append(lines[:i] + render_chain(pad, new_arms) + lines[end + 1:])
    return out


def _order(cond: str):
    """Values in the order the condition names them."""
    return lambda v: cond.find(v)


def negated(cond: str) -> list[str]:
    """`cond` negated, in its simplest forms first: a comparison inverted, `!x` as `x`, `x` as `!x`."""
    toks = tokens(cond)
    ops = depth0_binops(toks, 0, len(toks) - 1)
    out = []
    if len(ops) == 1 and toks[ops[0]].text in INVERSE:
        k = ops[0]
        out.append(cond[:toks[k].start] + INVERSE[toks[k].text] + cond[toks[k].end:])
    elif not ops:
        if toks and toks[0].text == "!" and right_operand(toks, 0, UNARY) == len(toks) - 1:
            inner = cond[toks[1].start:]
            out.append(inner[1:-1] if inner.startswith("(") and right_operand(toks, 0, UNARY) == len(toks) - 1
                       and _wraps(inner) else inner)
        else:
            out.append(f"!{cond}")
    out.append(f"!({cond})")
    return out


def _wraps(s: str) -> bool:
    """Whether s is one parenthesised group, `(...)`, as a whole."""
    depth = 0
    for n, ch in enumerate(s):
        depth += {"(": 1, ")": -1}.get(ch, 0)
        if depth == 0 and n < len(s) - 1:
            return False
    return s.startswith("(") and s.endswith(")")


def invert(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    out = []
    for i in range(lo, hi + 1):
        chain = if_chain(lines, i, hi)
        if not chain:
            continue
        pad, alist, end = chain
        if len(alist) != 2 or alist[1].cond is not None:
            continue
        for c in negated(alist[0].cond):
            new = [Arm(c, alist[1].body), Arm(None, alist[0].body)]
            out.append(lines[:i] + render_chain(pad, new) + lines[end + 1:])
    return out


DECL = re.compile(r"^(\s+)((?:const\s+)?[A-Za-z_][\w:<>]*(?:\s*[\*&])*\s+\**&?)([A-Za-z_]\w*)\s*=\s*(.+);\s*$")


def _braceless_body(lines: list[str], i: int) -> bool:
    """Whether lines[i] is the body of an if, loop or else written without braces, or a header's next line."""
    k = i - 1
    while k >= 0 and not lines[k].strip():
        k -= 1
    if k < 0:
        return False
    prev = _code(lines[k]).strip()
    return not (prev.endswith((";", "{", "}")) or prev.endswith(":") or prev.startswith("//") or not prev)


def temp(lines: list[str], lo: int, hi: int) -> list[list[str]]:
    """A local used once put in place of its use, and a call or member read given a local of its own."""
    out = []
    names = set(re.findall(r"(?<![.>:\w])[A-Za-z_]\w*", "\n".join(lines[lo:hi + 1])))  # not members
    fresh = next(n for n in (f"tmp{k or ''}" for k in itertools.count()) if n not in names)
    for i in range(lo, hi + 1):
        m = DECL.match(lines[i])
        if m and not _braceless_body(lines, i):
            name, init = m.group(3), m.group(4)
            uses = [(k, u) for k in range(i + 1, hi + 1) for u in re.finditer(rf"\b{name}\b", _code(lines[k]))]
            if len(uses) == 1 and not re.search(rf"\b{name}\b", init):
                k, u = uses[0]
                it = tokens(init)
                rep = f"({init})" if depth0_binops(it, 0, len(it) - 1) or "?" in init else init
                new = lines[k][:u.start()] + rep + lines[k][u.end():]
                out.append(lines[:i] + lines[i + 1:k] + [new] + lines[k + 1:])
        s = lines[i].strip()
        if not s or s.startswith(("}", "case ", "default", "else", "//", "for", "while", "do", "switch")):
            continue
        if _braceless_body(lines, i) or _balance(lines[i], "(", ")") != 0:
            continue
        toks = tokens(lines[i])
        pieces = set()
        for k, t in enumerate(toks):
            if binop(t):
                a, b = left_operand(toks, k), right_operand(toks, k)
                if a is not None:
                    pieces.add((a, k - 1))
                if b is not None:
                    pieces.add((k + 1, b))
        for a, b in sorted(pieces):
            if depth0_binops(toks, a, b) or a == b or toks[a].kind == "num":
                continue
            span = [x.text for x in toks[a:b + 1]]
            if not ("(" in span or "->" in span or "." in span or "[" in span):
                continue
            expr = _text(lines[i], toks, a, b)
            pad = lines[i][:indent(lines[i])]
            # named for the member it reads (`o->count` gives `count`) where that names nothing else here
            local = span[-1] if len(span) > 2 and span[-2] in ("->", ".") and span[-1] not in names else fresh
            new = lines[i][:toks[a].start] + local + lines[i][toks[b].end:]
            out.append(lines[:i] + [f"{pad}auto {local} = {expr};", new] + lines[i + 1:])
    return out


EXPRESSION = {"commute": commute, "compare": compare, "bound": bound, "negate": negate, "mulsub": mulsub,
              "tests": tests, "retype": retype, "compound": compound}
STRUCTURE = {"stmts": stmts, "arms": arms, "switch": switch, "invert": invert, "temp": temp}
ALL = {**EXPRESSION, **STRUCTURE}


# --- helpers a function calls ---------------------------------------------------------------------------

def helper_spans(lines: list[str], body: tuple[int, int]) -> list[tuple[int, int]]:
    """The bodies (first, last line inside the braces) of the `inline` functions of this text that the body
    calls, directly or through each other: a difference may sit in a helper the compiler inlined."""
    out: list[tuple[int, int]] = []
    todo, seen = [body], set()
    while todo:
        lo, hi = todo.pop()
        called = set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", "\n".join(_code(x) for x in lines[lo:hi + 1])))
        for name in sorted(called - seen):
            seen.add(name)
            head = re.compile(rf"^(?:static\s+|template\s*<[^>]*>\s*)*inline\b[^;]*\b{re.escape(name)}\s*\(")
            for i, line in enumerate(lines):
                if not head.match(line):
                    continue
                j = next((j for j in range(i, len(lines)) if _code(lines[j]).endswith(("{", ";"))), None)
                if j is None or not _code(lines[j]).endswith("{"):
                    continue
                end = block_end(lines, j, len(lines) - 1)
                if end is not None and end - 1 >= j + 1 and (j + 1, end - 1) != body:
                    out.append((j + 1, end - 1))
                    todo.append((j + 1, end - 1))
    return out
