# Brief O: `refl_families.py` resolves a name to the thing the function means

**Budget cap: $30.** Stop and report at the cap, whatever is unfinished. Deadline: 07:30 US Eastern (12:30 UTC) on 2026-12-08; stop then whatever the spend, with everything pushed.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never `--no-verify`, never force-push, never `--admin`, no auto-merge, no merging at all (the maintainer merges). You need no game files: this is tool code and unit tests on made-up sources.

## Context

`tools/refl_families.py` sorts each function of `src/reflection/` into a sub-family (`reflection-declared`, `reflection-open`, `reflection-functions`, `reflection-undeclared`, `reflection-other`) by a mechanical rule, and `--why <file> <function>` lists what holds a function where it is. A function is `open` when something it names is a placeholder.

A survey of the open pool found about 170 functions that look held by a placeholder they do not use: the rule looks some identifiers up by bare name (`hash`, `equals`, `type_of` were the ones seen), finds a declaration of that name somewhere in what the unit includes, and charges the function with that declaration's placeholders, although the function calls another entity of the same name (a member of a different class, an overload in another namespace).

## Job

1. Read how the rule resolves an identifier a function names, and write down each place where a bare name stands for "any declaration of this name".
2. Make the lookup follow the function's meaning as far as the text allows without a compiler: a qualified name resolves by its qualification; a member call resolves through the declared type of its object when the unit shows it; a bare call resolves in the function's own class and enclosing namespaces before anything else. Where the text does not decide, keep today's cautious answer (charge the function) and have `--why` say that the charge is by bare name, so a reader can tell the two cases apart.
3. The rule must not get more generous by accident: add unit tests on made-up sources for each case you change, including ones where the charge must stay (the function really uses the placeholder-bearing declaration).
4. You cannot run the tool on the real tree's numbers without the game files if it needs them; if `--census` runs from tracked files alone, give the sub-family table before and after in the PR, otherwise say the maintainer runs it.
5. Regenerate `docs/commands.md` with `python tools/gen_commands.py` if any usage changed.
6. Before the PR: `python -m unittest discover -s tools/tests -t .`, `python tools/gen_commands.py --check`, `python tools/policy_check.py`.

## Deliver

One pull request (`claude/refl-families-lookups`), under 10 KB of description, ending with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`. Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`. Do not change `data/family_reads.csv`: a change of rule changes the populations, and the maintainer decides what that means for the recorded reads.

## Report

The PR, each lookup changed, and the before and after table or the command for the maintainer.
