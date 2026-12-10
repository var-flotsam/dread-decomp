# (bc)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bc) **Open, a generator limit (#1012):** `tools/gen_classes.py` cannot lay out a subclass that registers
members inside its base's bytes (its rule puts a subclass's members after the base's), so the perception
rule sets are hand-written in `include/game/CPerceptionRuleSetLayout.h`.
