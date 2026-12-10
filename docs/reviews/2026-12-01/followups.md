# Follow-ups to the independent review of 2026-12-01: the index

One line per open item: its code, state and size, linked to the file that holds its detail. Read the line, and
open an item's file only when you work on it or need its detail. Sizes are rough: minutes, hours, a pull
request (a day or two), a batch (a run of several pull requests).

The review (a remediation plan and a development-speed plan) was never merged: it is in #822, closed unmerged on
2026-12-02, and on the branch `claude/independent-review-2026-12-01`. These pages carry everything still to
change. Finding codes (T2, V1, ... in the remediation plan; A, B1 to G3 in the speed plan) are the review's; its
low items are named by file; lettered items ((b) to (bv)) were added from 2026-12-02 on. Until 2026-12-10 all of
it was one page (#1187 split it, text unchanged): "above" or "below" inside an item's file means that page,
so follow the code through this index.

**Keeping it.** A new item is a file under `items/` and one line here. When an item changes, edit its file and
its line; when it is done, move its line to "Done or kept for reference". Keep each line to one row of the table:
the detail goes in the file. Delete these pages when the open tables are empty.

**Needs the owner:** the documented-unknown tier's reach into the name figures and the coordinator's calls
([al](items/al.md)); whether `equiv_test.py` may ignore x0 of a void function ([s](items/s.md)); the rest of
[the session's list](items/needs-owner.md). For notice: [v](items/v.md), [w](items/w.md), [x](items/x.md),
[p](items/p.md).

**The queue, nearest first** (the handoff's, 2026-12-10): (bn), (bu), (bm) with (ac), (bb) and (bh), (bt), (bv),
(bl), (aw), (am), (an), (ag), (af), (y), (ad), (v), (p), (z), (t), (q), (r), (n).

## Open: the review's findings

Audit of 2026-12-02 against `main` at 3e76b8f2c (#877), by reading the cited code. The speed plan asked for T2,
T3, T5 and T6 before the next large API run; all four are done but T2's IR check and T6's memory limit (#881).

| Code | Item | State | Size |
|---|---|---|---|
| [T2](items/review/T2.md) | IR-level check of the model-output screen | partly done | a pull request |
| [V1](items/review/V1.md) | Relocations still unchecked: local statics, GOT destructors, 105 classes' vtables, jump tables | partly done | a batch |
| [T6](items/review/T6.md) | Memory limit for candidate compiles | partly done | hours |
| [T9](items/review/T9.md) | Generated output that depends on tree state (`gen_clones.py`, `gen_statics.py`) | open | a pull request |
| [Q3](items/review/Q3.md) | Inline functions with conflicting definitions; a nightly check | open | a pull request |
| [Q4](items/review/Q4.md) | `decl_check.py` over generated definitions too | open | a pull request |
| [Q6](items/review/Q6.md) | A freeze on new local view structs | open | hours for the freeze |
| [Q7](items/review/Q7.md) | 56 uncommented barriers and 206 uncommented `goto`s | partly done | a pull request |
| [Q8](items/review/Q8.md) | Journal rollover by tool; `data/names.csv` split | partly done | a pull request |
| [Q9](items/review/Q9.md) | Address-named sources into unit files | open, no campaign | rides on class batches |
| [B4](items/review/B4.md) | Registers-or-order drafts and minors with no verdict | partly done | a batch |
| [B5](items/review/B5.md) | Drafts that build but the equivalence test cannot judge | partly done | a pull request |
| [B6](items/review/B6.md) | A "move one load" permuter rewrite, then retries | open, ongoing | a pull request |
| [C1](items/review/C1.md) | The handoff's blocker callees, in whole-unit files | open | a batch |
| [C2](items/review/C2.md) | Sibling pools by virtual-slot family | open; measure first | a batch |
| [C3](items/review/C3.md) | Units with one or two functions left | open | a batch |
| [C4](items/review/C4.md) | Class batches, run as a comparison | open | a batch |
| [C5](items/review/C5.md) | Helpers first for large functions | open; measure first | a pull request |
| [D](items/review/D.md) | A recipe for 512 bytes to 4 KB functions | partly done | a batch |
| [E1](items/review/E1.md) | Workers' fixed start cost: the thin API loop | partly done | a pull request |
| [E2](items/review/E2.md) | Resend requests cut off at the output cap | partly done | hours |
| [F2](items/review/F2.md) | One pull request per naming run | open | with Q8 |
| [F4](items/review/F4.md) | Hand out whole units across sessions | partly done | a pull request |
| [G2](items/review/G2.md) | Reflected class declarations the reflection family waits for | open, ongoing | a batch |
| [A](items/review/A.md) | Weekly measurement of output and dollars per matched KB | open | a pull request |
| [Low: trymatch objects](items/review/low-trymatch-objects.md) | Objects named by stem collide; the run lock | partly done | hours |
| [Low: equiv memory](items/review/low-equiv-memory.md) | A lower peak of one function's memory in `equiv_test.py` | partly done | hours |
| [Low: drafts index](items/review/low-drafts-index.md) | The unindexed `CRntVector<AssetName>` pilot | partly done | minutes |
| [Low: instruction quotes](items/review/low-instruction-quotes.md) | Backticked instruction quotes, reworded as files are edited | open, ongoing | none of its own |
| [Low: UnkTU2668 buffer](items/review/low-unktu2668-buffer.md) | Say that the formatter's second buffer follows the first | open | minutes |
| [Low: UnkNoArg](items/review/low-unknoarg.md) | `UnkNoArg` and `UnkLeftoverReg`: keep one | open | hours |

## Open: items added since 2026-12-02

States and sizes of these items were read from each item's text on 2026-12-10; the sizes are estimates.

| Code | Item | State | Size |
|---|---|---|---|
| [b](items/b.md) | 42 proved drafts still held, by group | open | a batch |
| [h](items/h.md) | Minors with no registers-or-order difference: unread fails, classes B and G | partly done | a pull request |
| [i](items/i.md) | Any-kind sweep of the 1,396 larger drafts | open | a batch |
| [j](items/j.md) | 0x7100103ef0 held on the sub-allocator destructor's declaration | open | hours |
| [l](items/l.md) | 29 `behaves` drafts held back, by reason | open | a pull request |
| [n](items/n.md) | The twin re-harvest's remainder | open | a batch |
| [o](items/o.md) | Ideas from xc2-decomp, to weigh | to weigh | hours each |
| [p](items/p.md) | Relocation ceilings: statics at shared addresses | partly done | a pull request |
| [q](items/q.md) | Seven minors still differing in a value | partly done | a pull request |
| [r](items/r.md) | Lean-kit problems wave 5 met | mostly done | hours |
| [s](items/s.md) | May `equiv_test.py` ignore x0 of a void function? | needs the owner | hours once decided |
| [t](items/t.md) | The permuter's write-back for special members | partly done | hours |
| [u](items/u.md) | Leftovers of the large-function probe | open, parked | a pull request |
| [v](items/v.md) | What is left of `flatten` | for the owner's notice | hours |
| [w](items/w.md) | 0x7100d54d78 held by a file-local class's vtable | for the owner's notice | hours |
| [x](items/x.md) | The inline `NoContact()` in four files | open | hours |
| [y](items/y.md) | The 18 untried minors of the 15-to-19 band | open | a batch |
| [z](items/z.md) | Inline special members beyond `data/special_copies.csv` | open | a pull request |
| [ac](items/ac.md) | The reflection family's read and the census's next placeholders | open | a batch |
| [ad](items/ad.md) | Held byte matches in `drafts/` | open | hours |
| [ae](items/ae.md) | A flaky Windows tool test | open | hours |
| [af](items/af.md) | String-pool and reflection layout leftovers; `gen_clones.py` rerun | open | a pull request |
| [ag](items/ag.md) | Four ref-counted declarations as one class | open | a pull request |
| [ah](items/ah.md) | `ComponentFunction`'s placeholders and views | open | hours |
| [ai](items/ai.md) | `CActor` layout for `fn_710024f918` and other component views | open | a pull request |
| [aj](items/aj.md) | `CBehaviorTree`'s members; a stale `gen_classes.py` spelling | open | hours |
| [al](items/al.md) | Documented-unknown tier in the name figures; the coordinator's calls | needs the owner | none of its own |
| [am](items/am.md) | `UnkDefaultAllocator` and `UnkSubAllocator` on `IAllocator` | open | a pull request |
| [an](items/an.md) | Old-style invokers (151 lines in 94 files) | open | a pull request |
| [ao](items/ao.md) | Small leftovers of #966 to #973 | open | hours |
| [ap](items/ap.md) | The documented-unknown tool's limits | open | hours |
| [aq](items/aq.md) | 39 drafts that do not build | open | hours |
| [ar](items/ar.md) | A one-function disagreement between the census and `progress.py` | open | hours |
| [as](items/as.md) | The animtree's views and slots | open | a pull request |
| [at](items/at.md) | `ActionInsertRequest`'s leftovers | open | a pull request |
| [au](items/au.md) | The census's large layouts and header blockers | open | a batch |
| [av](items/av.md) | `tu_map.py --function` rewrites `data/tu_map.csv` | open | minutes |
| [aw](items/aw.md) | Close calls the readers keep recording | open, needs a decision | hours |
| [ax](items/ax.md) | `GameBBPropDef`'s three suffixed local types | mostly done | hours |
| [bb](items/bb.md) | `CCharClassAIComponent`'s 28 placeholder members | open | a pull request |
| [bc](items/bc.md) | `gen_classes.py`: a subclass registering members in its base's bytes | open | a pull request |
| [bd](items/bd.md) | Classes `gen_fields.py` still holds back | open | a pull request |
| [be](items/be.md) | `UnkTunableEntry_b0235.h` still names `reset_by_registry` `field_0x20` | open | minutes |
| [bf](items/bf.md) | Local views the layouts of 2026-12-06 left | open | a pull request |
| [bh](items/bh.md) | The first placeholders in reach after #1028 | open | a batch |
| [bi](items/bi.md) | Leftovers of #1023 to #1028 (`DamageRequest`, `CollisionHit`, ...) | open | a pull request |
| [bl](items/bl.md) | What is left of `reflection-undeclared` | partly done | a batch |
| [bm](items/bm.md) | Names for the members that hold `reflection-open` | open | a batch |
| [bn](items/bn.md) | Open points of the reads of `reflection-declared` | open | a pull request |
| [bp](items/bp.md) | Leftovers of #1030 to #1043 | open | a pull request |
| [bt](items/bt.md) | The layout disagreements of #1054 | open | a batch |
| [bu](items/bu.md) | A targeted read of what #1053's rule change moved | open | hours |
| [bv](items/bv.md) | Leftovers of #1046 to #1059; the unreconciled `O` counts | open | hours |
| [Inlining attributes](items/inlining-attributes.md) | 12 unneeded attributes held by declaration mismatches | open | hours |
| [Equivalence test](items/equivalence-test.md) | Unreachability proofs; 15 drafts to promote as functional | open | a pull request |
| [Held on a declaration](items/held-on-declaration.md) | 0x7100dccd90, 0x7100494c9c, `fn_7100e711dc` | open | hours |
| [Lean kit (#848)](items/lean-kit-848.md) | `declfile.py` and the shell's limit; refreshing reference matches | partly done | hours |
| [Reflection blockers](items/reflection-blockers.md) | A pointer to (ac), (bh), (bl), (bm), (bn) | open | see those |

## On hold with the port

Queued until 95% of the code matches (owner, 2026-11-17), not verified beyond their files still existing.

| Code | Item | Size |
|---|---|---|
| [P1](items/port/P1.md) | The spin-forever guard Clang 18 deletes; the port's flags | hours |
| [P2](items/port/P2.md) | No job builds the port runtime; flag disagreements | a pull request |
| [P3](items/port/P3.md) | `loader.cpp`: a wrapping bounds check | hours |
| [P4](items/port/P4.md) | `webm.cpp`: an element bounded by the file | minutes |
| [P5](items/port/P5.md) | `texture.cpp`: a sampler destroyed on slot reuse | hours |
| [P6](items/port/P6.md) | `fs.cpp`: path components on Windows | hours |
| [P7](items/port/P7.md) | `port_link.py`: by-value aggregates | a pull request |
| [Port low items](items/port/port-low-items.md) | The port's low items | each minutes to hours |
| [G3](items/port/G3.md) | A readable mode of the lifter | a pull request |

## Done or kept for reference

- **Closed findings:** [closed.md](closed.md). **Decisions:** [decided.md](decided.md) (the owner's in force are
  also in `docs/reference.md`, "Decisions made"). **The review's order of work:** [order.md](order.md).
- **Done:** [a](items/a.md), [c, d, e](items/c-d-e.md), [f](items/f.md), [g](items/g.md), [k](items/k.md),
  [aa](items/aa.md), [ay](items/ay.md), [az](items/az.md), [ba](items/ba.md), [bq](items/bq.md),
  [kept as a line](items/done-lines.md).
- **Rules, traps and lessons:** [status rows](items/status-rows.md) (every matching pull request commits them),
  [ab](items/ab.md) (no helper scripts under `build/`), [m](items/m.md) (`--prune --write` only after
  `check.py --update`), [bg](items/bg.md), [bj](items/bj.md), [bo](items/bo.md).
- **Records and findings:** [ak](items/ak.md) (the `--quality` figures after #960), [bk](items/bk.md) (the
  `reflection-undeclared` survey), [br](items/br.md), [bs](items/bs.md), [near-miss tools](items/near-miss-tools.md)
  (carried by B6), [second machine](items/second-machine.md), [API credit](items/api-credit.md).
