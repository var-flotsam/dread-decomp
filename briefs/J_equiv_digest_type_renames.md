# Brief J: equivalence verdicts must survive a type rename

**Budget cap: $25.** Deadline: 07:50 US Eastern on 2026-12-01; push what is done by then, whatever the spend.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never `--no-verify`, never force-push, never `--admin`, no auto-merge. You need no game files: this is tool code and unit tests on made-up data.

## Context

`data/equivalence.csv` records tier-2 verdicts (`tools/equiv_test.py`). Each row carries a digest of what the judged function's object references; `tools/check.py` fails a row whose digest is stale. The digest normalises symbol names through `dread.names.normalise_symbol` (`tools/dread/names.py`), which maps a renamed *function* back to its `fn_<addr>` placeholder and a named *global* back to `g_unk_<addr>` (`tools/dread/global_names.py`). It does not handle a renamed *type* inside a mangled name: when a tree-wide type rename changes a callee's parameter types (for example `UnkReflObject` -> `ReflectedObject`, `UnkReflValue` -> `CTypedValue`), the callee's mangled name changes, the digest changes, and `check` fails although no code changed. This hit PRs #721, #724, #733, #746 and #774; each needed verdicts re-judged with the game files.

## Job

1. Make the digest independent of type names inside mangled symbols that resolve to the same address. Two acceptable designs; pick the one that is simpler and say why:
   - resolve each relocation's symbol to its original address (the resolver in `tools/asmdiff.py`, `name_address()`, already maps `fn_`/`g_unk_` names and table names; extend the digest to use the address for any symbol the resolver maps), so the digest records addresses, not spellings; or
   - demangle and replace every type name in a mangled symbol by a stable token before hashing.
   Whatever you choose, a change that really changes what a function references (a different callee or global address) must still change the digest.
2. Migration: existing rows' digests were computed the old way. Add a digest version to the rows (or to the file's header comment) so `check.py` recomputes and compares the new way, and so an old row is not reported stale merely because of the format change. Do not rewrite `data/equivalence.csv` by hand; if the rows must be regenerated, say in the PR that the maintainer runs `equiv_test.py --rehash` (add that mode if it does not exist: it recomputes digests without re-running the test, from the build cache) with the game files.
3. Unit tests on made-up objects and names: a type rename leaves the digest unchanged; a callee change changes it; a renamed function and a named global still normalise as before.
4. Regenerate `docs/commands.md` with `python tools/gen_commands.py` if any usage changed.
5. Before the PR: `python -m unittest discover -s tools/tests -t .`, `python tools/gen_commands.py --check`, `python tools/policy_check.py`.
6. One PR (`claude/equiv-digest-addresses`), under 10 KB, ending with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`: the design, what could not be tested without game files, and the exact command the maintainer runs. Do NOT merge it: the maintainer runs it against the real verdicts first.

## Report

The PR, the design chosen, and the maintainer's command.
