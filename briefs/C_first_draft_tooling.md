# Brief C: tooling for first drafts of never-attempted functions

**Budget cap: $100.** Stop and report at the cap, whatever is unfinished.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output or assembly into tracked files or tests, never `--no-verify`, never force-push, never `--admin`, no auto-merge. Load the `claude-api` skill before touching API code.

You have no game files and no API key, and need neither: this job is tool code and unit tests. The maintainer runs the tool locally against the game files and the API.

## Context

`tools/match_batch.py` (PR #689; read it and `tools/name_batch.py`, whose ledger, lock and budget check it shares) sends functions to the Claude Message Batches API, gets several candidate texts back per function, and a local `harvest` step compiles every candidate and keeps only byte matches. It has two pools today: matching functions that carry a steering form, and near-miss drafts.

2,317 functions have never been attempted (status `U` in `data/functions/main_XX.csv`, no row in `drafts/INDEX.csv`). A survey found:

- almost none form a family a generator could produce, so they are per-function work;
- 597 are *ready* (every direct callee is matched, library or an import), nearly all under 1 KB: 269 of the 516 between 256 and 511 bytes, 125 of the 739 between 512 and 1,023, 40 of the 529 between 1 and 2 KB;
- 960 of the others have exactly one unmatched callee, and four callees gate 254 functions between them;
- 530 use an inline local static's guard, where `tools/equiv_test.py` cannot settle a draft.

Measured on the existing pools with four candidates per function on the top model: about $0.40 per request, 38 of 145 requests cut off by the output cap because thinking counts toward `max_tokens`, and a compile-kept candidate still needs a reader (candidates hid an offset cast in a byte array, in pointer arithmetic, in a second view of a struct the file already defines, or in an empty struct invented as a member type).

## What to build (in `tools/match_batch.py` and helpers under `tools/dread/`)

1. **A `first-draft` pool.** `build` selects never-attempted functions, smallest first, with filters: size band, subsystem, unit, `--ready` (the sense above; reuse `tools/hubs.py`), `--no-local-static`, a limit. Each request carries: the project's readable-source rules; the declarations of the function's callees and globals (from the headers `tools/tu_map.py` and the function list point to); its class layout when it is a method (`tools/gen_fields.py`, `include/reflected/`); two or three already-matched siblings from the same unit or virtual-table slot (`tools/vtables.py`) as examples; and the original's listing for that one function. Write the listing source as an interface: the real implementation reads the local binary through the helpers the existing tools use (`tools/gen_lift.py`, `tools/trymatch.py`), and a fake serves the tests. The listing exists only in the request file under `build/`; nothing of it is written to a tracked file.
2. **Harvest grading for this pool.** A candidate that matches is written to `src/<subsystem>/<unit>/` under the file name `tools/tu_map.py` gives. One that compiles but does not match is graded as `tools/drafts.py grade` does, and the best per function is filed with `tools/drafts.py add`. One that does not compile is counted. The results table gets: function, size, candidates, best grade, kept as match / draft / nothing.
3. **The reading screen.** Extend the screen that refuses a compile-kept candidate to cover every form listed in the context above, with a test per form. A candidate that names a class in a function or type name must also pass a prefix test: the class is the type of the first parameter, or the function is in that class's virtual table; otherwise the name falls back to the `fn_<addr>` placeholder. New view structs use `Unk…` / `field_0x…` / `pad_0x…` placeholders, never invented member names.
4. **Caching that works in a batch.** Order requests so those sharing a prefix (rules, then the unit's headers) are adjacent, put the cache breakpoint after the shared prefix, and report the cached share per batch in `cost`. An earlier tool got only about 20% cached input because each request was mostly unique text; design against that.
5. **Output cap.** Size `max_tokens` from the function's length with room for thinking, and make `fetch` report how many requests were cut off, so a cap that is too low is seen in the pilot and not after the spend.
6. **Stop rules in the tool.** `build --band` records the band; `harvest` prints matches per dollar for the band; `submit` refuses a further batch of a band whose last harvest kept fewer than a threshold (flag, default 3% of functions matched) unless `--force-band` is given.
7. Unit tests in `tools/tests/` for all of it with fake data (no game bytes, no network), and `docs/commands.md` regenerated with `tools/gen_commands.py`.

## Delivery

One or two PRs (`claude/match-batch-first-draft`). Before each: `python -m unittest discover -s tools/tests -t .`, `python tools/gen_commands.py --check`, `python tools/decl_check.py --strict --base origin/main`, `python tools/rename.py --check`. The description is the journal entry: what the pool does, which code paths could not be tested without game files (name them exactly), and the command line for a 30-function pilot on ready functions of 256 to 511 bytes. Merge yourself with `gh pr merge <n> --merge` when `policy`, `compile` and `check` are green. Leave `docs/JOURNAL.md`, `docs/HANDOFF.md`, `data/tu_status.csv` alone.

## Report

PRs with state, the pilot command line, the untested paths.
