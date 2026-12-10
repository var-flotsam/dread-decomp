# Follow-ups of 2026-12-01: Closed

The findings that are closed, and how; moved here from the index (`followups.md`) on 2026-12-10.

| Code | How |
|---|---|
| S1 | Done, #826 (fork workflows need approval for all external contributors; documents agree). Dedicated runner account not adopted (owner, 2026-12-01) |
| S2, Q1 | Accepted as they are (owner, 2026-12-01: the gates defined by the pull request they gate; `src/lifted` stays public) |
| S3 | Done, #825 |
| S4 | Done, #849 |
| S6 | Done, #845 |
| T1 | Done, #827 and #833; the audits of past reverts found no collateral |
| T4 | Done, #845 |
| V2 | Done, #830, #838, #844, #846, #847, #851, #852, #854; tier policy applied in #856, #858 |
| V4 | Done, #845 |
| Q2 | Done, #831 (offset forms, offset helpers, uncommented `goto`, fixed-size stores counted) and #867 (member address cast then indexed); its sub-family read of reflection text is not adopted (G1) |
| Low: `CLAUDE.md`'s rule-freeze line | Done, #832 |
| Low: "36 frozen samples" in the docs | No longer in `docs/` (gone in passing) |
| B1 | Done, #835 |
| B2 | Done, #843 (0x7100494c9c, 0x7100dccd90 and `fn_7100e711dc` stay held, below) |
| B3 | Done, #828 and #836 (`drafts.py build-check`) |
| E3, E5 | No change needed (single-shot work stays on the batch API; reference matches stay at three) |
| E4 | Done: the lean coordinator reports dollars per matched KB with a stop line (#834, #848); `match_batch.py` per band |
| F1 | Not adopted (see "Decided") |
| F3 | Decided: allowed, optional (see "Decided") |
| G1 | Not adopted (see "Decided") |
| T2 (all but the IR check) | Done, #881: the screen refuses `__asm`, `__volatile__`, `__attribute(...)`, `_Pragma`, `__pragma`, every directive but a project `#include` (also as a digraph, trigraph or after a line continuation), digraphs and trigraphs, raw strings, digit separators and a `// build-flags:` line; one definition of the spellings in `tools/dread/forms.py`, used by the screen and `fakematch.py`; no new hit over `src/` and `drafts/`. The IR check stays open (see above) |
| T3 | Done, #881: a second harvest recognises a match an earlier one wrote, each draft is indexed with its row at once (`drafts.add`), a draft file without a row gets its row, and `drafts/INDEX.csv` is replaced whole by a rename; tests include the review's harvest-twice case |
| T5 | Done, #881: every kind's pool cap is one table (`name_batch.KIND_CAPS`) checked in `cmd_submit` under the submit lock whichever tool submits, and the already-submitted check is inside the lock. Left, a design point: the ledger stays per clone, `build/name_batch/ledger.csv`. Moving it to a per-user folder keyed by repository takes the path in `name_batch.STATE`/`LEDGER`, a one-time move of the ledger and run folders, `SubmitLock` beside it, the docs that name `build/name_batch/`, and a decision whether run folders are per user or per clone; reconciling with the API's batch list before a submit would cover a second machine as well |
| T6 (the time limit) | Done, #881: `tools/dread/limited.py` runs a compile with a time limit and kills the whole process tree past it, recorded as "did not compile in N s (killed)"; used by `match_batch.py` and `drafts.py` (`--compile-timeout`, default 60 s; measured median 0.12 s, longest 1.52 s over 2,444 candidate compiles). The memory limit stays open (see above) |
| T7 | Done, #879: `tools/policy_check.py` refuses even one line of a listing (an address in the game's range or a `0x` offset, optional encoding bytes, a known AArch64 mnemonic with an operand), also behind a comment marker; the whole tree has none. Not caught on purpose: a bare hex number in a comment, a single quoted instruction in prose with no address in front, prose that wraps after an address |
| T8 | Done, #879: `coord.py file` resolves the path a worker names (symlinks and `..` included) and accepts it only as a `.cpp` inside the folder of the job's own target file |
| V5 | Done, #880: `tools/fnlist_check.py`. Hosted (`--base`, `policy` job): the table's shape, and no row added, removed, resized or moved into or out of `L` against the base unless the pull request also changes the generator or its tracked inputs, or adds a row to `data/function_list_changes.csv`. Self-hosted (`--version`, every `check` run; `--derived` when the generator's paths change and nightly): every address and size is the one the generator derives from the dump, and every byte no row covers is padding, the module header or the PLT header. No disagreement on `main`; the history of 654 commits showed no address or size ever changed after the first generation |
| V6 | Done, #886 (RULES 10): the `behaves` gate fails closed. Only a rejected mutant is evidence; `behaves` needs no survivor and at least 4 rejected mutants, or a small body (fewer than 4 distinct mutants build to other code, all rejected, at least 2). Tool faults fixed (no body found, every mutant failing to build, every mutant unjudged for want of P-code) and stronger mutant kinds. Every `behaves` row judged again: 146 became 111, 35 fell, 25 marks went back to `NON_MATCHING(minor)` and 10 functions back to `drafts/` |
| V3 | Done, #889, but switched off until the owner says so: the digest is "a2" (every read-only range a function's relocations reach, by bytes and by how it reaches them; `equiv_test.py --restamp` moved all 461 rows, none refused) and `tools/equiv_audit.py` re-judges the committed verdicts nightly and on a pull request's changed rows (a worse fresh verdict fails; a `tested` or `behaves` row that comes back inconclusive gets one more pass at twice the budget; a `proved` row has no allowance). Both workflow parts run only when the repository variable `SELF_HOSTED_EQUIV` is `true` and two oracle cache files are in the runner checkout's `build\port` (`docs/maintaining.md`, "The nightly re-judge"); neither has run yet, and the owner kept it off on 2026-12-03. The design is the coordinator's (`docs/reference.md`, "Decisions made") |
| Q5 | Done, #883: `fakematch.py --unset` passes `-Wconditional-uninitialized`; a file that does not compile prints `UNSET-NOT-COMPILED` and fails `--strict`; `fn_710021e874` fixed (it was a real error), `fn_71000312c4` initialised, the inline `SlotOrNode` marked as unset in the original. Generated sources are still not scanned (28 reads in `src/lifted/`, 1 in `src/reflection_statics/own_00.cpp`: generator work) |
| Low: `tools/journal_sync.py` | Done, #882: inserts after the marker whatever follows it and exits with a message when entries were found but none inserted |
| Low: `tools/name_batch.py` apply, `make_client` | Done, #881: the name goes to `rename.py` after `--` and a name starting with `-` is refused; `make_client` removes every `ANTHROPIC_*` variable while the client is built and passes `base_url` explicitly |
| Low: `tools/match_batch.py` (`asked_before`) | Done, #881: a fetched run counts only answered requests as asked; errored, expired, cancelled and cut-off ones are asked again |
| Low: `tools/drafts.py promote --verdicts` | Done, #881: a verdict is taken only when its digest is one of the code the draft compiles to now |
| Low: `tools/verify_dump.py`; `tools/nso.py`, `tools/nso2elf.py`; `tools/setup.py` manifest; `tools/ref_check.py` | Done, #882: a missing module, an unreadable module or a segment with no hash flag fails; malformed headers are refused before allocation; the manifest is sorted by `manifest_order` (the order the committed `manifest_sha256` was computed in, which stays valid); a note names an import as a whole word |
| Low: documents | Done, #882: `CONTRIBUTING.md` (generated list, `claude/` prefix), `docs/reference.md` (compiler flags), `docs/references.md` (Lua vendored), the README card (the date of the last boot, through `status_card.py`) |
| Low: `tools/asmdiff.py` (`NAME_RE`) | Done, #883, narrower than the review asked: `fn_<addr>` must be a whole length-prefixed identifier of the mangled symbol in any scope, or a whole tag ending in `_fn_<addr>`; the strict last-component rule would have unmapped 9,717 matching functions (template instances named through a tag). It maps every one of 103,335 compiled functions as before. `port_link.py` (on hold) still uses the old search |
| Low: unsigned-long literals; headers that do not compile alone | Done, #883: the five files use `u64`; `UnkLanguageText.h` includes `CEvent.h`; the other two headers compile alone already |
| Low: `NON_MATCHING` notes on matching functions | Done, #883: `check.py` warns `NOTE-STALE` when the file carrying the note compiles the function to a match; the nine it found are removed |
| V7 | Done: the diff-cache key (#841), and orphans (#896): after a run in which every source compiled, `check.py` prunes each cached result whose source is in no worktree, not on `origin/main` and not in this checkout (`tools/dread/check_orphans.py`), and `progress.py` counts a cached result only when this checkout has its source |
| S5 (the hook) | Done, #896: `tools/hooks/pre-push` runs `policy_check.py --push` over every blob a push adds, and the `policy` job runs `policy_check.py --commits` over every commit of a pull request |
| F5, Q8's refresh command | Done, #896: `tools/refresh.py` (and `--check`); the rest of Q8 stays open |
| Low: `tools/pcode_emu.py` (`read`) | Done, #896: checked against the cached P-code (only `INT_RIGHT` of -1, a 64-bit `bfxil #0`, behaved differently, and no recorded verdict's function or cached object contains one, so no RULES raise); `read()` and `read_quiet()` mask |
| Low: `equiv_test.py`'s table lock | Done, #896 (the object-naming half stays open, above) |
| Lean kit (#848's items, part) | Done, #899: `prepare.py` puts each queued function's draft in its context by default; `test_batch_lean.py` no longer reads the live `build/lean/config.json`; verifier files are hashed and a changed one refuses to grade; a resubmitted text is not graded twice |
