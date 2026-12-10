# (h)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(h) **The minors with no registers-or-order difference.** Tools in #865 (`--shard` with `--minor`,
`.jsonl` as verdicts are reached, `--resume`). Triage of the first dry run's 54 fails: 13 real
differences fixed in #871 (0x71000f4ebc marked major); 3 unclear (0x7101103080, and 0x7100e0fc00,
0x7100ed5a04, already major); `--minor --unjudged` also judges every non-matching function in a file with a
minor mark (0x7100ee6d00 was one). The test's fault classes:
- A. a recursive call is not recognised as a call to the same function;
- B. vector registers are compared as arguments of an unknown indirect callee that takes none;
- C. a stack object's extent runs to the next address taken, so a neighbouring local is compared;
- D. an object's contents are compared before the callee constructs or fills it;
- E. the x8 result buffer's contents are compared before the call;
- F. read-only data equal by bytes is compared by address;
- G. the callees-write model lets a callee rewrite memory it provably does not write;
- H. a store to the x8 result moved across a call;
- I. an overload resolved by bare name (nothrow `operator new` for the plain one);
- J. inputs C++ rules out (a bool other than 0 or 1) and a helper the original inlines where ours calls it.

A, C, E, F, I and two parsing gaps are fixed in #872 (RULES 8; 0x71001d48cc became inconclusive and is
marked major); D and H in #876 (RULES 9, no verdict changed). Rules-8 dry run over the 336: 71 `behaves`
(recorded as functional in #874), 32 `fail`, 233 inconclusive (coverage 123, unresolved name 43, one-way
branches 25, aliasing limits 24, other 12, a mutant also passes 6). **Open:** two new fails not yet read
(0x710006deac, a stack argument differs at a call into nn::hid; 0x710010e470, a recursive call with a
vector register differing); six fails whose first objection moved later (0x7100d55484, 0x710023b580,
0x71002b3828, 0x7100ec32c0, 0x71001cb604, 0x710086697c); the rest are mostly B and G. **B, G and J stay
strict;** sound versions of B and G only if the owner wants more functions through the emulator test.
Next, in order: harness reach for the 233 (B5); the 42 held proved drafts (b), which no class batch frees; B
and G as above. **Since (#884 to #886):** #884 resolved the names of 43 not-judged functions (none became
`behaves`); #885 read nine fails: one real difference fixed (0x710013b0e0), eight faults of the test, among
them the two new fails (0x710006deac an object's extent cut by an unrelated local; 0x710010e470 class B)
and the class-G cases that the narrow version approved on 2026-12-02 will clear. #886 (RULES 10) made the
`behaves` gate fail closed and judged every `behaves` row again: 461 rows in `data/equivalence.csv`, 234
proved, 67 tested, 111 `behaves`, 49 `inconclusive`; 25 marks went back to minor and 10 functions back to
`drafts/`. One of the 10, 0x7100079de0, was found to differ from the original (its result's fourth float
is not the original's), so it is not promoted unchanged. Other "not judged" causes: vtables not paired with the original's, local statics with no
original guard or shared across units, our out-of-line helpers with no original address.
