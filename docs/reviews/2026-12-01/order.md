# Follow-ups of 2026-12-01: Order of work

The order of work the review set; moved here from the index (`followups.md`) on 2026-12-10. Its steps are done or carried by the open items.

1. **T1** (rename reverts): done, #827 and #833; both audits (416 names, 1,843 occurrences) found no collateral.
2. **V2, then V3.** V2 is done (seven adversarial rounds; #830 to #858, journal). The proofs' stated
   assumptions are in `docs/reference.md`, "Only a proof grants...". V3 is done, #889, and switched off until the owner enables it ("Closed").
3. **S3:** done, #825.
4. **V1:** partly done (#829, #837, #841); what is left is in "Still open".
5. **No merge queue; merge by procedure** (closed 2026-12-01), and the second runner when that machine is on
   (F3). GitHub offers merge queues only to organizations' repositories, and the owner keeps this one on a
   user account and keeps the ruleset's admin bypass, which applies silently to a plain `gh pr merge --merge`
   (how #782 and #800 merged while behind `main`). So: one pull request at a time, update the branch, wait for
   all three checks, merge only on `mergeStateStatus` `CLEAN` with `--match-head-commit` (`CLAUDE.md`,
   "Pushing and merging"; `docs/maintaining.md`, "Bypass").
6. **Q2's missing kinds:** done, #831 and #867.
7. **Speed plan B1 to B4:** B1 #835, B2 #843, B3 #828 and #836, B4 #860 and #862. On 2026-12-02
   `drafts.py build-check` counted 2,262 drafts, 35 not building. Left: item (b) below and B4's row above.
8. **The rest, in the review's order:** V4, T4 and S6 are done (#845), S4 is done (#849), V5 (#880), V6
   (#886), T3, T5, T7, T8 and most of T2 and T6 (#879, #881) are done, and V7, S5's hook, F5 and two low
   items (#896); Q7 is partly done (#895). The IR check of T2, the memory limit of T6, steps 3 and 4, the
   rest of Q7 and Q8, the low items left and A are in "Still open". P1 is with the port.
