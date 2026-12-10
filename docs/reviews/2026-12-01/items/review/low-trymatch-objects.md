# Low: `tools/trymatch.py`, `tools/equiv_test.py`

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../../followups.md`.

**Finding:** Objects named by stem collide (`--obj-dir` is the workaround); `equiv_test.py --write` rewrote `data/equivalence.csv` with no lock

**State:** partly done: the table lock, #896 (`data/equivalence.csv.lock` around `--write`, `--write-from`, `--prune --write` and `--restamp --write`)

**What is left:** Take the run lock; name objects by path. (`port_addresses.py`'s part is on hold)

**Size:** hours
