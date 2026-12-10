# (r)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(r) **Mostly done (#920, #929), from #913 and #914 (lean kit):** `coord.py file` rehomes the worker's includes,
`registers.txt` has LF ends, `land` retires the old draft, `worker.md` says to read the target first (#920);
`--ended` recovery, unit-named drafts, `--order given`, filed-grade lines, the coordinator's transcript
(#929); 0x7100fee9f0's layout landed in #921. **Wave 5 (#931) reports:** `--order given` and unit-named
filing held in a real run; `--ended` recovery and the filed-grade lines were not exercised (every worker
wrote its result); `usage.py`'s coordinator line did not appear (the coordinating session was a subagent,
so its transcript is not tied to the queue, and the stop line's figure is the workers' only, as in wave 4).
**Kit problems wave 5 met, open:** `worktree_setup.py --oracle` does not link `build/ghidra` (only
`build/ghidra_export`), so `prepare.py --ghidra` fails until it is added by hand (wave 4 too); try.py
crashed on `FileNotFoundError` for one worker, on a file another worker had deleted, and counted the run
against the budget; two workers wrote estimates as `best`; try.py's diff output is cut at about 30 to 35
lines, so two workers stopped with attempts left; three drafts read id-table slots that
`include/game/UnkGameManagerIdTable.h` does not name (0x948 and 0x968 for 0x710092a3ac, 0x1d80 for
0x71009b3f40, the blackboard at +0xab0 for 0x71003b0300), and workers may not edit headers (a header batch
could name them). From earlier waves, still open: `decl_plan` could not plan `fn_7100ec4454`;
`fakematch.py --base` sees only committed changes; landed files come out with CRLF ends; filing grades a
final text the worker had not (0x7100506370 filed at 81.6% against the worker's 68.7%); a count written by
the older try.py is always `differs` on recovery; `drafts/README.md` still says every draft is
`fn_<address>.cpp` (a `drafts/` change, which `policy_check.py` refuses together with a verifier file).
`coord.py` and `try.py` are verifier files: a run prepared before a change must finish with the old ones.
The lean line is parked below `lined` 0.4871 for the 1 to 4 KB band ("Decisions made").
