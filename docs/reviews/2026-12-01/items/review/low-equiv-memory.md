# Low: `tools/equiv_test.py`, one function's memory

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../../followups.md`.

**Finding:** Since #904 a process releases each function's runs once its verdict is recorded and returns to about 1.25 GB, but one function can still hold several GB while it is judged (5 GB for one 220-byte draft); the three drafts the 2026-12-03 sweep skipped (0x710006981c, 0x7100debf3c, 0x71006ebca4) probably stopped on this

**State:** done: per-function limits by a supervised worker process (#912, `--max-memory-mb`, `--max-seconds-per-function`; a limit verdict is `inconclusive` and never written); the 304 drafts no sweep had judged were swept with them (#918). Three drafts need more than 10 GB and were left out (0x7100d4db00, 0x71009ebbd8, 0x7100c8dde4)

**What is left:** A lower peak: compare each hardened run as it is made, or store its events more compactly (#912, "No peak reduction"); its own change

**Size:** hours
